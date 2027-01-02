# Hardware runs, as received

Text a console printed, kept as the input `ps4-abi ingest-klog` reads into `measured/hardware/`
(decision-9, `docs/hardware-schema.md`). ⚠ Never a console binary: only what a measurement program
logged.

Each run is two files:

- **`<run>.klog`**: the run's `<118>sce.*` lines, cut byte for byte from the raw capture the record
  names. `ps4-abi klog-extract` cuts it and `ingest-klog --raw` checks it. The raw captures stay
  outside the repository, in `~/.cache/ps4-abi-hw/`, because they are the console's whole system log.
- **`<run>.json`**: written by a person. It records the harness commit, the chain of custody, which tag
  called which function, void results with their reasons, and values that match something the console
  logged elsewhere. It holds no number the ingest reads; every checkable claim in it is checked
  against the klog.

A run on a PS4 lies here, and a run on a PS5 in `ps5/`; its record says `"platform": "ps5"`, and it
backs nothing of a PS4's. Its klog has no `<118>` and no time, because a PS5's log puts no tag before a
program's line.

Since ABI-83 a run recorded by `ps4-abi record` (or `ps4-abi run`, ABI-56) is a directory,
`hardware/<run>/`, holding `run.klog`, a generated `run.json` (`orbatlas-hw-run-dir/1`) and the experiment's
source; `docs/hardware-schema.md`, "Recording a run". The experiments themselves are in
`hardware/experiments/`. The flat runs below stay as they were received.

| run | harness (orbsdk) | package | what it gives |
|---|---|---|---|
| `2026-09-23-orb88a` | `research/orb-88` @ `7c90376` | unattributed | **nothing**: its control failed (`NOT_INITIALIZED`, no `sceUserServiceInitialize`), which is the control working |
| `2026-09-23-orb88b` | `research/orb-88` @ `b5e7dd9` | unattributed | users 16, padstate 120 |
| `2026-09-24-abi89a` | `research/abi-8-9` @ `3884b0c` | unattributed | the ABI-8 five and the calibrations. It then died on the unloaded libSceImeDialog (`PRX_NOT_RESOLVED_FUNCTION`) |
| `2026-09-24-abi89b` | `research/abi-8-9` @ `85220cd` | `g1smoke-ORBS00007-abi89b-1027-20260924.pkg` | everything: ABI-8, ABI-9, and the pad searches, which are void |
| `2026-09-24-orb91` | ORB-91 @ `5e9cebc` (**stamped**) | stem `g1smoke-ORBS00007-orb91` | the same probes on another build, repeating every extent and the 96-byte floor; its own stamp ties it to its build (ABI-27) |
| `2026-09-24-orb93a` | ORB-93 @ `17d3958` (**stamped**) | `g1smoke-ORBS00007-orb93-1701-20260924.pkg` | adds `sceKernelGetSystemSwVersion`: it writes [8, 40) whether told 0x28 or 0x40, and does not write back the size field, which is an input; so no size (ABI-27) |
| `2026-09-24-orb93b` | ORB-93 @ `17d3958` (**stamped**) | stem `g1smoke-ORBS00007-orb93` | the same build relaunched at 18:11; one stamp for both runs, told apart by line range and appId |
| `2026-12-29-orb79-kernel` | orbsdk `ps4-kernel-structs` @ `55a8dfd` (**stamped**) | `kernel-structs-ORBS00040-2051-20261229.pkg` | what the kernel writes for `sceKernelVirtualQuery` (72 bytes, over ten kinds of address), `sceKernelGetAppInfo` (72) and `sceKernelGetModuleInfo` ([8, 352), only with the size 0x160). `vqdirgpu` is void: a letter of its name is the second fill. No pooled mapping was made. The calls that are wrong on purpose (a process or module that does not exist, an unmapped address, other sizes) are in the klog as context, not as targets |
| `2027-01-01-ime-constants` | orbsdk `ime-constants` @ `fcdf452` (**stamped**) | stem `ime-constants` | the numbers of the keyboard's modifiers and lights and of the IME dialog's settings, each beside the key that a person held or what they answered that they saw; the program's own lines without the clock. The keyboard has no right GUI key and right Ctrl was pressed in its place, so that answer is left out |
| `ps5/2027-01-01-kernel-structs-ps5` | orbsdk `ps4-kernel-structs` @ `8b844b4` (**stamped**) | stem `kernel-structs-ORBS00040` | the same program on a **PS5** at 13.60: `sceKernelVirtualQuery` (72 bytes, over twelve kinds of address, pooled memory among them), `sceKernelGetAppInfo` (88) and `sceKernelGetModuleInfo` ([8, 352), only with the size 0x160). Nothing is void. For committed pooled memory (`vqpool`) the memory type at +0x1c is 0x0f where type 0 was asked for; for the two direct mappings (`vqdir`, `vqdirgpu`) it is the type asked for. It backs PS5's entries alone |
| `ps5/2027-01-02-orb-measure3-ps5-a3` | orbsdk `orbdata-fields` @ `6d3f79e` (**stamped**) | stem `struct-fields-ORBS00053` | on a **PS5** at 13.60, sending 3840 x 2160: `sceVideoOutGetFlipStatus` (128 bytes: the count, the argument, the flips that wait, the buffer), `sceVideoOutGetResolutionStatus` (48: the output's size, twice, and not the buffer's), `sceVideoOutGetVblankStatus` (40), `sceKernelGetModuleInfo` (the name), `sceKernelGetAppInfo` (the title id), `sceAudioOutGetPortState` (16: a count of channels, which is 2 for a port opened with 8) and `sceKernelPollEventFlag` (8). `wait0` is void: one fill equals a byte of a time |
| `ps5/2027-01-02-orb-measure3-ps5-a4` | orbsdk `orbdata-fields` @ `6d3f79e` (**stamped**) | stem `struct-fields-ORBS00055` | the same program under a second title id, which shows the title id's place. `vbl4`, `flip4` and `padread` are void for the same reason |
| `ps5/2027-01-02-orb-measure3-ps5-b1` | orbsdk `orbdata-fields` @ `6d3f79e` (**stamped**) | stem `input-fields-ORBS00054` | the dumps of a run in which a person used the pad, a mouse and a keyboard: `scePadReadState` (120 bytes: how many fingers touch the touch pad), `scePadGetControllerInformation` (28), `sceKeyboardReadState` (96: how many keys are held), `sceMouseRead` and `sceKeyboardRead` (they return how many entries they wrote, so nothing in them is held to a known value). `touchtl1`, `touchbl1` and `touchtwo1` are void: one fill equals a byte |
| `ps5/2027-01-02-orb-measure3-ps5-b1-person` | orbsdk `orbdata-fields` @ `6d3f79e` (**stamped**) | stem `input-fields-ORBS00054` | the same run of the program, its lines with `inp.`: the numbers of the pad's buttons, triggers and sticks, the mouse's buttons, the keyboard's modifiers and the three bytes of the light bar, each beside what the person did or saw |

| run (directory) | harness (ps4-abi) | what it gives |
|---|---|---|
| `2026-09-25-hello-9` | `hello.c` @ `d7a7667-dirty` | built and sent by `ps4-abi run`: its stamp, firmware `11.008.001`, and `sceKernelGetSystemSwVersion` called with rc 0; measures nothing |
| `2026-09-25-dlsym-2` | `dlsym.c` @ `d7a7667-dirty` | syscall 591 with handle 0 resolves nothing (rc 0x3, carry set) before and after syscalls 659 (count 1) and 592 (count 33); no firmware stamp; measures nothing |
| `2026-09-26-modlist` | `modlist.c` @ `65d1df9-dirty` | the module listing (ABI-85): syscall 592 and `sceKernelGetModuleListInternal` list 33 handles (`0 8193 2 17 …`), syscall 659 and `sceKernelGetModuleList` one, with SDK `0x11008001`; measures nothing |
| `2026-09-26-guardcatch` | `guardcatch.c` @ `64480f0-dirty` | the runtime's guarded probe (ABI-87) reading its own guard page: every read past the boundary faulted and was caught, and the search bisected to 256 bytes; measures nothing of Sony's |
| `2026-09-26-twofills2` | `twofills2.c` @ `930e889-dirty` | two fills of eleven libkernel out-parameters, the control `sigemptyset` writing exactly 16 bytes (ABI-84, ABI-32); `twofills1`, the same run with a convention for its control, was withdrawn by the owner and its raw capture kept in `~/.cache/ps4-abi-hw` |

⚠ `d7a7667` was a commit on the ABI-56 branch before it was rebased and squashed into `9801726`, and the build was
`-dirty` besides: neither run's binary sha256 can be reproduced from a commit on `main`. The later directory runs
are `-dirty` too, each stamped with the commit its build started from.

The first four come from one raw capture, `ps4-klog-20260923-074919.log` (sha256 `9760bc9a…`). The owner's
klog client saved it on the host from 07:49 on 2026-09-23 to 14:31 on 2026-09-24. `orb91` comes from
`ps4-klog-20260924-143138.log`, copied while the capture was still being written: its pinned sha256
(`920d1ada…`) is that of a prefix, frozen in `~/.cache/ps4-abi-hw`.

⚠ **The first four logs carry no build stamp of their own.** Each run's tie to its commit is the orbsdk session's
attribution, and it rests on two lines of evidence:

- the commit minute, which comes before the run's;
- the probe set, including the probes each run did **not** print.

⚠ The probe set identifies a commit only because the probes **changed** between these builds. Two runs
from one commit, or two commits with the same probe set, would be indistinguishable. Commit-minute
bracketing alone is circumstantial: it assumes every build ran promptly and in order, which held here.

The HHMM in a package name is the minute of the deploy (orbsdk `tests/g1-smoke/build.sh`), not a build or
commit time. Three package names are recorded nowhere: the operator's tag text existed only on the command line. They are unattributed rather than guessed. decision-9
requires every future run to print its own stamp.

Since orbsdk ORB-91 a run prints `stamp commit … package … title …` and `stamp firmware …` before
anything else. `ingest-klog` checks them against the run's record: commit and title must be equal,
the record's firmware must begin the stamp's, and the record's package must **begin with** the stamped
stem, because the file on the console adds the deploy minute and date.

## What may and may not be read from these

- ⚠ `lightbar` and `vibrate` in `abi89b` are **void**. After the first fault every rc is `0x8002000b`
  (EDEADLK): the fault's `siglongjmp` left libScePad's lock held. The line `READ EXTENT FLOOR 2 bytes`
  is an artefact of that.
- ⚠ The `sce.abi9 imeinit` line after the searches is the harness author's prediction, and the data
  refuted it. It is not a conclusion.
- Everything after `   <- ` on a line is the author's prose, not data. The parser discards it.

## Whose console, and what was removed

- Every run here ran on the owner's own PlayStation 4 (firmware 11.00), with test packages built
  from the owner's own sources. Nothing was taken from anybody else's console.
- The console's user id is replaced by `<user>` in every klog, record and measurement (orbatlas
  decision-14); `ingest-klog` and the data's validator refuse
  a file that holds one unmasked. No serial number, account id or IP address is recorded. A UUID that the
  kernel made is recorded as it was.
- A klog is almost entirely the harness's own output. The few lines the system printed in the same
  window (the shell reporting the active user, the launcher starting the package) are kept only where
  a record leans on them, as short status messages.

## Licence

The records and the harness's output are the owner's and fall under this repository's licence
(`LICENSE`, the Unlicense). The system lines quoted in a klog are the console's own output, not the
owner's: no licence is given for them, and they are kept only as a factual record of a run.

## Prior art

Recording what test programs print on the real hardware, and publishing that output as the
reference other implementations are checked against, is long-standing practice in console
emulation: [pspautotests](https://github.com/hrydgard/pspautotests) (PSP, the `.expected` files
PPSSPP is tested against), [ps3autotests](https://github.com/RPCS3/ps3autotests) (PS3, RPCS3),
[HardwareTests](https://github.com/PCSX2/HardwareTests) (PS2, PCSX2),
[hwtests](https://github.com/dolphin-emu/hwtests) (GameCube and Wii, Dolphin) and
[mooneye-test-suite](https://github.com/Gekkio/mooneye-test-suite) (Game Boy). A run here is the
same idea: the program's source is named, its expected result written down, and its output kept.
