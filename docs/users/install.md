# Install guide

**Purpose**: A first-time walkthrough: download the loader, the manager and the engine fixes, install them with the manager, set the launch override and check that it worked.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

This guide is for release `v0.1.0` of all three projects (an alpha). The main path uses the graphical app. The [command-line route](#command-line-route) does the same things.

**How well tested is this?** The manager is alpha software, tested so far on one computer. Installing the loader and fixes from real downloads has been done from the command line. The same steps in the graphical app have not yet been recorded as checked on a real machine. If a screen does not match this guide, please [report it](./troubleshooting.md#reporting-a-problem).

## 1. What you need

- 64-bit (x86_64) Linux with a normal desktop: glibc 2.35 or newer (Ubuntu 22.04, Debian 12 or later). The graphical app has not been tried on Ubuntu 22.04 (only the command-line tool has). The app also needs some system libraries that a normal desktop already has; see the [manager's platform page](https://github.com/mattmodene/civ4ml-manager/blob/v0.1.0/docs/platform-support.md#the-appimage).
- Civilization IV: Beyond the Sword, either:
  - the **Steam** version, run through Proton, or
  - the **GOG** version, run through **Heroic** (2.17.0 or later to start it from the manager).
- The game installed and started at least once without any of this, so you know it works and its settings files exist.

In-game testing so far used one Proton build, **GE-Proton11-11**, and mainly the mod Caveman2Cosmos. Other Proton versions, including Valve's own, are not verified. Reports are welcome.

Flatpak versions of Steam and Heroic are not yet verified. Windows is not supported yet. The Steam Deck has not been tried.

## 2. Download

Make three folders, one per download. Two releases have a file called `SHA256SUMS`, so do not mix them in one folder.

| From | Download | Do not download |
|---|---|---|
| [Loader release](https://github.com/mattmodene/civ4-mod-loader/releases/tag/v0.1.0) | `civ4-mod-loader-0.1.0-version.zip` and `SHA256SUMS` | `...-d3d9.zip` (a Steam-only alternative; use one or the other, never both) |
| [Manager release](https://github.com/mattmodene/civ4ml-manager/releases/tag/v0.1.0) | `civ4ml-manager_0.1.0_amd64.AppImage` and `SHA256SUMS` | `...-sources.tar` (about 610 MB of source code, not needed) |
| [Engine fixes release](https://github.com/mattmodene/civ4-engine-fixes/releases/tag/v0.1.0) | `civ4-engine-fixes-0.1.0.zip` and `civ4-engine-fixes-0.1.0.zip.sha256` | `...-dev-automation.zip` (for developers only) |

You also do not need the "Source code" archives that GitHub adds to every release page.

## 3. Check the downloads

In each folder, run the matching command. Each must say `OK`.

```bash
# loader folder, and manager folder
sha256sum --check --ignore-missing SHA256SUMS

# engine fixes folder
sha256sum --check civ4-engine-fixes-0.1.0.zip.sha256
```

If a file does not say `OK`, delete it and download it again.

## 4. Unpack, and keep the folders

The manager installs **from** these unpacked folders, now and at every update. Put them somewhere permanent (not your Downloads folder if you empty it), and do not move or rename them.

```bash
# in the loader folder: creates civ4-mod-loader-0.1.0-version/
unzip civ4-mod-loader-0.1.0-version.zip

# in the engine fixes folder: this zip has no top folder, so give it one
unzip civ4-engine-fixes-0.1.0.zip -d civ4-engine-fixes-0.1.0
```

You will point the manager at these two folders:

- the loader: `civ4-mod-loader-0.1.0-version`
- the fixes: the **`stage`** folder inside `civ4-engine-fixes-0.1.0`

## 5. Start the manager

```bash
chmod +x civ4ml-manager_0.1.0_amd64.AppImage
./civ4ml-manager_0.1.0_amd64.AppImage
```

If it says FUSE is missing, run it this way instead:

```bash
./civ4ml-manager_0.1.0_amd64.AppImage --appimage-extract-and-run
```

The window opens on **Play**. The sidebar has **Play**, **Modules** and **Advanced**.

## 6. Check that it found your game

The manager looks for Steam and Heroic installs by itself. If Play shows your game, continue. Otherwise open **Advanced**, **Game folders**. **Add game folder...** takes the folder that holds `Civ4BeyondSword.exe`, but only for a copy that Steam or Heroic knows about. Any other copy is added on the command line (get the tool as in [Command-line route](#command-line-route)): `civ4ml-manager installs add --store steam "/path/to/Beyond the Sword"` (or `--store heroic`). See [the command-line guide](https://github.com/mattmodene/civ4ml-manager/blob/v0.1.0/docs/cli-user-guide.md#remembered-installs-and-stages-installs)).

## 7. Add the two folders

Still under **Advanced**, **Game folders**, find **Folders of downloaded files** and use **Add a folder of downloaded files...** twice:

1. the loader folder, `civ4-mod-loader-0.1.0-version`
2. the fixes folder, `civ4-engine-fixes-0.1.0/stage`

Both are listed as `loader files`. That is expected.

## 8. Make a profile

A **profile** is the list of what you want in the game. Anything not listed is not installed.

With both a Steam and a GOG copy, choose the **Game** on **Play** first: **Modules** and **Apply now** act on that one.

1. Open **Modules** and click **New profile...**.
2. Type a name, for example `play`.
3. Leave **Install the mod loader** ticked.
4. Under **Take files from these folders of downloaded files**, leave both folders ticked.
5. Click **Create profile**.
6. Under **Edit profile play**, type a module name in **Add a module** and click **Add module**. Repeat for each one you want:

| Type this | Add it when |
|---|---|
| `pak-mapping` | You want the memory fix (also do [step 10](#10-turn-on-the-memory-setting-only-with-pak-mapping)) |
| `minimap` | You want the whole-map minimap |
| `c2c-latitude` | You play Caveman2Cosmos with a map script that declares latitude rows |
| `bts-latitude` | You play the game without a mod with such a map script |

Add only the latitude module that matches what you play. A profile with the wrong one raises a warning before the game starts. See [Choosing modules](./modules.md).

## 9. Apply the profile, and read the plan

Click **Apply now**. Nothing changes yet: a dialog shows the **plan**.

- The dialog lists what will change, why and how to undo it.
- **Show exactly what changes** lists every file.
- The confirm button names the work, for example **Apply 8 changes**. **Cancel** writes nothing.

Read it, then confirm. The game must be closed: the manager refuses to change the game folder while it runs.

With `c2c-latitude` listed, the plan also generates a symbol map from your own copy of the mod. See [latitude](./modules.md#latitude-c2c-latitude-and-bts-latitude).

## 10. Turn on the memory setting (only with `pak-mapping`)

The module does nothing until the game's own setting is on.

1. Close the game.
2. Find `CivilizationIV.ini` in the game's documents folder. The manager shows it on your game's card under **Advanced**, **Game folders**, as **Documents folder**. Under Proton for the Steam copy it is normally `steamapps/compatdata/8800/pfx/drive_c/users/steamuser/Documents/My Games/Beyond the Sword/` in your Steam library. For the GOG copy it is inside the Wine prefix Heroic uses for the game, in `Documents/My Games/Beyond The Sword` (note the capital T).
3. Make a copy of the file.
4. Under `[CONFIG]`, set the line below (change it if it is there, otherwise add it):

```ini
DisablePAKMemoryMapping = 1
```

## 11. Set the launch override

Without this the game starts as normal and nothing loads. The manager never edits your launcher; you do this once, by hand.

**Steam.** Open the game's **Properties**, **General**, **Launch Options** and enter:

```text
WINEDLLOVERRIDES="version=n,b" %command%
```

**Heroic.** In the game's settings, add an environment variable:

- name: `WINEDLLOVERRIDES`
- value: `version=n,b`

If you already have launch options or an override, keep them. The manager can give you the exact text for your case: **Advanced**, **Game folders**, on your game's card under **Launcher check**, see **Manual step** and **Exact text to enter**.

Then press **Refresh** on **Game folders** and check that **Launcher check** reports the override as present. If it does not, restart Steam or Heroic and check again.

## 12. Play

Go to **Play**. Choose the **Game**, the **Mod** (`No mod (the game as it is)`, or a mod's folder name such as `Caveman2Cosmos`) and your **Profile**, then click **Play**. The manager starts the game through Steam or Heroic. If the profile needs applying, it shows you the plan first.

You can also start the game from Steam or Heroic as usual. The installed modules still load.

## 13. Check that it worked

After the game has reached its main menu, quit it. In the manager open **Advanced**, **Status and logs**. Under **Loader logs**, click **Show** on the log marked `newest`. The same file is in the `civ4ml` folder next to the game executable, named `civ4ml-version-<time>-<number>.log`.

Look for:

- a line containing `modules initialised`, with `modules=` equal to the number of modules in your profile, `disabled=0` and `skipped=0` (some may be counted as `held`: those start a little later)
- no `WARN` or `ERROR` lines
- with the memory fix turned on in `CivilizationIV.ini`, a `catalog-call:` line containing `value=1 wrote=0`

No log at all means the loader did not load: see [the game runs as stock](./troubleshooting.md#the-game-runs-as-if-nothing-is-installed).

## Removing it

See [removing everything](./modules.md#remove-everything).

## Command-line route

The command-line tool is inside the AppImage. Copy it out once (run this in the folder with the AppImage):

```bash
./civ4ml-manager_0.1.0_amd64.AppImage --appimage-extract usr/bin/civ4ml-manager
./squashfs-root/usr/bin/civ4ml-manager --help
```

Below, `civ4ml-manager` means that program. Replace the paths with yours, and use `--store heroic` for the GOG copy.

```bash
# 1. find the game; note the game folder it prints
civ4ml-manager detect

# 2. make a profile (add --module c2c-latitude or bts-latitude if you want it)
civ4ml-manager profile new play --purpose play --loader \
  --stage /path/to/civ4-mod-loader-0.1.0-version \
  --stage /path/to/civ4-engine-fixes-0.1.0/stage \
  --module pak-mapping --module minimap

# 3. dry run: prints the plan and a code, writes nothing to the game
civ4ml-manager profile apply play --store steam --game-dir "/path/to/Beyond the Sword"

# 4. read the plan, then perform it with the code it printed
civ4ml-manager profile apply play --store steam --game-dir "/path/to/Beyond the Sword" --yes plan:XXXXXXXXXXXXXXXX

# With pak-mapping, do step 10 now: set DisablePAKMemoryMapping = 1 under [CONFIG] in
# CivilizationIV.ini (game closed, copy the file first). `detect` prints the documents folder.

# 5. show the launch override to set, if it is not set yet
civ4ml-manager preflight

# 6. start the game (add --mod Caveman2Cosmos for the mod)
civ4ml-manager launch --profile play --store steam --game-dir "/path/to/Beyond the Sword"

# 7. read the log
civ4ml-manager logs list --store steam --game-dir "/path/to/Beyond the Sword"
civ4ml-manager logs show NAME --store steam --game-dir "/path/to/Beyond the Sword"
```

The full reference is the [command-line user guide](https://github.com/mattmodene/civ4ml-manager/blob/v0.1.0/docs/cli-user-guide.md).

## Next

- [Choosing modules, options and updates](./modules.md)
- [Troubleshooting](./troubleshooting.md)
