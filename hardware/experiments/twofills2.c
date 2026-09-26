/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ABI-32: twofills1 again, with a sourced control. Out-parameters from `ps4-abi console-candidates`
 * that the emulated callee writes through and no console run has sized, chosen among those that need
 * no setup and open nothing. Each is measured by two fills of a 256-byte buffer, so a structure larger
 * than the emulated extent shows. The mutex and condition initialisers allocate and are never
 * destroyed; the two leaked objects per call are the cost of calling them as their callers do.
 *
 * twofills1 repeated with a control whose answer has a source (owner, 2026-09-26): sigemptyset writes
 * a sigset_t, which both pinned FreeBSD trees (freebsd-4e26149e5c0c, freebsd-5ed7eb0d97ba,
 * sys/sys/_sigset.h) define as __uint32_t __bits[_SIG_WORDS] with _SIG_WORDS 4: sixteen bytes.
 * sceKernelUuidCreate, twofills1's control, is now a target.
 *
 * ps4-abi table
 * call uuid sceKernelUuidCreate library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * control sigempty 16 sigset_t is __uint32_t __bits[4] in both pinned FreeBSD trees (sys/sys/_sigset.h at freebsd-4e26149e5c0c and freebsd-5ed7eb0d97ba); a run whose control says otherwise yields nothing
 * call mattr scePthreadMutexattrInit library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call cattr scePthreadCondattrInit library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call rwattr scePthreadRwlockattrInit library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call mutex scePthreadMutexInit library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call cond scePthreadCondInit library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call sigempty sigemptyset library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call sigfill sigfillset library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call subsys sceKernelGetSubsysId library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call beta sceKernelGetSystemSwBeta library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * call swver sceKernelGetSystemSwVersion library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * input swver 0 8 the size field the caller sets, 0x28, as run 2026-09-24-orb93a set it
 */
#include "ps4abi.h"

#define BYTES 256

/* A function taking the buffer alone: floor and ceiling 1 for every one called this way. */
static int one(void *buffer, void *context)
{
    ps4abi_fn f = *(ps4abi_fn *)context;
    return ((int (*)(void *))f)(buffer);
}

/* scePthreadMutexInit and scePthreadCondInit: floor and ceiling 3. No attributes, a name. */
static int init3(void *buffer, void *context)
{
    ps4abi_fn f = *(ps4abi_fn *)context;
    return ((int (*)(void *, void *, const char *))f)(buffer, 0, "ps4abi");
}

/* sceKernelGetSystemSwVersion: the size in at 0, as its callers set it. */
static int swver(void *buffer, void *context)
{
    ps4abi_fn f = *(ps4abi_fn *)context;
    *(ps4abi_u64 *)buffer = 0x28;
    return ((int (*)(void *))f)(buffer);
}

static void measure(const char *tag, const char *function, ps4abi_fill_call call)
{
    ps4abi_u64 words[BYTES / 8];
    ps4abi_fn f = ps4abi_call(tag, function);

    if (f != 0) {
        ps4abi_two_fills(tag, words, BYTES, call, &f);
    }
}

void ps4abi_main(void)
{
    ps4abi_u64 words[BYTES / 8];
    ps4abi_fn f;

    measure("uuid", "sceKernelUuidCreate", one);
    measure("mattr", "scePthreadMutexattrInit", one);
    measure("cattr", "scePthreadCondattrInit", one);
    measure("rwattr", "scePthreadRwlockattrInit", one);
    measure("mutex", "scePthreadMutexInit", init3);
    measure("cond", "scePthreadCondInit", init3);
    measure("sigempty", "sigemptyset", one);
    measure("sigfill", "sigfillset", one);
    measure("subsys", "sceKernelGetSubsysId", one);
    measure("beta", "sceKernelGetSystemSwBeta", one);

    f = ps4abi_call("swver", "sceKernelGetSystemSwVersion");
    if (f != 0) {
        ps4abi_two_fills_input("swver", words, BYTES, 0, 8, swver, &f);
    }
}
