# Pong

Un Pong en C++23 avec SDL3 : un joueur contre un bot, premier à 10 points.

## Commandes

| Touche | Action |
|---|---|
| Flèche haut / bas | Déplacer la raquette |
| Entrée | Rejouer après la fin de la partie |

L'angle du rebond dépend de l'endroit où la balle touche la raquette.

## Compiler (Windows)

1. Installer Visual Studio avec le développement Desktop en C++.
2. Télécharger SDL3 pour Visual C++ (`SDL3-devel-...-VC.zip`) depuis les [versions de SDL](https://github.com/libsdl-org/SDL/releases). Le projet utilise la version 3.4.22.
3. Ouvrir `Pong.vcxproj`. Le projet cherche SDL3 dans `C:\var\lib\SDL3-3.4.22` : adapter ce chemin si besoin dans les propriétés du projet (C/C++ > Général et Éditeur de liens > Général).
4. Copier `SDL3.dll` (dossier `lib\x64`) à côté de `Pong.vcxproj`.
5. Compiler et lancer en `x64`.
