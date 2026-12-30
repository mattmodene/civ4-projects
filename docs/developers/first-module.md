# Your first module

**Purpose**: Build the example module, install it with civ4ml-manager, find it in the log and change it.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

A **module** is one Windows DLL that [civ4-mod-loader](https://github.com/mattmodene/civ4-mod-loader) loads into Civilization IV: Beyond the Sword. You do not need to change the loader, and you do not need anyone's permission or private tools: the header, the build rules and the compiler are all public.

This guide uses the [hello-module example](../../examples/hello-module/README.md). It only writes to the log, so it is a safe first step. It is written for release `v0.1.0`, which is **alpha**.

> The example has been built, staged, installed with the manager into a made-up game folder, and run under Wine with the loader's test program. **It has never run in the real game.** If you try it there, please send a validation report.

## 1. Prerequisites

To build: see [what you need](../../examples/hello-module/README.md#what-you-need). In short: x86_64 Linux, `git`, `make`, `curl`, `python3`, a C++20 compiler for your own machine, and a folder path without spaces.

To run it in the game: your own copy of Beyond the Sword, set up as in the [install guide](../users/install.md). That guide also covers the launch override. Without it the game runs as if nothing were installed.

## 2. Get the code and build it

```bash
git clone https://github.com/mattmodene/civ4-projects.git
cd civ4-projects/examples/hello-module
make fetch
make
make check
make stage
```

- `make fetch` clones the loader's `v0.1.0` release into `.loader/` and checks that it is the expected commit. Nothing from the loader is copied into this repository.
- `make` builds `build/hello-module.dll`. The first run downloads the compiler the loader pins and checks its hash. Warnings are errors.
- `make check` checks that the DLL imports nothing unexpected, has no code that would run at load time, includes only the allowed standard headers, and agrees with its description file, called the **sidecar**.
- `make stage` writes `stage/play/`. It ends with `staged: stage/play`.

A **stage** is a folder civ4ml-manager installs from. It holds your files, a marker (`stage.ini`) and a hash list (`MANIFEST.sha256`). Do not edit files in it: the hashes would no longer match. Run `make stage` again instead.

## 3. Add it to the manager and enable it

You also need the loader release, unpacked, as in the [install guide](../users/install.md).

### In the app

These are the steps of [add a module from another author](../users/modules.md#add-a-module-from-another-author). They were not run for this example.

1. **Advanced**, **Game folders**, **Add a folder of downloaded files...**: add `stage/play`, and the loader folder if you have not.
2. **Modules**: make a new profile (keep **Install the mod loader** ticked, with both folders), or add the `stage/play` folder to a profile you have.
3. Under **Add a module**, type `hello-module` and click **Add module**.
4. Click **Apply now**, read the plan and confirm.

A module is **enabled by being listed** in the applied profile. Removing it from the profile and applying again removes its files.

### On the command line

These commands were run on a made-up game folder. Get the program out of the AppImage as in the [install guide](../users/install.md#command-line-route). Replace the paths with yours, and use `--store heroic` for the GOG copy. Close the game first.

```bash
# make a profile with the loader and your module
civ4ml-manager profile new hello --purpose play --loader \
  --stage /path/to/civ4-mod-loader-0.1.0-version \
  --stage /path/to/civ4-projects/examples/hello-module/stage/play \
  --module hello-module

# dry run: prints the plan and a code, writes nothing to the game
civ4ml-manager profile apply hello --store steam --game-dir "/path/to/Beyond the Sword"

# perform it with the code the dry run printed
civ4ml-manager profile apply hello --store steam --game-dir "/path/to/Beyond the Sword" --yes plan:XXXXXXXXXXXXXXXX
```

The manager installs `civ4ml/modules/hello-module.dll` and its `.module.ini` next to the loader, and writes `civ4ml/civ4ml.ini` from your profile. It accepts a stage from any author.

The manager does not copy the settings file in your stage. With no option set in the profile, the module uses its built-in default.

## 4. Look in the log

Start the game, wait for the main menu and quit. Then open the newest log, in the app under **Advanced**, **Status and logs**, or:

```bash
civ4ml-manager logs list --store steam --game-dir "/path/to/Beyond the Sword"
civ4ml-manager logs show NAME --store steam --game-dir "/path/to/Beyond the Sword"
```

The logs are also in the game's `civ4ml` folder. These are the lines from the Wine test (the start of each line is a sequence number, a time, a thread id and a level):

```text
core module: module=hello-module described version=0.1.0 file=hello-module.dll
core mod: level=info module=hello-module Hello from my first module
core init: modules initialised modules=1 active=1 disabled=0 held=0 skipped=0
core mod: level=info module=hello-module goodbye: the game is closing
```

If `hello-module` is not there, look for a `WARN` or `ERROR` line that names it. No log at all means the loader did not load: see [troubleshooting](../users/troubleshooting.md).

## 5. How it works

Four things make up the module.

### The descriptor

[`module/hello_module.cpp`](../../examples/hello-module/module/hello_module.cpp) includes one header, the loader's `sdk/civml_sdk.h`. `module_describe` returns a small struct that the loader reads before it starts anything:

- the **name**, which must equal the DLL's file name without `.dll`;
- the oldest version of the module interface, the **ABI**, that the module needs (here 1.0);
- **effect** `presentation`: it cannot change the outcome of a game;
- **state** `none`: it keeps nothing that belongs in a save;
- **needs** `0`: it depends on no particular phase and on nothing from the mod's DLL or Python.

### The exports

The loader calls four functions, marked `CIVML_MODULE_EXPORT`:

- `module_describe`: return the descriptor.
- `module_init`: start. It gets the **HostApi**, a table of functions such as `log` and `option_get`. The example keeps the pointer, reads its option and logs.
- `module_on_phase`: the loader reports steps of the game's start and end. The example logs at `CIVML_PHASE_SHUTDOWN`.
- `module_shutdown`: called only if the loader **disables** the module, which includes a `module_init` that returned an error. A normal exit does not call it. So the example checks that it has the HostApi before it uses it.

`log_greeting` accepts the option only if it is short enough and printable. Otherwise it warns and uses the default. A bad setting never stops the module or the game.

There is no `printf`, `strlen`, `new` or exception in the file. A module is built without the C runtime. The rules are in the loader's [coding standard](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/coding-standard.md).

### The sidecar

[`module/hello-module.module.ini`](../../examples/hello-module/module/hello-module.module.ini) describes the module to tools without running it, including each option. `make check` fails if it disagrees with the source. The format is [SDK-004](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/sdk/SDK-004-module-metadata-sidecar.md).

### The build and the stage

The [Makefile](../../examples/hello-module/Makefile) uses the loader's shared build rules (its "build kit") from `.loader/`. [`tools/stage.sh`](../../examples/hello-module/tools/stage.sh) writes the stage with the loader's staging helpers and runs the loader's stage checker on it.

## 6. Change it

### Change the setting

No rebuild is needed. In the app, type `greeting=Hi there` in **Options**, click **Save options** and apply. On the command line:

```bash
civ4ml-manager profile set-option hello --module hello-module --option 'greeting=Hi there'
```

Then apply the profile again (dry run, then `--yes`).

### Change the code

Edit a log message in `module/hello_module.cpp`, then:

```bash
make stage
```

and apply the profile again. The plan then installs the new DLL. Keep the `stage/play` folder where it is, because the profile remembers its path.

### Give it your own name

The name appears in several places. These commands rename the module to `my-module`:

```bash
make clean
mv module/hello-module.module.ini module/my-module.module.ini
mv module/hello-module.ini module/my-module.ini
sed -i 's/hello-module/my-module/g' Makefile stage-manifest.txt module/my-module.module.ini \
  module/my-module.ini module/hello_module.cpp
make stage
```

Run `make fetch` first if you have no `.loader/` folder. In your profile, list `my-module` instead of `hello-module`. You can rename the `.cpp` file too if you also change `SOURCE` in the Makefile.

Also give your module its own `title`, `summary` and `version` in the sidecar. The `version` has three parts, such as `0.2.0`, and must match the one in the source.

To add a second `.cpp` file, put it in `module/` and add it to `SOURCE` in the Makefile. Headers in `module/` are checked too.

## Next

[Module development](./module-development.md) covers the life cycle, the safety rules, patching the game, and releasing your module.
