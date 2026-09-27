/* Copyright (c) 2026 Mikołaj Mikołajczyk
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * ABI-55 criterion 3: which bytes of scePadReadState's output follow which input. The pad is read
 * once per step while a person does what each step's prompt says; the ingest compares every step's
 * 128 bytes with the first control's and names nothing (console, two fills, measured 120 written).
 *
 * The setup is Sony's own, from measured/callers/npxs (ABI-54's usage, ABI-24's arguments):
 * - NPXS20114 fn_28580 calls scePadInit (0x28749, ceiling 0), then sceUserServiceInitialize
 *   (0x28814, its argument zero at every site but NPXS20118's), then sceUserServiceGetInitialUser
 *   (0x2890c) and sceUserServiceGetLoginUserIdList;
 * - scePadOpen at 0x271f1 (NPXS20114), 0x2cd8 (NPXS20118) and 0x86f8 (NPXS21021) is given four
 *   32-bit writes, the last three zero; NPXS20120 at 0x507d gives zero in all four;
 * - scePadReadState: ceiling 2, the second argument a 64-bit pointer (NPXS20001, NPXS21005).
 * ⚠ That the first argument of scePadOpen is the user the user service gave is this experiment's
 * reading, and GetInitialUser's out-parameter an int at 0 is its claim: both are printed as read.
 *
 * The payload runs inside ScePartyDaemon, and whether that process may open the pad is unknown: every
 * rc is printed, and a refusal is the result. If libScePad or libSceUserService is not loaded there,
 * it is loaded with sceKernelLoadStartModule, called as NPXS callers call it (arguments 1 to 4 zero,
 * the sixth an address: measured/callers/npxs/libkernel.json); that prototype is this experiment's
 * claim, its rc printed.
 *
 * ps4-abi table
 * call usinit sceUserServiceInitialize library=libSceUserService module=/system/common/lib/libSceUserService.sprx
 * call user sceUserServiceGetInitialUser library=libSceUserService module=/system/common/lib/libSceUserService.sprx
 * call users sceUserServiceGetLoginUserIdList library=libSceUserService module=/system/common/lib/libSceUserService.sprx
 * call padinit scePadInit library=libScePad module=/system/common/lib/libScePad.sprx
 * call padopen scePadOpen library=libScePad module=/system/common/lib/libScePad.sprx
 * call state scePadReadState library=libScePad module=/system/common/lib/libScePad.sprx arg=1 method=stepped task=ABI-55
 * step state rest 6000 control put the controller down and touch nothing
 * step state cross 8000 action press and hold Cross until the read
 * step state circle 8000 action release Cross, then press and hold Circle until the read
 * step state stick 8000 action release Circle, then push the left stick fully up and hold it until the read
 * step state l2 8000 action release the stick, then pull L2 fully and hold it until the read
 * step state again 6000 control release everything, put the controller down and touch nothing
 * context load
 */
#include "ps4abi.h"

#define STATE_BYTES 128

/* The module a function lives in, loaded when the process does not have it yet. */
static void ensure(const char *function, const char *module)
{
    ps4abi_fn load;
    int result = 0;
    int rc;
    if (ps4abi_resolve(function) != 0) {
        ps4abi_record("load", "%s resolves: nothing loaded", function);
        return;
    }
    load = ps4abi_resolve("sceKernelLoadStartModule");
    if (load == 0) {
        ps4abi_record("load", "%s does not resolve, and sceKernelLoadStartModule neither", function);
        return;
    }
    rc = ((int (*)(const char *, ps4abi_u64, void *, ps4abi_u32, void *, int *))load)(module, 0, 0,
                                                                                    0, 0, &result);
    ps4abi_record("load", "%s did not resolve: sceKernelLoadStartModule(%s) rc 0x%08x, result 0x%08x",
                  function, module, (unsigned)rc, (unsigned)result);
}

/* What each step's call is given: every step reads the same way, and only the person changes. */
struct pad {
    ps4abi_fn read;
    int handle;
};

static int read_state(void *buffer, const struct ps4abi_step *step, void *context)
{
    const struct pad *p = (const struct pad *)context;
    (void)step;
    return ((int (*)(int, void *))p->read)(p->handle, buffer);
}

void ps4abi_main(void)
{
    ps4abi_u64 words[STATE_BYTES / 8];
    ps4abi_u64 initial = 0;
    int users[4];
    struct pad pad;
    ps4abi_fn usinit, user, list, padinit, padopen, state;
    int rc, id, handle;
    unsigned i;

    ensure("sceUserServiceInitialize", "/system/common/lib/libSceUserService.sprx");
    ensure("scePadInit", "/system/common/lib/libScePad.sprx");

    /* NPXS20114 fn_28580's order: the pad's init first, then the user service's. */
    padinit = ps4abi_call("padinit", "scePadInit");
    usinit = ps4abi_call("usinit", "sceUserServiceInitialize");
    user = ps4abi_call("user", "sceUserServiceGetInitialUser");
    list = ps4abi_call("users", "sceUserServiceGetLoginUserIdList");
    padopen = ps4abi_call("padopen", "scePadOpen");
    state = ps4abi_call("state", "scePadReadState");
    if (padinit == 0 || usinit == 0 || user == 0 || list == 0 || padopen == 0 || state == 0) {
        ps4abi_note("a function did not resolve: nothing is read");
        return;
    }

    rc = ((int (*)(void))padinit)();
    ps4abi_record("padinit", "scePadInit() rc 0x%08x", (unsigned)rc);
    rc = ((int (*)(void *))usinit)(0);
    ps4abi_record("usinit", "sceUserServiceInitialize(0) rc 0x%08x", (unsigned)rc);

    initial = ~(ps4abi_u64)0;
    rc = ((int (*)(void *))user)(&initial);
    ps4abi_record("user", "sceUserServiceGetInitialUser rc 0x%08x, the 8 bytes after 0x%016lx",
                  (unsigned)rc, (unsigned long)initial);
    id = rc == 0 ? (int)(ps4abi_u32)initial : -1;

    for (i = 0; i < 4; i++) {
        users[i] = -1;
    }
    rc = ((int (*)(void *))list)(users);
    ps4abi_record("users", "sceUserServiceGetLoginUserIdList rc 0x%08x, %08x %08x %08x %08x",
                  (unsigned)rc, (unsigned)users[0], (unsigned)users[1], (unsigned)users[2],
                  (unsigned)users[3]);
    if (id == -1 && rc == 0) {
        id = users[0];
    }

    handle = ((int (*)(int, int, int, void *))padopen)(id, 0, 0, 0);
    ps4abi_record("padopen", "scePadOpen(0x%08x, 0, 0, 0) answered 0x%08x", (unsigned)id,
                  (unsigned)handle);
    if (handle < 0) {
        /* A line of text only: the run is kept, its steps are not made, and the rc is the result. */
        ps4abi_record("state", "not stepped: scePadOpen answered 0x%08x, so there is no handle",
                      (unsigned)handle);
        return;
    }
    pad.read = state;
    pad.handle = handle;
    ps4abi_stepped("state", words, sizeof words, read_state, &pad);
}
