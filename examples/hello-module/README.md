# hello-module

**Purpose**: The smallest useful module for civ4-mod-loader, with everything needed to build it and hand it to civ4ml-manager.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

The module changes nothing in the game. When it starts it writes one line to the loader's log. You can set that line with its `greeting` option. When the game closes it writes a goodbye line.

For a walk through the code, read [your first module](../../docs/developers/first-module.md).

## What you need

- Linux on x86_64. The pinned compiler is built for that host only.
- `git`, GNU `make`, `bash`, `curl`, `tar`, `xz`, `sha256sum`, `python3`.
- A C++20 compiler for your own machine (`clang` or `gcc`) with its sanitizer runtimes. The checks use it. It does not build the DLL.
- A network connection for the first build, and about 1 GB of free disk space. Most of it is the Windows compiler.
- A folder path **without spaces**. A path with a space does not work, and the Makefile stops with a message.

Wine and the game are not needed to build.

## Build

Run these in this folder, one command at a time:

```bash
make fetch    # clone civ4-mod-loader v0.1.0 into .loader/ and check the commit
make          # build build/hello-module.dll; the first run downloads the pinned compiler
make check    # the loader's checks on the DLL, the sources and the sidecar
make stage    # write stage/play/
```

`make fetch` must be a separate command. The other targets need the files it fetches.

`make clean` removes `build/` and `stage/`. It keeps `.loader/`.

The Makefile pins one loader commit. To move to another release, change the three `LOADER_` lines, delete the `.loader` folder and run `make fetch` again.

## What you get

`stage/play/` is a **stage**: a folder civ4ml-manager can install from.

```text
stage.ini                                 what kind of stage this is, and who made it
MANIFEST.sha256                           a hash for every other file
civ4ml/modules/hello-module.dll           the module
civ4ml/modules/hello-module.module.ini    its description (the sidecar)
civ4ml/civ4ml.ini                         default settings, not installed by the manager
tools/licenses/                           the loader's licence, not installed
```

A stage with one module does not hold the loader. Your profile takes the loader from the [loader release](https://github.com/mattmodene/civ4-mod-loader/releases/tag/v0.1.0).

## Files

| File | What it is |
|---|---|
| `module/hello_module.cpp` | The module |
| `module/hello-module.module.ini` | The sidecar |
| `module/hello-module.ini` | Default settings |
| `stage-manifest.txt` | The file list the checks read |
| `Makefile` | Fetch, build, check and stage |
| `tools/stage.sh` | Writes the stage |

## What was tested

Tested on 2026-12-30, on Linux, against civ4-mod-loader `v0.1.0`:

- `make fetch`, `make`, `make check` and `make stage` from a clean copy. The loader's stage checker accepted the stage.
- Under Wine, with the loader's own test program in place of the game: the module started, logged the greeting, honoured a changed option, refused one that was too long, stayed unloaded with `enabled=false`, and said goodbye at exit.
- The released civ4ml-manager `v0.1.0` command line, on a made-up game folder: it installed the loader release and this stage. Those installed files then ran under Wine in the same test program.

**Not tested: this module has never run in the real game.** The manager's desktop window was not used with it either.

## Licence

This example is [MIT](../../LICENSE). The built DLL also holds a small amount of code from civ4-mod-loader (MIT), so keep its licence notice with any DLL you share. The stage already carries it in `tools/licenses/`.
