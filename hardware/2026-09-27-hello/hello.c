/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * The first console experiment (decision-26, ABI-56): does a payload this repository built resolve
 * a libkernel function through the dynlib syscall our measurement found, and does a name that
 * exists nowhere fail? It measures nothing and writes nothing into measured/hardware/; what it
 * settles is whether the runtime works, and which of a name and a NID the console's dlsym wants.
 *
 * ps4-abi table
 * call swversion sceKernelGetSystemSwVersion library=libkernel module=/system/common/lib/libkernel.sprx
 */
#include "ps4abi.h"

void ps4abi_main(void)
{
    /* Words, not bytes, so that the buffer is aligned for the fields read out of it below. */
    ps4abi_u64 words[8];
    unsigned char *buffer = (unsigned char *)words;
    unsigned i;
    int rc;
    ps4abi_fn version = ps4abi_call("swversion", "sceKernelGetSystemSwVersion");

    /* The control. ⚠ It must fail: a name nobody exported hashes to a NID nobody exported, so a
     * runtime that answers this answers anything, and every line above it is worthless. */
    if (ps4abi_resolve("sceKernelNoSuchFunctionPs4Abi") != 0) {
        ps4abi_record("swversion", "CONTROL FAILED: a name that exists nowhere resolved");
        return;
    }
    ps4abi_note("control: a name that exists nowhere resolved nowhere, as it must");

    if (version == 0) {
        return;
    }
    for (i = 0; i < sizeof words; i++) {
        buffer[i] = 0;
    }
    words[0] = 0x28;
    rc = ((int (*)(void *))version)(buffer);
    ps4abi_record("swversion", "sceKernelGetSystemSwVersion rc 0x%08x, string %s", (unsigned)rc,
                  (const char *)(buffer + 8));
}
