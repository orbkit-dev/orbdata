/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ABI-93: the first read-extent search on Sony functions, with the runtime's guarded probe. The
 * targets, approved by the owner on 2026-09-26, are leaves of libkernel that read one field of the
 * event they are given and write nothing: our image predicts a floor of 32 for
 * sceKernelGetEventUserData (8 bytes at 24), 24 for sceKernelGetEventData (8 at 16) and 16 for
 * sceKernelGetEventFflags (4 at 12). A floor that differs contradicts the reading.
 *
 * Controls: sigemptyset writes exactly 16 bytes (sigset_t is __uint32_t __bits[4] in both pinned
 * FreeBSD trees), and the runtime's own read of a fixed 256-byte span must be caught at the guard
 * page and bisect to 256, as run 2026-09-26-guardcatch did.
 *
 * ps4-abi table
 * call sigempty sigemptyset library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-93
 * control sigempty 16 sigset_t is __uint32_t __bits[4] in both pinned FreeBSD trees (sys/sys/_sigset.h at freebsd-4e26149e5c0c and freebsd-5ed7eb0d97ba); a run whose control says otherwise yields nothing
 * call udata sceKernelGetEventUserData library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=read-extent-search task=ABI-93
 * call edata sceKernelGetEventData library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=read-extent-search task=ABI-93
 * call fflags sceKernelGetEventFflags library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=read-extent-search task=ABI-93
 * context guard
 */
#include "ps4abi.h"

#define READ_SPAN 256

static int one(void *buffer, void *context)
{
    ps4abi_fn f = *(ps4abi_fn *)context;
    return (int)((ps4abi_u64(*)(void *))f)(buffer);
}

/* The catch control: the runtime's own read of READ_SPAN bytes. */
static int read_fixed(void *buffer, void *context)
{
    const volatile unsigned char *p = (const volatile unsigned char *)buffer;
    ps4abi_size i;
    unsigned char acc = 0;
    (void)context;
    for (i = 0; i < READ_SPAN; i++) {
        acc = (unsigned char)(acc ^ p[i]);
    }
    return acc;
}

static void search(const char *tag, const char *function)
{
    struct ps4abi_guard g;
    ps4abi_fn f = ps4abi_call(tag, function);

    if (f == 0) {
        return;
    }
    if (ps4abi_guard_open(&g, one, &f) != 0) {
        return;
    }
    ps4abi_read_extent(tag, 0x00, ps4abi_guard_probe, &g);
    ps4abi_read_extent(tag, 0xFF, ps4abi_guard_probe, &g);
}

void ps4abi_main(void)
{
    ps4abi_u64 words[32];
    struct ps4abi_guard g;
    ps4abi_fn f = ps4abi_call("sigempty", "sigemptyset");

    if (f != 0) {
        ps4abi_two_fills("sigempty", words, sizeof words, one, &f);
    }
    if (ps4abi_guard_open(&g, read_fixed, 0) == 0) {
        ps4abi_read_extent("guard", 0xAA, ps4abi_guard_probe, &g);
    }
    search("udata", "sceKernelGetEventUserData");
    search("edata", "sceKernelGetEventData");
    search("fflags", "sceKernelGetEventFflags");
}
