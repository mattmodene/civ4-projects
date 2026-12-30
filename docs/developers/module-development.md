# Module development

**Purpose**: What to know before a module does more than log: life cycle, safety rules, options, patching, versions, testing, releases and licences.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

Read [your first module](./first-module.md) first. This page is a map. The exact rules are in civ4-mod-loader's documents, linked here at release `v0.1.0`. On 2026-12-30 the loader's `main` branch on GitHub was the same commit. `main` may move on; the release does not.

Where this page and the loader's documents differ, the loader's documents are right.

## What to read

| Topic | Document |
|---|---|
| The module interface, with comments on every function | [`sdk/civml_sdk.h`](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/sdk/civml_sdk.h) |
| Why the interface is as it is | [SDK-001](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/sdk/SDK-001-module-abi-and-hostapi.md) |
| Mod PDB data, engine data writes, detours | [Module author guide](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/module-author-guide.md) |
| C++ without a runtime | [Coding standard](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/coding-standard.md) |
| Build rules you can reuse (the build kit) | [CML-005](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/cml/CML-005-shared-build-kit-for-consumer-repositories.md) |

For a larger, real example, read [civ4-engine-fixes](https://github.com/mattmodene/civ4-engine-fixes). It keeps a hash-checked copy of the build kit in its repository. The [hello-module](../../examples/hello-module/README.md) instead fetches the loader release at a fixed commit, which is simpler to start with.

## Life cycle

1. The loader loads your DLL and calls `module_describe`. A module set to `enabled=false` is never loaded.
2. The loader calls `module_init` once. This is normally early, at the loader's first safe point, **whatever your `needs` say**. The mod's DLL and Python are usually not there yet.
3. It calls `module_on_phase` as the game reaches each phase.
4. If it disables your module, it undoes your patches and calls `module_shutdown`. This also happens when your `module_init` returns an error, so `module_shutdown` must work after a half-done start.

The loader does not undo data you changed with `data_write` or by hand. **Restore it yourself.** See [writing engine data](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/module-author-guide.md#writing-engine-data).

Module DLLs are never unloaded while the game runs. A normal exit does **not** call `module_shutdown`. Handle `CIVML_PHASE_SHUTDOWN` for work at exit, and do not count on it: a crash delivers nothing.

### Phases and contexts

The phases are `loaded`, `code-ready`, `gamedll-mapped`, `gamedll-ready`, `python-ready`, `d3d-ready` and `shutdown`. A **context** says what is safe at that moment. In context B, Windows holds its loader lock: do in-memory work only. In context C you can do normal work. `module_init` runs in context C.

A **hook** makes the game run your code. A **detour** redirects a function in the game. An **interpose** redirects the game's calls into a function the mod's DLL exports. Register hooks in `module_init`; the loader accepts them only there.

Do work that needs the mod's DLL or Python in `module_on_phase`, when that phase arrives. Only two kinds of module start `module_init` later:

- an **adapter** (see [any mod, or one mod](#any-mod-or-one-mod)), held until `gamedll-ready`;
- a module with `CIVML_NEEDS_AFTER_CODE_READY` (sidecar word `after-code-ready`), held until `code-ready`.

[HOST-002](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/host/HOST-002-lifecycle-phases.md) defines the phases.

Call the loader from the callbacks it gives you, not from threads you start. A few functions, `log` among them, may be called from any thread; the header marks them.

## Fail safe

The rule of the project is that a failure leaves the game running as if your module were absent ([CML-004](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/cml/CML-004-fail-safe-policy.md)).

- If you do not recognise the game or mod build, **stand down** (do nothing to the game) and log why. Never guess an address.
- Check every status the loader returns. Treat any non-zero value you do not know as a failure.
- Returning an error from `module_init` or `module_on_phase` disables your module. You can also call `request_disable` with a short reason.
- A bad setting should get a warning and a default, not a failure.
- Never crash, hang or show a message box. Never end the process.

Native code can still crash the game, above all inside a function you replaced. Read [before you detour a function](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/module-author-guide.md#before-you-detour-a-function).

## Options

Each module has its own section in `civ4ml.ini`, named after the module. Read a key with `option_get`. The keys `enabled`, `order` and `multiplayer` belong to the loader.

Declare every option in the sidecar, with its type, default and title. `make check` runs your module with good, out-of-range and broken values. It fails if you read a key you did not declare, or declare one you never read. Keep the default in the code and in the sidecar the same.

## `needs` and multiplayer

`needs` is a set of bits in the descriptor. The header lists them. Declare only what you use.

- `gamedll-mapped` and `gamedll-ready` say which phases you depend on. They do not delay `module_init`. If the loader cannot keep that promise, it disables your module and logs why.
- `after-code-ready` and `mod-adapter` do delay `module_init`, as listed under [life cycle](#phases-and-contexts).
- The others say what you use, such as a symbol map, Python or the per-game session check.

`effect` and `state` matter in multiplayer:

- A `presentation` module changes only what you see. It runs everywhere.
- A `gamestate` module can change the game's outcome. Declare the **session gate** need, call `session_gate` and **obey the answer**. The loader only gives a verdict. Your detours and patches keep running, so while the verdict is inert every one of them must call the original and change nothing.
- Ask at each new game and each load, and keep the answer until the next one. Register a handler with `map_watch` in `module_init` (it needs `abi_required` 1.3), and call `session_gate` from it on a new map (`INIT_BEGIN`) and on a load (`READY` with origin `LOAD`). `session_gate` works only on the game's Python thread, which is where that handler runs. Treat the game as inert until you have asked.
- In network and play-by-email games the verdict is inert unless the player opts in. Then every player needs the same module and settings.
- **A `gamestate` module without the session gate runs in network games too.** The loader only warns. Do not ship that.
- A module that declares saved state (`CIVML_STATE_SIDECAR`, saved beside the save game and unrelated to the `.module.ini` sidecar) is not loaded as a `gamestate` module in `v0.1.0`: the storage functions are not built.

Declare these honestly. [SDK-002](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/sdk/SDK-002-fix-state-persistence.md) is the policy.

## Patching the game

**Patch only through the loader.** Use its `patch`, `detour` and `interpose` functions. Do not change memory protection yourself and do not link a hooking library. The loader checks the bytes before it writes, refuses two modules that want the same place, and can undo your changes ([HOOK-001](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/hook/HOOK-001-loader-mediated-code-modification.md)).

You name a place by an export, by a symbol from the mod's PDB (the debug file some mods ship), or by a **hashed signature** (a check that the code at a place is the code you expect).

### Never publish game or mod bytes

A signature in your repository holds a mask and a hash, never the bytes themselves. Keep raw bytes on your own machine and out of Git.

**A short hashed window is as good as the bytes**, because they can be guessed from the hash. So:

- each window has at least 32 bytes that are not masked out;
- those bytes take at least 16 different values;
- no two published windows of the same file overlap.

The build kit's `tools/check-signatures.py` checks this. Run it if you publish signatures; the example has none and does not run it. The loader's [publication rule](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/cml/CML-002-publication-of-binary-derived-material.md), its [signature format](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/sighash-format.md) and its `tools/hash-signature.py` show how. The same goes for game or mod files, memory dumps, PDB files and symbol maps: do not commit them, and do not paste them into issues.

### Any mod, or one mod

- A **mod-agnostic** module works through the game's executable or through things every mod DLL offers. It should work with mods you have never seen.
- An **adapter** depends on the inside of a mod's `CvGameCoreDLL`. Only an adapter may patch a place inside the mod's DLL that it finds by address, signature or PDB symbol.

You declare an adapter in the descriptor, in one of two ways. Set `mod_scope` to the list of mod builds you support, or set the `CIVML_NEEDS_MOD_ADAPTER` bit to run on any mod DLL and let your signatures decide. Not both. The loader then holds your module until `gamedll-ready`. Without either, those sites are refused with `CIVML_ERR_NOT_PERMITTED`, however carefully you check them.

Prefer mod-agnostic. An adapter has to be checked again after each mod update. Adapters that read a mod's PDB also ship a list of the names they look up. The manager then builds the symbol map on the player's computer ([HOOK-004](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/hook/HOOK-004-pdb-symbol-maps.md), and the manager's [profile notes](https://github.com/mattmodene/civ4ml-manager/blob/v0.1.0/docs/cli-user-guide.md#profiles-profile)).

## Versions

The module interface is `1.7` in release `v0.1.0`. Within a major version, the interface only grows at the end. Your `abi_required` should be the **lowest** version that has what you call, in both the descriptor and the sidecar. The loader and the manager refuse a module that needs more than the loader offers.

The releases are also **0.x alpha**: the interface, the file layout and the build kit may change in any minor release. There is no promise of compatibility between kit versions. So pin an exact loader release, say which one you built against, and test again before you move to a new one.

## Testing

- `make check` runs on your machine without the game or Wine.
- Put your logic in plain functions and test them with ordinary native tests. The kit's `mk/native-test-core.mk` helps.
- The loader has its own Wine tests with a stand-in program in place of the game ([`tests/wine/`](https://github.com/mattmodene/civ4-mod-loader/tree/v0.1.0/tests/wine)). The example was run that way by hand, with a test script that is not part of the example.
- None of this replaces a run in the real game. Say in your release notes what you ran and what you did not.

When testing in the game, keep a copy of your saves. After several games in a row that do not end cleanly, the loader starts disabled: see [the crash-loop breaker](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/user-notes.md#the-crash-loop-breaker).

If you have a crash address inside a mod's DLL, [civ4-debug-tools](https://github.com/mattmodene/civ4-debug-tools) can turn it into a function name using the mod's PDB. It works on your own copies of those files.

## Releasing

1. Set the new `version` in the sidecar and in the descriptor. It has three parts, such as `0.2.0` (SemVer).
2. Run `make clean`, then `make stage`.
3. Zip the contents of `stage/play/` inside one folder, for example `my-module-0.1.0`. Do not edit the files: `MANIFEST.sha256` records their hashes.
4. Publish a hash of the zip with it.
5. Tell players: which loader release it needs, which game stores and mods you tested, what each option does, and how it behaves in multiplayer.

Players unpack the zip and follow [add a module from another author](../users/modules.md#add-a-module-from-another-author). The loader comes from its own release, so leave it out of your stage.

The stage format is [HOST-007](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/architecture/adrs/host/HOST-007-for-play-stage-layout-and-game-folder-mapping.md). Use your own name as `producer`, and increase `producer_version` with each release. The example's script uses the module's name and the sidecar's version.

## Licensing and rights

- Choose a licence for your own code. The loader is MIT. Your DLL includes a little of its code, so ship its licence notice with your module (the example puts it in `tools/licenses/`). If you copy loader files into your repository, keep their notices.
- The DLL may also hold small compiler support routines from the toolchain. Check the [LLVM licence](https://llvm.org/LICENSE.txt) if that matters to you.
- Respect the rights of the game and of each mod. **Never defeat DRM** or unpack a protected executable. **Never redistribute game or mod code or files.** If a mod's team or the game's rights holder objects, stop.
- civ4-mod-loader, civ4-projects and these guides are not affiliated with Firaxis, 2K or any mod team.

## Reporting problems

Problems with the loader or the manager go to their own repositories; see the [start page](../../README.md#where-to-report-what). Those projects take issues and discussions, not pull requests or patches.
