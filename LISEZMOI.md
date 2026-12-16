# RefProtected

Un plugin OBSE64 pour Oblivion Remastered qui permet à un mod de protéger **un PNJ précis**.

Un PNJ protégé se comporte comme les personnages essentiels du jeu : il tombe inconscient au lieu de mourir,
se relève, et porte la couronne. Les autres PNJ qui ont la même base ne sont pas touchés.

Les mods s'en servent avec un objet marqueur : tant que le PNJ le porte, il est protégé. Il n'y a ni nouvelle commande
de script, ni patch du Construction Set, et la protection est conservée dans les sauvegardes.

## Joueurs

Seul, ce plugin ne change rien au jeu. Installe-le si un de tes mods le prend en charge.

Prérequis :
- Oblivion Remastered **1.512.105** (Steam)
- [OBSE64](https://www.nexusmods.com/oblivionremastered/mods/282)
- Address Library for OBSE Plugins

Installation :
1. Copie le dossier `OblivionRemastered` de l'archive dans le dossier du jeu.
2. Lance le jeu avec `obse64_loader.exe`.

Si tu utilisais l'ancienne version, qui remplaçait des fichiers d'OBSE64, réinstalle d'abord les fichiers OBSE64 d'origine.

Pour désinstaller, supprime `RefProtected.dll` dans `OblivionRemastered\Binaries\Win64\OBSE\Plugins`.

## Moddeurs

1. **Crée un objet marqueur** dans ton mod : un vêtement avec *Playable* décoché, sans emplacement, poids 0 et valeur 0.
2. **Donne-le au PNJ** pour le protéger, et retire-le pour arrêter :

   ```
   MyFollowerRef.AddItem MyProtectMarker 1
   MyFollowerRef.RemoveItem MyProtectMarker 1
   ```

3. **Fournis un fichier texte** avec ton mod, dans `OblivionRemastered\Binaries\Win64\OBSE\Plugins\RefProtected\`.
   Donne-lui le nom de ton mod, par exemple `MyFollowerMod.txt`, avec une ligne par objet marqueur :

   ```
   MyFollowerMod.esp|000ABC
   ```

   C'est le nom du fichier du mod, puis le FormID de l'objet. Les deux premiers chiffres du FormID ne comptent pas.

Le dossier `example` contient un modèle de chaque.

À savoir :
- RefProtected n'a pas besoin d'être un prérequis obligatoire. Sans lui, l'objet ne fait rien.
- Vider l'inventaire du PNJ par script retire aussi l'objet, donc la protection.
- Le joueur n'est jamais protégé, même s'il porte un objet marqueur.

## En cas de problème

Ouvre `Documents\My Games\Oblivion Remastered\OBSE\Logs\RefProtected.log`.
Tu dois y voir `3 hooks installed` et la liste des objets marqueurs trouvés.

Si le code du jeu n'est pas celui attendu, le plugin ne modifie rien et l'indique dans le log.

## Compiler

Installe Git, xmake 3 et Visual Studio avec les outils C++, puis lance `Build.bat`. Le résultat est dans `dist`.
Le workflow GitHub compile les mêmes fichiers en ligne.

## Licence

[GPL-3.0](LICENSE), avec les [exceptions](EXCEPTIONS) pour le modding. Utilise [CommonLibOB64](https://github.com/libxse/commonlibob64).
