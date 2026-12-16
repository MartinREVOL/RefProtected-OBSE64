# RefProtected

**RefProtected est un outil pour les moddeurs.** Il permet à ton mod de protéger un PNJ précis dans Oblivion Remastered,
par exemple un follower recruté, sans rendre essentielles toutes les copies de ce PNJ.

**Joueurs :** installé seul, il ne change rien au jeu. Tu n'en as besoin que si un de tes mods le demande.

- [Comment l'installer en tant que joueur ?](#comment-linstaller-en-tant-que-joueur-)
- [Comment l'ajouter à mon mod ?](#comment-lajouter-à-mon-mod-)

**[Télécharger la dernière version](https://github.com/MartinREVOL/RefProtected-OBSE64/releases/latest)**

## À quoi ça sert ?

Un PNJ protégé se comporte comme les personnages essentiels du jeu : il tombe inconscient au lieu de mourir,
se relève, et porte la couronne. Les autres PNJ qui ont la même base meurent normalement.

Ton mod donne au PNJ un objet invisible, appelé *objet marqueur*. Tant que le PNJ le porte, il est protégé.
Il n'y a ni nouvelle commande de script, ni patch du Construction Set, et la protection est conservée dans les sauvegardes.

## Comment l'installer en tant que joueur ?

Installe ces fichiers et le mod qui les demande. Il n'y a rien à configurer.

Prérequis :
- Oblivion Remastered **1.512.105** (Steam)
- [OBSE64](https://www.nexusmods.com/oblivionremastered/mods/282)
- Address Library for OBSE Plugins

Installation :
1. Installe d'abord OBSE64 et Address Library, en suivant leurs pages.
2. Télécharge `RefProtected-x.x.x.zip` dans la [dernière version publiée](https://github.com/MartinREVOL/RefProtected-OBSE64/releases/latest). N'utilise pas le bouton vert **Code** : il ne donne que le code source.
3. Extrais le zip. Il contient un dossier `OblivionRemastered`.
4. Dans Steam, clic droit sur le jeu, puis *Gérer* > *Parcourir les fichiers locaux*. Copie ce dossier à cet endroit et accepte la fusion.
5. Vérifie que `OblivionRemastered\Binaries\Win64` ressemble à ceci :

   ```
   Win64\
   ├─ obse64_loader.exe
   ├─ obse64_1_512_105.dll
   └─ OBSE\Plugins\
      ├─ versionlib-1-512-105-0.bin   (Address Library)
      └─ RefProtected.dll
   ```

6. Lance le jeu avec `obse64_loader.exe`, pas avec le bouton *Jouer* de Steam.

Si tu utilisais l'ancienne version, qui remplaçait des fichiers d'OBSE64, réinstalle d'abord les fichiers OBSE64 d'origine.

Pour désinstaller, supprime `RefProtected.dll` dans `OblivionRemastered\Binaries\Win64\OBSE\Plugins`.

## Comment l'ajouter à mon mod ?

Installe d'abord RefProtected comme un joueur, pour pouvoir tester ton mod. Ensuite :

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
- Tes joueurs doivent aussi installer RefProtected : mets un lien vers lui sur la page de ton mod.
- RefProtected n'a pas besoin d'être un prérequis obligatoire. Sans lui, l'objet ne fait rien.
- Vider l'inventaire du PNJ par script retire aussi l'objet, donc la protection.
- Le joueur n'est jamais protégé, même s'il porte un objet marqueur.
- N'empile pas les objets marqueurs : vérifie `GetItemCount` avant `AddItem`, sinon un seul `RemoveItem` ne suffira pas.
- Plusieurs mods peuvent protéger le même PNJ. Il reste protégé tant qu'il porte au moins un objet marqueur.
- Évite de retirer l'objet pendant que le PNJ est inconscient. Ce cas n'a pas été testé.

## En cas de problème

Ouvre `Documents\My Games\Oblivion Remastered\OBSE\Logs\RefProtected.log`.
Tu dois y voir `3 hooks installed` et la liste des objets marqueurs trouvés.

Si le code du jeu n'est pas celui attendu, le plugin ne modifie rien et l'indique dans le log.

## Compiler

Utile seulement si tu veux modifier le code.

Installe Git, xmake 3 et Visual Studio avec les outils C++, puis lance `Build.bat`. Le résultat est dans `dist`.
Le workflow GitHub compile les mêmes fichiers en ligne.

## Licence

[GPL-3.0](LICENSE), avec les [exceptions](EXCEPTIONS) pour le modding. Utilise [CommonLibOB64](https://github.com/libxse/commonlibob64).
