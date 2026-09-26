/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ABI-32 criterion 2: the first run that measures. Out-parameters from `ps4-abi console-candidates`
 * that the emulated callee writes through and no console run has sized, chosen among those that need
 * no setup and open nothing. Each is measured by two fills of a 256-byte buffer, so a structure larger
 * than the emulated extent shows. The mutex and condition initialisers allocate and are never
 * destroyed; the two leaked objects per call are the cost of calling them as their callers do.
 *
 * The control is sceKernelUuidCreate: a UUID is sixteen bytes, so a correct run says 16.
 *
 * ps4-abi table
 * call uuid sceKernelUuidCreate library=libkernel module=/system/common/lib/libkernel.sprx arg=0 method=two-fills task=ABI-32
 * control uuid 16 a UUID is sixteen bytes; a run whose control says otherwise yields nothing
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
