<p align="center">
  <img src="assets/banner.svg" width="100%" alt="orbdata: what the PlayStation 4 and 5 system API looks like, measured, and every fact with its source.">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/consoles-PS4%20%7C%20PS5-3355dd" alt="PS4 and PS5">
  <img src="https://img.shields.io/badge/format-YAML%20%7C%20JSON-3355dd" alt="YAML and JSON">
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-Unlicense-3355dd" alt="Licence: Unlicense"></a>
  <a href="#proudly-vibecoded"><img src="https://img.shields.io/badge/proudly-vibecoded-7844ff" alt="Proudly vibecoded"></a>
</p>

<p align="center">
  <a href="#what-is-here">What is here</a> ·
  <a href="#one-fact-and-its-source">One fact, and its source</a> ·
  <a href="#using-it">Using it</a> ·
  <a href="#correcting-it">Correcting it</a> ·
  <a href="#licence">Licence</a>
</p>

Sony does not publish how the system API of its consoles looks. orbdata holds what can be found out: what a measurement of the
consoles' own libraries shows, and the names, types and descriptions chosen for the rest. [orbatlas](https://github.com/orbkit-dev/orbatlas)
writes and checks it, and generates the headers of [orbabi](https://github.com/orbkit-dev/orbabi) from it.

**Want only the headers?** Take them from [orbabi](https://github.com/orbkit-dev/orbabi).

## What is here

| Directory | Holds | Written by |
|---|---|---|
| 📏 `measured/` | how many arguments a function takes, widths, offsets, sizes, what it writes | orbatlas, from Sony's binaries; never edited by hand |
| 🏷️ `names/` | names, types and descriptions of functions, parameters, fields and constants | language models and a person |
| 📝 `annotations/` | names for code as the decompiler shows it, for one image | language models and a person |
| 🎮 `hardware/` | what a console printed when a measurement program ran | a person's record of the run, and the program's lines |
| 📦 `external/` | facts that others established: ps4libdoc's exports, ps5rs's names, lines of FreeBSD's manual | orbatlas, from a pinned source; never edited by hand |
| 📋 `sets/` | lists of the functions that a program needs | a person |

`orbatlas.toml` says which orbatlas made the data and what is needed to make it again.

**No console binary is in this repository.** The ones that were measured stay with the person who measured them.

## One fact, and its source

A choice keeps its source: where it was read, and who read it. Here a parameter of `scePadReadState`, from `names/libScePad.yaml`, shortened:

```json
{"name": "handle", "type": "int32_t", "doc": "Handle of an open pad.",
 "sources": [{"for": ["type"], "kind": "model-reading", "image": "libScePad.sprx",
              "at": "0xd05", "insn": "mov r15d, edi", "model": "claude-opus-5-6"}]}
```

orbatlas refuses a choice that contradicts a measurement.

## Using it

Open it with orbatlas: `orbatlas <this directory>`, or name it as `project = "<path>"` in `~/.config/orbatlas/config.toml`.
[orbatlas's README](https://github.com/orbkit-dev/orbatlas#readme) says how to build it, and how to use it from the command line.

## Correcting it

A wrong name, type or description is corrected here, in `names/`, and not in orbabi. Open [an issue in the community repository](https://github.com/orbkit-dev/community/issues),
or a pull request here, and say what shows it: an instruction, or a run on a console. Never attach a console's binaries, or a log with its identifiers.

## The repositories

| Repository | Holds |
|---|---|
| 🧰 [orbsdk](https://github.com/orbkit-dev/orbsdk) | the SDK: write C and C++ for both consoles |
| 📖 [orbabi](https://github.com/orbkit-dev/orbabi) | the generated headers and manual pages |
| 📏 **orbdata** | the measurements, and the names chosen for what they cannot show |
| 🔬 [orbatlas](https://github.com/orbkit-dev/orbatlas) | the tool that measures, names and generates |

## Proudly vibecoded

OrbKit is made by one person and a lot of Claude. Most of the names and descriptions here were chosen by language models that read the
disassembly, almost all of them Claude. It is not hidden in the data either: a commit of theirs has a `Model:` line, and a name
or description that a model chose names the model and the instruction it was read from. What orbatlas measures does not come from a model.

## Licence

What the owner wrote and measured here (`measured/`, `names/`, `annotations/`, `sets/`, the
records in `hardware/`) is released under the Unlicense (`LICENSE`): use it for anything, no
conditions.

Not covered, because it is not the owner's to license:

- `external/` holds facts collected by others, each with its own terms: `external/ps4libdoc/` is
  [ps4libdoc](https://github.com/idc/ps4libdoc)'s export list (credited in its README; it states no
  licence), `external/ps5rs/` is names from [ps5rs](https://github.com/claimore22/ps5rs)'s list
  (credited in its README; that project is GPL-2.0-only, and its README says that its names were
  sourced from [SharpEmu](https://github.com/sharpemu/sharpemu)'s community catalog, GPL-2.0),
  `external/freebsd-man/` holds lines of FreeBSD's manual pages under their BSD notices.
- the few system lines quoted in `hardware/*.klog` are the console's own output, kept as a record
  (`hardware/README.md`).
- the names of Sony's functions, structures and constants are facts of the interface they belong
  to; this repository claims nothing in them.

This project is not affiliated with or endorsed by Sony Interactive Entertainment.
"PlayStation" is a trademark of Sony Interactive Entertainment Inc.

The history before orbatlas is that of ps4-abi (its b2e04c4), cut to these directories.
