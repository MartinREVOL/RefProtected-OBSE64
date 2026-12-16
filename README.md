# RefProtected

**RefProtected is a tool for mod authors.** It lets your mod protect one specific NPC in Oblivion Remastered,
for example a recruited follower, without making every copy of that NPC essential.

**Players:** installed alone, it changes nothing in your game. You only need it if a mod you use asks for it.

- [How to install it as a player?](#how-to-install-it-as-a-player)
- [How to add it to my mod?](#how-to-add-it-to-my-mod)

**[Download the latest version](https://github.com/MartinREVOL/RefProtected-OBSE64/releases/latest)**

## What does it do?

A protected NPC behaves like the game's own essential characters: they fall unconscious instead of dying,
get back up, and show the essential crown. Other NPCs sharing the same base still die normally.

Your mod gives the NPC an invisible item, called a *marker item*. While the NPC carries it, they are protected.
There are no new script commands and no Construction Set patch, and the protection is kept in saved games.

## How to install it as a player?

Install these files and the mod that asks for them. There is nothing to configure.

Requirements:
- Oblivion Remastered **1.512.105** (Steam)
- [OBSE64](https://www.nexusmods.com/oblivionremastered/mods/282)
- Address Library for OBSE Plugins

Installation:
1. Install OBSE64 and Address Library first, by following their own pages.
2. Download `RefProtected-x.x.x.zip` from the [latest release](https://github.com/MartinREVOL/RefProtected-OBSE64/releases/latest). Do not use the green **Code** button: it only gives the source code.
3. Extract the zip. It contains a folder named `OblivionRemastered`.
4. In Steam, right-click the game, then *Manage* > *Browse local files*. Copy that folder there and accept the merge.
5. Check that `OblivionRemastered\Binaries\Win64` now looks like this:

   ```
   Win64\
   ├─ obse64_loader.exe
   ├─ obse64_1_512_105.dll
   └─ OBSE\Plugins\
      ├─ versionlib-1-512-105-0.bin   (Address Library)
      └─ RefProtected.dll
   ```

6. Start the game with `obse64_loader.exe`, not with the Steam *Play* button.

If you used the old RefProtected build that replaced OBSE64 files, reinstall the original OBSE64 files first.

To uninstall, delete `RefProtected.dll` from `OblivionRemastered\Binaries\Win64\OBSE\Plugins`.

## How to add it to my mod?

Install RefProtected as a player first, so you can test your mod. Then:

1. **Create a marker item** in your plugin: clothing with *Playable* unchecked, no body slot, weight 0 and value 0.
2. **Give it to the NPC** to protect them, and remove it to stop:

   ```
   MyFollowerRef.AddItem MyProtectMarker 1
   MyFollowerRef.RemoveItem MyProtectMarker 1
   ```

3. **Ship a text file** with your mod, in `OblivionRemastered\Binaries\Win64\OBSE\Plugins\RefProtected\`.
   Name it after your mod, for example `MyFollowerMod.txt`, and write one line per marker item:

   ```
   MyFollowerMod.esp|000ABC
   ```

   This is the plugin file name, then the form ID of the item. The first two digits of the form ID do not matter.

See the `example` folder for both files.

Good to know:
- Your players need to install RefProtected too, so link to it on your mod page.
- RefProtected does not have to be a hard requirement. Without it, the marker item does nothing.
- Emptying the NPC's inventory by script also removes the marker, and the protection with it.
- The player is never protected, even when carrying a marker item.
- Do not stack marker items: check `GetItemCount` before using `AddItem`, or one `RemoveItem` will not be enough.
- Several mods can protect the same NPC. They stay protected while they carry at least one marker item.
- Avoid removing the marker while the NPC is unconscious. This case has not been tested.

## Troubleshooting

Open `Documents\My Games\Oblivion Remastered\OBSE\Logs\RefProtected.log`.
It should say `3 hooks installed` and list each marker item it found.

If the game code is not what the plugin expects, it changes nothing and says so in the log.

## Build

Only needed if you want to change the code.

Install Git, xmake 3 and Visual Studio with the C++ tools, then run `Build.bat`. The result is in the `dist` folder.
The GitHub workflow builds the same files online.

## License

[GPL-3.0](LICENSE), with the modding [exceptions](EXCEPTIONS). Built with [CommonLibOB64](https://github.com/libxse/commonlibob64).
