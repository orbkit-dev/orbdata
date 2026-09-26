/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ABI-102: readfloor1's three searches again, now that the guard-catch control gates the floors and
 * the runtime tells a fault at the boundary from any other. The targets are leaves of libkernel that
 * read one field of the event they are given and write nothing: our image predicts a floor of 32 for
 * sceKernelGetEventUserData (8 bytes at 24), 24 for sceKernelGetEventData (8 at 16) and 16 for
 * sceKernelGetEventFflags (4 at 12); run 2026-09-26-readfloor1-2 found them, gated by the two-fills
 * control alone.
 *
 * Controls: sigemptyset writes exactly 16 bytes (sigset_t is __uint32_t __bits[4] in both pinned
 * FreeBSD trees), which gates nothing here but the two-fills helper; and the runtime's own read of a
 * fixed 256-byte span, searched with the guarded probe before the targets and again after them, in
 * both fills, which must bisect to 256 every time. That is the guard control, and a floor of this
 * run is kept only when it passed.
 *
 * ps4-abi table
 * call sigempty sigemptyset library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-102
 * control sigempty 16 sigset_t is __uint32_t __bits[4] in both pinned FreeBSD trees (sys/sys/_sigset.h at freebsd-4e26149e5c0c and freebsd-5ed7eb0d97ba); a run whose control says otherwise keeps no structure
 * guard guard 256 the runtime's own read of a fixed 256 bytes, searched with ps4abi_guard_probe before the targets and after them in fills 0x00 and 0xff, must bisect to 256 each time; a run whose guard control says otherwise keeps no floor
 * call udata sceKernelGetEventUserData library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=read-extent-search task=ABI-102
 * call edata sceKernelGetEventData library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=read-extent-search task=ABI-102
 * call fflags sceKernelGetEventFflags library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=read-extent-search task=ABI-102
 */
#include "ps4abi.h"

#define READ_SPAN 256

static int one(void *buffer, void *context)
{
    ps4abi_fn f = *(ps4abi_fn *)context;
    return (int)((ps4abi_u64(*)(void *))f)(buffer);
}

/* The guard control: the runtime's own read of READ_SPAN bytes. */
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

static void guard_control(void)
{
    struct ps4abi_guard g;
    if (ps4abi_guard_open(&g, read_fixed, 0) != 0) {
        return;
    }
    ps4abi_read_extent("guard", 0x00, ps4abi_guard_probe, &g);
    ps4abi_read_extent("guard", 0xFF, ps4abi_guard_probe, &g);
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
    ps4abi_fn f = ps4abi_call("sigempty", "sigemptyset");

    if (f != 0) {
        ps4abi_two_fills("sigempty", words, sizeof words, one, &f);
    }
    guard_control();
    search("udata", "sceKernelGetEventUserData");
    search("edata", "sceKernelGetEventData");
    search("fflags", "sceKernelGetEventFflags");
    guard_control();
}
