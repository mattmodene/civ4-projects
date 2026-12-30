# Troubleshooting

**Purpose**: What to do when the game runs as stock, a module turns itself off, the loader stops itself or the manager refuses a change, and what to put in a report.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

This page is for release `v0.1.0`.

## Where the logs are

The loader writes one log per game session into the **`civ4ml`** folder next to the game executable (the folder that holds `Civ4BeyondSword.exe`): `civ4ml-version-<time>-<number>.log`. The last five are kept. In the manager: **Advanced**, **Status and logs**, **Loader logs**, **Show**.

If the game folder cannot be written to, the logs go to a `civ4ml` folder in the per-user data directory inside the Proton or Wine prefix.

Look for `WARN` and `ERROR` lines first. The loader removes your home directory and user name from log lines, but read a log before you post it.

## The game runs as if nothing is installed

Check, in order:

1. **Is there a new log?** No new log means the loader did not load.
2. **The launch override.** Steam launch options: `WINEDLLOVERRIDES="version=n,b" %command%`. Heroic: environment variable `WINEDLLOVERRIDES` with value `version=n,b`. The manager can check it: **Advanced**, **Game folders**, **Launcher check** (or `civ4ml-manager preflight`).
3. **Is the profile applied?** **Advanced**, **Status and logs** shows the profile in the game folder. The Play page's checklist shows any step still to do.
4. **The right game folder and mod.** With two installs, check which **Game** you chose.
5. **Did the loader turn itself off?** See [crash-loop breaker](#the-loader-stopped-loading-crash-loop-breaker), and check that `civ4ml.ini` does not have `enabled=false` under `[loader]`.

A log that mentions a rejected `civ4ml.ini` (the app says "The module settings file (civ4ml.ini) was rejected.") means one bad line turned the whole loader off. Open **Modules**, **Configuration file**, see the reason, and apply your profile again.

## A module did not run

A module that does not recognise your game or mod turns itself off and leaves the game as it was. The app shows **Did not run in the last launch** on Play, or a sentence starting "Fix not applied". The log has the reason:

| Reason in the log | Meaning |
|---|---|
| `no-pdb-map` | `c2c-latitude` has no symbol map for this build of the mod. Check that `CvGameCoreDLL.pdb` is next to the mod's DLL, then apply the profile again. |
| `symbol-not-found`, `offset-miss`, `type-mismatch`, `sig-not-found`, `sig-ambiguous` | The module does not recognise this build. Report it. |
| `mod-not-supported` | Another mod is running than the one the module is for. |
| `no-mod-dll` | The module needs a mod DLL and none was loaded. |
| `unknown-build` | The game version is not one the module knows. |
| any other reason | The module stood down. Report it with the log line. |

The memory fix also does nothing while `DisablePAKMemoryMapping` is `0` or missing. See [modules](./modules.md#the-memory-fix-pak-mapping). More on the latitude reasons: [adapter notes](https://github.com/mattmodene/civ4-engine-fixes/blob/v0.1.0/adapters/c2c/latitude/README.md#when-the-adapter-stands-down).

## The loader stopped loading (crash-loop breaker)

After three games in a row that did not exit cleanly, the loader starts **disabled**: the game runs as stock and the log says `crash-loop: start-disabled`. A killed game or a power cut counts too, so the cause may not be the loader.

Look at the log of a session that crashed first. Then reset the count:

- in the app: **Advanced**, **Status and logs**, **Reset crash record...**, and confirm the plan; or
- delete `crash-ledger.txt` in the folder the log line names (`where=civ4ml` is the `civ4ml` folder next to the game executable; `where=user` is the per-user one).

Details: [loader user notes](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/user-notes.md#the-crash-loop-breaker).

## The game crashes

To find out whether these projects are involved, remove the launch override and try again. The game then runs stock. If it still crashes, the cause is elsewhere. If it does not, report it with the log, and say which modules were in the profile.

**A known Caveman2Cosmos popup:** loading a game can show a "Python Exception" popup ending in `RuntimeError: unidentifiable C++ exception` that names `CvWBDesc`. It is not caused by the memory fix. The [engine fixes release notes](https://github.com/mattmodene/civ4-engine-fixes/releases/tag/v0.1.0) explain it.

## The manager refuses a change

A refusal writes nothing. The app shows the sentence, and the reason word under **Details**.

| Reason word | What to do |
|---|---|
| `game-running` | Close the game and wait until it has fully exited. |
| `plan-changed` | Files changed since you read the plan. Read the new plan. |
| `unledgered-file`, `unmanaged-module`, `shim-slot-taken` | A file the manager did not place is in the way. It never overwrites it. Remove it yourself. For loader files that came from elsewhere, see **Advanced**, **Mod loader**, **Take over...**. |
| `file-modified` | A file the manager placed was changed. Put your version aside, then apply again. |
| `recover-needed` | An earlier change was interrupted. Use **Recover...** on **Advanced**, **Mod loader**. |
| `stored-mod-argument` | Steam's Launch Options or Heroic's game arguments already name a mod. Remove that `mod=` part, keep the rest. |
| `launch-warnings` | A module does not suit the mod you are starting, for example `c2c-latitude` without Caveman2Cosmos. Fix the profile, or choose **Launch anyway**. |
| `module-not-in-stages` | No folder in the profile holds that module. Check the name and add the folder. |
| `module-abi` | A module needs a newer loader. Add a newer loader download, or remove the module. |
| `no-hard-links` | The game folder is on a file system without hard links (some FAT, exFAT, network or FUSE mounts). Use a Linux file system. |

All the words are explained in the [command-line guide](https://github.com/mattmodene/civ4ml-manager/blob/v0.1.0/docs/cli-user-guide.md#refusals-you-may-meet).

## Other things to check

- The loader has been run with GE-Proton11-11. Other Proton versions are not verified.
- The GOG copy works with `version.dll` only. Do not use the `d3d9` download there.
- If the AppImage will not start, see [the install guide](./install.md#5-start-the-manager) and the [system libraries it needs](https://github.com/mattmodene/civ4ml-manager/blob/v0.1.0/docs/platform-support.md#the-appimage).

## Reporting a problem

| What went wrong | Report it to |
|---|---|
| The loader does not load, the game crashes, the breaker trips | [civ4-mod-loader](https://github.com/mattmodene/civ4-mod-loader/issues) |
| The app or command-line tool | [civ4ml-manager](https://github.com/mattmodene/civ4ml-manager/issues) |
| A fix does nothing or behaves wrongly | [civ4-engine-fixes](https://github.com/mattmodene/civ4-engine-fixes/issues) |
| A guide or the example in this repository | This repository's issues |

If you are not sure, use the loader's tracker.

Include:

- Linux distribution, and Proton or Wine version
- Steam or GOG, and the mod and its version
- roughly how large the map is
- which modules your profile lists
- what you did, what you expected and what happened
- the lines from the `civ4ml` log, with any `WARN` and `ERROR` lines

Do not attach game or mod files, dumps or `.pdb` files; copy the text you need instead. Report security problems privately, as each project's `SECURITY.md` says.

Reports of things that **work** are useful too, especially long sessions with the memory fix on.
