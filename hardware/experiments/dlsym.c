/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Why does resolving fail (ABI-56)? On 2026-09-26 the same call, sys_dynlib_dlsym by plain name at
 * handle 0, answered once and gave ESRCH another time; the run that answered had listed the process's
 * modules first. This asks the question in one run instead of one hypothesis per run: it resolves,
 * then lists, then resolves again, and reports every result. It measures nothing.
 *
 * ⚠ Syscall 591 is measured (sceKernelDlsym reaches it, ABI-5): rsi and rdx arrive whole, and the
 * handle in rdi as its low 32 bits zero-extended (ABI-88), which the literal 0 below is. The listing
 * numbers are NOT ours: 659 is what our image says __sys_dynlib_get_list2 reaches, and 592 is
 * somebody's convention, tried here only because a run of ours saw it answer. Nothing below is a
 * measurement of anything until the log says what happened.
 *
 * ps4-abi table
 * context dlsym
 */
#include "ps4abi.h"

#define SYS_DYNLIB_DLSYM 591
#define SYS_GET_LIST_CONVENTION 592
#define SYS_GET_LIST2_MEASURED 659

static void try_resolve(const char *when, const char *name)
{
    void *address = 0;
    int failed = 0;
    long rc = ps4abi_syscall3(SYS_DYNLIB_DLSYM, 0, (long)name, (long)&address, &failed);
    ps4abi_record("dlsym", "%s: dlsym(0, \"%s\") rc 0x%lx, failed %d, address %p", when, name,
                  (unsigned long)rc, failed, address);
}

static void try_list(const char *what, long number)
{
    int handles[64];
    ps4abi_u64 count = 0;
    int failed = 0;
    long rc;
    unsigned i;
    for (i = 0; i < 64; i++) {
        handles[i] = -1;
    }
    rc = ps4abi_syscall3(number, (long)handles, 64, (long)&count, &failed);
    ps4abi_record("dlsym", "%s: syscall %ld rc 0x%lx, failed %d, count %lu, first %d %d %d", what,
                  number, (unsigned long)rc, failed, (unsigned long)count, handles[0], handles[1],
                  handles[2]);
}

void ps4abi_main(void)
{
    try_resolve("before any listing", "sceKernelDebugOutText");
    try_list("the number our image gives get_list2", SYS_GET_LIST2_MEASURED);
    try_resolve("after 659", "sceKernelDebugOutText");
    try_list("the number of somebody's convention", SYS_GET_LIST_CONVENTION);
    try_resolve("after 592", "sceKernelDebugOutText");
    try_resolve("after 592, another name", "sceKernelGetSystemSwVersion");
}
