/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ABI-85 criterion 2: the runtime lists the process's modules with syscall 592, the call our image
 * says sceKernelGetModuleListInternal (u+mlUkWpU3Y, 0x2c880) makes with its arguments unmoved, and
 * resolves through that list. Does a libkernel function resolve that way, and does a name that exists
 * nowhere still fail?
 *
 * It also asks the two exports themselves, to hold the reading to the console: Internal's list must be
 * the raw 592 list, and sceKernelGetModuleList's must be the raw 659 list when the process's compiled
 * SDK version is 0x05000000 or more, and the raw 592 list below it. A line saying otherwise is a
 * reading the console contradicts. It measures nothing that reaches measured/.
 *
 * ps4-abi table
 * call sdk sceKernelGetCompiledSdkVersion library=libkernel module=/system/common/lib/libkernel.sprx
 * call listint sceKernelGetModuleListInternal library=libkernel module=/system/common/lib/libkernel.sprx
 * call list sceKernelGetModuleList library=libkernel module=/system/common/lib/libkernel.sprx
 * context control
 * context raw
 */
#include "ps4abi.h"

/* sceKernelGetModuleListInternal's syscall, read from our image (ABI-85). */
#define SYS_GET_LIST_INTERNAL 592
/* __sys_dynlib_get_list2's (P0jjY6bxakI, 0x2410), measured/libkernel.json. */
#define SYS_GET_LIST2 659
#define MAX 64

typedef int (*list_fn)(int *handles, ps4abi_size max, ps4abi_size *count);

struct list {
    int handles[MAX];
    ps4abi_u64 count;
    long rc;
    int failed;
};

static void clear(struct list *l)
{
    unsigned i;
    for (i = 0; i < MAX; i++) {
        l->handles[i] = -1;
    }
    l->count = 0;
    l->rc = 0;
    l->failed = 0;
}

static void raw(struct list *l, long number)
{
    clear(l);
    l->rc = ps4abi_syscall3(number, (long)l->handles, MAX, (long)&l->count, &l->failed);
    ps4abi_record("raw", "syscall %ld rc 0x%lx, failed %d, count %lu, first %d %d %d %d", number,
                  (unsigned long)l->rc, l->failed, (unsigned long)l->count, l->handles[0],
                  l->handles[1], l->handles[2], l->handles[3]);
}

static int same(const struct list *a, const struct list *b)
{
    unsigned i;
    if (a->count != b->count || a->count > MAX) {
        return 0;
    }
    for (i = 0; i < a->count; i++) {
        if (a->handles[i] != b->handles[i]) {
            return 0;
        }
    }
    return 1;
}

static void exported(const char *tag, ps4abi_fn fn, struct list *l, const struct list *by592,
                     const struct list *by659)
{
    clear(l);
    l->rc = ((list_fn)fn)(l->handles, MAX, (ps4abi_size *)&l->count);
    ps4abi_record(tag, "rc 0x%08x, count %lu, first %d %d %d %d, same as 592 %d, same as 659 %d",
                  (unsigned)l->rc, (unsigned long)l->count, l->handles[0], l->handles[1],
                  l->handles[2], l->handles[3], same(l, by592), same(l, by659));
}

void ps4abi_main(void)
{
    struct list by592, by659, mine;
    ps4abi_u64 version = 0;
    int rc;
    /* Each of these resolves through the runtime's list, made with syscall 592: the call under test. */
    ps4abi_fn sdk = ps4abi_call("sdk", "sceKernelGetCompiledSdkVersion");
    ps4abi_fn internal = ps4abi_call("listint", "sceKernelGetModuleListInternal");
    ps4abi_fn list = ps4abi_call("list", "sceKernelGetModuleList");

    /* The control. ⚠ It must fail: a runtime that resolves a name nobody exported resolves anything,
     * and every line above is then worthless. */
    if (ps4abi_resolve("sceKernelNoSuchFunctionPs4Abi") != 0) {
        ps4abi_record("control", "CONTROL FAILED: a name that exists nowhere resolved");
        return;
    }
    ps4abi_record("control", "a name that exists nowhere resolved nowhere");

    raw(&by592, SYS_GET_LIST_INTERNAL);
    raw(&by659, SYS_GET_LIST2);

    if (sdk != 0) {
        rc = ((int (*)(ps4abi_u64 *))sdk)(&version);
        ps4abi_record("sdk", "rc 0x%08x, version 0x%08lx, so sceKernelGetModuleList makes %d",
                      (unsigned)rc, (unsigned long)version,
                      rc == 0 && version >= 0x05000000 ? SYS_GET_LIST2 : SYS_GET_LIST_INTERNAL);
    }
    if (internal != 0) {
        exported("listint", internal, &mine, &by592, &by659);
    }
    if (list != 0) {
        exported("list", list, &mine, &by592, &by659);
    }
}
