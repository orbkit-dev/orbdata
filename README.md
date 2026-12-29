# orbdata

Measurements of the PlayStation 4's system API and the names a person chose for them, opened and
made by [orbatlas](https://github.com/orbkit-dev/orbatlas). `orbatlas.toml` says which orbatlas
made the data, where each data directory is and what the store must hold to make it again.

| directory | holds | written by |
|---|---|---|
| `measured/` | arity floors and ceilings, widths, offsets, sizes, write extents | orbatlas, from Sony's binaries; never hand-edited |
| `external/` | facts somebody else established (ps4libdoc's exports, ps5rs's names, FreeBSD's manual lines) | orbatlas, from a pinned source; never hand-edited |
| `hardware/` | what a console printed when a measurement program ran | a person's run record and the harness's lines |
| `names/` | function, parameter, field and type names | a person |
| `annotations/` | names for code as the decompiler shows it, keyed to one image | a person |
| `sets/` | lists of functions a consumer needs | a person |

No console binary is in this repository: the binaries the data was measured from live in the
person's store, outside it. The history up to here is ps4-abi's (its b2e04c4), cut to these
directories.

## Using it

Open it with orbatlas: `orbatlas <this directory>`, or name it as `project = "<path>"` in
`~/.config/orbatlas/config.toml`. Building orbatlas, the configuration file, the store and the
command line are in [orbatlas's README](https://github.com/orbkit-dev/orbatlas#readme).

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
