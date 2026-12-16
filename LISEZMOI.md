# RefProtected 2 : compiler et tester

Ce prototype n'a pas encore été compilé pour Windows ni testé en jeu. Sauvegarde tes parties avant.

## Compiler
- **En ligne, sans rien installer :** mets ces fichiers dans un dépôt GitHub (dossier `.github` compris). L'onglet *Actions* compile et fournit un zip.
- **Sur ton PC :** installe Git, xmake 3 et Visual Studio (outils C++), puis lance `Build.bat`. Le résultat est dans `dist`.

## Avant de tester
1. Remets les fichiers OBSE64 d'origine à la place de ceux de RefProtected 1.x. Sinon la DLL refusera de s'activer.
2. Installe Address Library for OBSE Plugins (1.512.105).
3. Copie le contenu de `dist` dans le dossier du jeu.

## Tests en jeu
Utilise deux PNJ qui ont le même BaseID, et un objet marqueur.

| # | Action | Résultat attendu |
|---|---|---|
| 1 | Lancer le jeu et ouvrir `RefProtected.log` | `hooks installed`, puis `1 marker item(s) active` |
| 2 | Donner l'objet au PNJ A seulement | Couronne sur A, pas sur B |
| 3 | Tuer A puis B | A tombe et se relève, B meurt |
| 4 | Sauvegarder, quitter, relancer, charger | A est toujours protégé |
| 5 | Charger une sauvegarde plus ancienne sans quitter | A n'est plus protégé |
| 6 | Retirer l'objet à A, puis le tuer | Plus de couronne, A meurt |
| 7 | Tuer un PNJ essentiel du jeu | Comportement normal |
| 8 | Prendre l'objet sur le joueur | Le joueur n'est pas protégé |

Le log est dans `Documents\My Games\Oblivion Remastered\OBSE\Logs`.

Pour un premier test sans créer d'objet, prends un objet banal du jeu et mets son FormID dans un fichier
`.txt`, par exemple `Oblivion.esm|` suivi de son ID.

## Points à surveiller
- **Nouvel objet :** le Remaster associe les objets à une version Unreal. Vérifie que ton objet marqueur ne pose pas de souci.
- **Comptage :** `GetItemCountInContainer` vient de CommonLibOB64. Le test 2 confirme qu'il compte bien les objets ajoutés par script.
