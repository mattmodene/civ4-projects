# civ4-projects

**Purpose**: The starting page for my Civilization IV: Beyond the Sword projects, with guides for players and module developers.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

Civilization IV is one of my favorite games, and I'm working to overhaul it. This page is where you can find my projects for Beyond the Sword, and how to use them. I've got a lot planned so keep on checking back for updates.

**What is released today is alpha** (`v0.1.0`) and **Linux only**, with the game under Proton or Wine: the Steam version through Steam, or the GOG version through Heroic. In-game testing used GE-Proton11-11, mainly with Caveman2Cosmos; other Proton versions are not verified. Native Windows is untested. File layout, settings and the module interface can change in any 0.x release.

Not affiliated with Firaxis, 2K or any mod team. No game or mod files are shipped here.

## Start here

- **I want to play:** [Install guide](./docs/users/install.md), then [choosing modules](./docs/users/modules.md). Something wrong? [Troubleshooting](./docs/users/troubleshooting.md).
- **I want to make a module:** [Developer guides](./docs/developers/INDEX.md), starting with [your first module](./docs/developers/first-module.md).

## Available now

| Project | What it is | Latest release | Licence |
|---|---|---|---|
| [civ4-mod-loader](https://github.com/mattmodene/civ4-mod-loader) | Loads modules into the game without changing the game's executable file. It has no fixes of its own. If a module fails to start or does not recognise your game version, it is turned off and logged, and the game keeps running. | [![Latest civ4-mod-loader version](https://img.shields.io/github/v/release/mattmodene/civ4-mod-loader?include_prereleases&label=version)](https://github.com/mattmodene/civ4-mod-loader/releases) [![Latest civ4-mod-loader release date](https://img.shields.io/github/release-date-pre/mattmodene/civ4-mod-loader?label=released)](https://github.com/mattmodene/civ4-mod-loader/releases) | MIT |
| [civ4ml-manager](https://github.com/mattmodene/civ4ml-manager) | A desktop app and command-line tool. It finds your game, installs the loader and modules, shows you the plan before it installs or removes anything, and starts the game. | [![Latest civ4ml-manager version](https://img.shields.io/github/v/release/mattmodene/civ4ml-manager?include_prereleases&label=version)](https://github.com/mattmodene/civ4ml-manager/releases) [![Latest civ4ml-manager release date](https://img.shields.io/github/release-date-pre/mattmodene/civ4ml-manager?label=released)](https://github.com/mattmodene/civ4ml-manager/releases) | GPL-3.0-or-later |
| [civ4-engine-fixes](https://github.com/mattmodene/civ4-engine-fixes) | The fix modules: a working `DisablePAKMemoryMapping` setting, a minimap for large maps, and latitude support for map scripts. | [![Latest civ4-engine-fixes version](https://img.shields.io/github/v/release/mattmodene/civ4-engine-fixes?include_prereleases&label=version)](https://github.com/mattmodene/civ4-engine-fixes/releases) [![Latest civ4-engine-fixes release date](https://img.shields.io/github/release-date-pre/mattmodene/civ4-engine-fixes?label=released)](https://github.com/mattmodene/civ4-engine-fixes/releases) | MIT |
| [civ4-debug-tools](https://github.com/mattmodene/civ4-debug-tools) | **A tool for mod developers investigating crashes; not needed to play.** Turns a crash address in a mod's DLL into a function name, using the mod's debug file. | [![Latest civ4-debug-tools version](https://img.shields.io/github/v/release/mattmodene/civ4-debug-tools?include_prereleases&label=version)](https://github.com/mattmodene/civ4-debug-tools/releases) [![Latest civ4-debug-tools release date](https://img.shields.io/github/release-date-pre/mattmodene/civ4-debug-tools?label=released)](https://github.com/mattmodene/civ4-debug-tools/releases) | MIT |

To be told about new releases, open a project's repository and choose **Watch**, **Custom**, then **Releases**. What is coming next: [planned work](./PLANNED.md).

```mermaid
flowchart LR
    M["civ4ml-manager"] -->|installs| L["civ4-mod-loader"]
    M -->|installs| F["modules, such as civ4-engine-fixes"]
    M -->|starts| G["Civ IV: Beyond the Sword"]
    G -->|loads| L
    L -->|loads| F
```

What has been tested, and where help is needed: [loader platform support](https://github.com/mattmodene/civ4-mod-loader/blob/main/docs/platform-support.md), [manager platform support](https://github.com/mattmodene/civ4ml-manager/blob/main/docs/platform-support.md), and the "Tested" and "Open" notes for each fix in the [engine fixes README](https://github.com/mattmodene/civ4-engine-fixes/blob/v0.1.0/README.md#the-fixes).

## Where to report what

| Problem | Where |
|---|---|
| The game or loader misbehaves, or the crash-loop breaker trips | [civ4-mod-loader issues](https://github.com/mattmodene/civ4-mod-loader/issues) |
| The app or command-line tool misbehaves | [civ4ml-manager issues](https://github.com/mattmodene/civ4ml-manager/issues) |
| A fix does not work | [civ4-engine-fixes issues](https://github.com/mattmodene/civ4-engine-fixes/issues) |
| A guide or the example here is wrong or unclear | Issues in this repository (see [CONTRIBUTING.md](./CONTRIBUTING.md)) |

Issues, discussions and validation reports are welcome. Pull requests and third-party code are not accepted: see [CONTRIBUTING.md](./CONTRIBUTING.md). Coding agents: see [AGENTS.md](./AGENTS.md). Security reports: see [SECURITY.md](./SECURITY.md).

## Licence

This repository is [MIT](./LICENSE). Each project has its own licence, listed above.
