/* ABI-87: does the runtime's guarded probe catch a fault on a PROT_NONE page and leave the process
 * running? The control of the whole matter (docs/console-experiments.md): the runtime reads its own
 * guard page, and the run says whether every read past the boundary was caught and the process kept
 * going. It measures no Sony function, so it ingests nothing; it only establishes the catch, which a
 * real read-extent search on a function then rests on.
 *
 * The "function under test" is the runtime's own read of a fixed span, so the only thing that can
 * fault is reading the guard page. `ps4abi_read_extent` probes N=4096 (all readable, must not
 * fault), N=1 (must fault), then bisects to the smallest N that returned — which is the span read.
 *
 * ps4-abi table
 * context guard
 */
#include "ps4abi.h"

/* How many bytes the "call" reads from the buffer, whatever is readable. Below this the read crosses
 * into the guard page and must fault; at or above it, it does not. So the search's floor is this. */
#define READ_SPAN 256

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

void ps4abi_main(void)
{
    struct ps4abi_guard g;
    if (ps4abi_guard_open(&g, read_fixed, 0) != 0) {
        ps4abi_note("guardcatch: the guard did not open; nothing to establish");
        return;
    }
    ps4abi_note("guardcatch: the guard is open; the floor should come out at %u", (unsigned)READ_SPAN);
    ps4abi_read_extent("guard", 0xAA, ps4abi_guard_probe, &g);
    ps4abi_note("guardcatch: the process is still running after the search");
}
