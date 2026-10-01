# orbdata

Measurements of the PlayStation 4's system API and the names a person chose for them, opened and
made by [orbatlas](https://github.com/orbkit-dev/orbatlas). `orbatlas.toml` says which orbatlas
made the data, where each data directory is and what the store must hold to make it again.

| directory | holds | written by |
|---|---|---|
| `measured/` | arity floors and ceilings, widths, offsets, sizes, write extents | orbatlas, from Sony's binaries; never hand-edited |
| `external/` | facts somebody else established (ps4libdoc's exports, FreeBSD's manual lines) | orbatlas, from a pinned source; never hand-edited |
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
