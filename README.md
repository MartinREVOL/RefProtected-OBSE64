# RefProtected

An OBSE64 plugin for Oblivion Remastered that lets a mod protect **one specific NPC**.

A protected NPC behaves like the game's own essential characters: they fall unconscious instead of dying,
get back up, and show the essential crown. Other NPCs sharing the same base are not affected.

Mods control it with a marker item. While the NPC carries it, they are protected. There are no new script commands
and no Construction Set patch, and the protection is kept in saved games.

## Players

On its own, this plugin changes nothing in your game. Install it if a mod you use supports it.

Requirements:
- Oblivion Remastered **1.512.105** (Steam)
- [OBSE64](https://www.nexusmods.com/oblivionremastered/mods/282)
- Address Library for OBSE Plugins

Installation:
1. Copy the `OblivionRemastered` folder from the archive into the game folder.
2. Start the game with `obse64_loader.exe`.

If you used the old RefProtected build that replaced OBSE64 files, reinstall the original OBSE64 files first.

To uninstall, delete `RefProtected.dll` from `OblivionRemastered\Binaries\Win64\OBSE\Plugins`.

## Mod authors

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
- RefProtected does not have to be a hard requirement. Without it, the marker item does nothing.
- Emptying the NPC's inventory by script also removes the marker, and the protection with it.
- The player is never protected, even when carrying a marker item.

## Troubleshooting

Open `Documents\My Games\Oblivion Remastered\OBSE\Logs\RefProtected.log`.
It should say `3 hooks installed` and list each marker item it found.

If the game code is not what the plugin expects, it changes nothing and says so in the log.

## Build

Install Git, xmake 3 and Visual Studio with the C++ tools, then run `Build.bat`. The result is in the `dist` folder.
The GitHub workflow builds the same files online.

## License

[GPL-3.0](LICENSE), with the modding [exceptions](EXCEPTIONS). Built with [CommonLibOB64](https://github.com/libxse/commonlibob64).
