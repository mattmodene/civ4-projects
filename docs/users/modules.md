# Choosing and managing modules

**Purpose**: What each engine fix module does and who wants it, and how to add, configure, turn off, update and remove modules.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

Read the [install guide](./install.md) first. This page is for release `v0.1.0`.

## How it works

- A **module** is one `.dll` file that the loader loads into the game.
- A **profile** lists the modules you want. **Listed means installed and on.** Not listed means not installed.
- Editing a profile changes nothing in the game. **Applying** it does, after you read the plan. Applying happens with **Apply now** on the Modules page, or when you press **Play**. One exception: for a profile you have confirmed, newer versions of files it already installed are applied at launch without asking.
- The manager writes `civ4ml.ini` in the game's `civ4ml` folder from your profile. Edit the profile, not that file: an apply replaces your hand edits.
- The game must be closed for any change.

## The fix modules

The full descriptions, with what was tested and what is still open, are in the [engine fixes README](https://github.com/mattmodene/civ4-engine-fixes/blob/v0.1.0/README.md#the-fixes). The fixes have run in the game on the Steam and GOG builds, under Linux only.

### The memory fix (`pak-mapping`)

The game maps its art archives (`.FPK` files) into its limited memory address space, which very large late-game maps can use up. The game has a setting to stop this, but reads it too late. This module makes the setting work.

**Who wants it:** players of large or long games, especially with big mods such as Caveman2Cosmos.

**You must also turn the setting on.** With the game closed, open `CivilizationIV.ini`, make a copy of it first, and set this under `[CONFIG]` (change the line if it is there, otherwise add it):

```ini
DisablePAKMemoryMapping = 1
```

The file is in the game's documents folder. The manager shows that folder on your game's card under **Advanced**, **Game folders**, as **Documents folder**. With the value `0` or no line, the module changes nothing.

**Limits:** long sessions with it on have not been tested. Whether crashes become rarer, or turn speed changes, has not been measured.

### The minimap (`minimap`)

The original minimap crashes on maps taller than 204 rows and is broken on very wide ones. This one draws the whole map, up to 510 plots a side. On a larger map the minimap stays blank. On a game version it does not recognise, it turns itself off and the original minimap runs.

**Who wants it:** anyone who plays large maps.

The module reads an option called `divider`, but it has no effect in `v0.1.0`.

### Latitude (`c2c-latitude` and `bts-latitude`)

A map script can declare which rows of the map its latitudes cover. These modules make the game follow that. A map script that declares nothing keeps the game's normal latitudes, so install one only if your map script asks for it. The engine fixes release contains no map scripts.

Pick the one that matches what you play:

| Module | For |
|---|---|
| `c2c-latitude` | Caveman2Cosmos (the mod folder must be named `Caveman2Cosmos`) |
| `bts-latitude` | Beyond the Sword without a mod |

**Caveman2Cosmos needs a symbol map.** The module finds its place in the mod through the mod's `CvGameCoreDLL.pdb` file, next to the mod's DLL. The manager builds a small map from it, on your computer, when you apply the profile (the plan shows the step). The map is never downloaded or shared. Without the PDB, or with a map for another build of the mod, the module turns itself off and latitudes stay as the mod has them. After a mod update, apply the profile again.

**Multiplayer:**

- Single player and hotseat: the module runs by default.
- Network and play-by-email games: it keeps the game's normal latitudes unless you set **In a multiplayer game** to **Run** for it (`multiplayer=on`). Then **every player needs the same module, the same settings and the same map script**, or the games diverge.

**Other limits:** World Builder files lose the declared rows. A save loaded without the module uses normal latitudes. Some cases are untested, including a network client joining a game, and World Builder and scenario starts.

## Add a module

On **Modules**, choose your profile. Under **Edit profile**, type the module name in **Add a module**, click **Add module**, then **Apply now** (or press **Play**).

A module must be in one of the profile's folders of downloaded files.

## Add a module from another author

A module is native code. It runs inside the game with your user's rights. The manager may also run a program from a loader download while it works out a plan. **Add only folders from people you trust.**

The author gives you a folder that holds `stage.ini`, `MANIFEST.sha256` and the module under `civ4ml/modules/`. (If they give you a zip, unpack it and keep the folder.)

1. **Advanced**, **Game folders**, **Add a folder of downloaded files...**, and choose it.
2. **Modules**, your profile, under **Folders of downloaded files**: choose it in **Add a folder** and click **Add folder**.
3. Under **Add a module**, type the module's name (the `.dll` file name without `.dll`) and click **Add module**.
4. **Apply now** and read the plan.

If two folders in one profile hold a module with the same name, the apply is refused. Remove one. Do not copy `.dll` files into the game folder by hand: the manager refuses to work over files it did not place.

Writing your own module? See the [developer guides](../developers/INDEX.md).

## Options

In the profile's module table, type options in **Options (key=value, one per line)**, click **Save options**, then apply. None of the `v0.1.0` fix modules has an option you need to set.

The table also has **Order** (load order; you can leave it empty) and **In a multiplayer game** (**As the module's own policy says**, **Run**, **Do not run**). For the other keys a module understands, read that module's own documentation. How the loader reads `civ4ml.ini` is in the [loader user notes](https://github.com/mattmodene/civ4-mod-loader/blob/v0.1.0/docs/user-notes.md#configuration).

## Turn a module off

In the profile, click the module's remove button (for example **Remove minimap**), then apply. Its files are removed. Add it again to turn it back on.

To switch everything off without removing it, you can take the launch override out of Steam or Heroic: the game then runs as if nothing were installed.

## Update to a new release

The interface between loader and modules can change in any 0.x release, so read each release's notes. Updating has not been exercised yet, as `v0.1.0` is the first release.

1. Quit the game.
2. Download and check the new files, and unpack them into **new** folders.
3. **Advanced**, **Game folders**: add the new folders.
4. **Modules**, your profile: **Remove from the profile** the old folders and add the new ones.
5. **Apply now**, read the plan and confirm.
6. Once the game works, delete the old folders, and under **Advanced**, **Game folders** use **Forget this folder of downloaded files** for each of them.

A new manager is a new AppImage. Your profiles are kept. After a mod update, just apply your profile again.

## Remove everything

With the game closed:

**In the app:** make a profile that installs nothing and apply it. (This route follows how profiles work, but has not been checked on a real machine.)

1. **Modules**, **New profile...**, name it `empty`, **untick** **Install the mod loader**, click **Create profile**.
2. Click **Apply now**. The plan shows the removal of everything the manager placed. Confirm it.

**On the command line:** apply the built-in profile `none`, first as a dry run, then with the code.

```bash
civ4ml-manager profile apply none --store steam --game-dir "/path/to/Beyond the Sword"
civ4ml-manager profile apply none --store steam --game-dir "/path/to/Beyond the Sword" --yes plan:XXXXXXXXXXXXXXXX
```

Then:

- Remove the `WINEDLLOVERRIDES` setting from Steam's launch options or Heroic's environment variables.
- If you turned on the memory setting, set `DisablePAKMemoryMapping = 0` in `CivilizationIV.ini` again.
- Log files in the `civ4ml` folder are yours to delete.
- To remove the manager too, delete the AppImage and its `civ4ml-manager` folders (under `~/.config` and `~/.local/state` unless you have set the XDG variables). Do this only after removing everything above: they hold the record of what it installed.

If two game copies share one mod folder, see the manager's [notes on shared mod folders](https://github.com/mattmodene/civ4ml-manager/blob/v0.1.0/docs/cli-user-guide.md#mod-folders-two-installs-use) first.
