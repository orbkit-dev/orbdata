/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ABI-57 criterion 3 (decision-19): three of libkernel's exports without the sce prefix, called on a
 * console so that a names/ entry can cite the run. Each was chosen from measured/libkernel.json (fw
 * 11.00) as one that needs no setup and has no effect the measurement can see:
 *
 *   getargc        iKJMWrAumPE  0x2a620  no syscall, no call, no argument register used; returns
 *                                        through a 32-bit instruction write at 0x2a620, ret 0x2a626
 *   getargv        FJmglmTMdr4  0x2a630  the same shape; a 64-bit write at 0x2a630, ret 0x2a637
 *   is_in_sandbox  WaThXSvAQNc  0x1c30   one syscall, 585, every argument register passed unmoved
 *                                        (wrapper.passthrough), the return the syscall's
 *
 * Nothing measured says what any of them takes, so each is called with every argument register
 * zero: an argument read as a pointer is then NULL, which faults or fails, and never writes into
 * memory of ours.
 *
 * Controls:
 *   - a name that exists nowhere must fail to resolve;
 *   - each function is called twice and must answer the same both times;
 *   - getargc's whole rax is printed: the measured 32-bit write leaves its upper half zero;
 *   - getargv is read only where it is non-NULL, aligned and getargc is at most 64, and then
 *     argv[argc] must be NULL, the C convention that ties the two answers together;
 *   - is_in_sandbox is compared with the raw syscall 585 it passes its arguments to unmoved: the
 *     export and the syscall must give the same answer.
 * It measures nothing that reaches measured/; the types it casts to are its own claim.
 *
 * ps4-abi table
 * call argc getargc library=libkernel module=/system/common/lib/libkernel.sprx
 * call argv getargv library=libkernel module=/system/common/lib/libkernel.sprx
 * call sandbox is_in_sandbox library=libkernel module=/system/common/lib/libkernel.sprx
 * context control
 */
#include "ps4abi.h"

/* is_in_sandbox's syscall: WaThXSvAQNc at 0x1c30 reaches it and only it, arguments unmoved. */
#define SYS_IS_IN_SANDBOX 585
#define MAX_ARGC 64

typedef unsigned long (*zero_args)(long, long, long, long, long, long);

static unsigned long call0(ps4abi_fn f)
{
    return ((zero_args)f)(0, 0, 0, 0, 0, 0);
}

static void argc_and_argv(ps4abi_fn argc_fn, ps4abi_fn argv_fn)
{
    unsigned long argc = call0(argc_fn);
    unsigned long again = call0(argc_fn);
    unsigned long argv = call0(argv_fn);
    unsigned long argv_again = call0(argv_fn);
    char *const *vector = (char *const *)argv;
    unsigned long i;

    ps4abi_record("argc", "getargc rax 0x%016lx, again 0x%016lx, %s", argc, again,
                  argc == again ? "stable" : "CONTROL FAILED: two answers");
    ps4abi_record("argc", "upper half %s", (argc >> 32) == 0 ? "zero" : "CONTROL FAILED: not zero");
    ps4abi_record("argv", "getargv rax %p, again %p, %s", (void *)argv, (void *)argv_again,
                  argv == argv_again ? "stable" : "CONTROL FAILED: two answers");
    if (argv == 0 || (argv & 7) != 0 || argc > MAX_ARGC) {
        ps4abi_record("argv", "not read: NULL, unaligned, or argc above %d", MAX_ARGC);
        return;
    }
    for (i = 0; i < argc; i++) {
        ps4abi_record("argv", "argv[%lu] %p %s", i, (void *)vector[i],
                      vector[i] != 0 ? vector[i] : "(NULL)");
    }
    ps4abi_record("argv", "argv[argc] %p, %s", (void *)vector[argc],
                  vector[argc] == 0 ? "NULL as the C convention says"
                                    : "CONTROL FAILED: argv[argc] is not NULL");
}

static void sandbox(ps4abi_fn f)
{
    unsigned long first = call0(f);
    unsigned long second = call0(f);
    int failed = 0;
    long raw = ps4abi_syscall3(SYS_IS_IN_SANDBOX, 0, 0, 0, &failed);

    ps4abi_record("sandbox", "is_in_sandbox rax 0x%016lx, again 0x%016lx, %s", first, second,
                  first == second ? "stable" : "CONTROL FAILED: two answers");
    ps4abi_record("sandbox", "raw syscall %d rax 0x%016lx, failed %d, %s", SYS_IS_IN_SANDBOX,
                  (unsigned long)raw, failed,
                  (!failed && (unsigned long)raw == first)
                      ? "the export's answer"
                      : "CONTROL FAILED: the export and its syscall disagree");
}

void ps4abi_main(void)
{
    ps4abi_fn argc_fn;
    ps4abi_fn argv_fn;
    ps4abi_fn sandbox_fn;

    /* The control. ⚠ It must fail: a runtime that resolves this resolves anything. */
    if (ps4abi_resolve("getargcNoSuchFunctionPs4Abi") != 0) {
        ps4abi_record("control", "CONTROL FAILED: a name that exists nowhere resolved");
        return;
    }
    ps4abi_record("control", "a name that exists nowhere resolved nowhere, as it must");

    argc_fn = ps4abi_call("argc", "getargc");
    argv_fn = ps4abi_call("argv", "getargv");
    sandbox_fn = ps4abi_call("sandbox", "is_in_sandbox");
    if (argc_fn != 0 && argv_fn != 0) {
        argc_and_argv(argc_fn, argv_fn);
    }
    if (sandbox_fn != 0) {
        sandbox(sandbox_fn);
    }
}
