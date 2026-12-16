# RefProtected 2 (prototype)

An OBSE64 plugin that lets a mod protect one specific NPC. A protected NPC uses the game's own essential
behaviour: they go down instead of dying, and show the essential crown. Other NPCs sharing the same base are not affected.

**Status: not yet compiled or tested in game. Back up your saves.**

## Players

Requirements: Oblivion Remastered 1.512.105 (Steam), [OBSE64](https://www.nexusmods.com/oblivionremastered/mods/282)
and Address Library for OBSE Plugins.

1. If you installed RefProtected 1.x, restore the original OBSE64 files first.
2. Copy the `OblivionRemastered` folder from the archive into the game folder.
3. Start the game with `obse64_loader.exe`.

## Mod authors

No new script command and no Construction Set patch are needed.

1. Choose an item that is only used as a marker. For a new one, use clothing with **Playable unchecked**,
   no body slot, and weight and value 0.
2. Give it to the NPC to protect them, and remove it to stop. See `example/FollowerScript.txt`.
3. Ship a text file in `OblivionRemastered\Binaries\Win64\OBSE\Plugins\RefProtected\`
   naming the item. See `example/MyFollowerMod.txt`.

Without this plugin the item does nothing, so it does not have to be a hard requirement.
A script that empties the NPC's inventory also removes the protection.

## Build

Needs Git, xmake 3 and Visual Studio with the C++ tools. Run `Build.bat`.
The GitHub workflow builds the same files online.

## License

GPL-3.0, because it uses [CommonLibOB64](https://github.com/libxse/commonlibob64).
Publish the source code along with the DLL.
