<div align="center">

# 🏓 Pong

**Le grand classique, recodé en C++23 avec SDL3.**

![C++23](https://img.shields.io/badge/C%2B%2B-23-00599C?logo=cplusplus&logoColor=white)
![SDL3](https://img.shields.io/badge/SDL-3.4.22-1D4E89)
![Windows](https://img.shields.io/badge/Windows-x64-0078D4)

### [⬇️ Télécharger pour Windows](https://github.com/ZeroMemory42/pong-sdl3/releases/latest)

<img src="docs/pong.gif" alt="Un échange entre le joueur et le bot" width="640">

</div>

## Le jeu

Affrontez le bot : le premier à **10 points** gagne la partie.

- **Visez** : l'angle du rebond dépend de l'endroit où la balle touche la raquette.
- **Débordez le bot** : sa vitesse est limitée, les tirs inclinés sont votre meilleure arme.
- **Rejouez** aussitôt la partie terminée.

## Commandes

| Touche | Action |
|:---:|---|
| <kbd>↑</kbd> / <kbd>↓</kbd> | Déplacer la raquette |
| <kbd>Entrée</kbd> | Rejouer après la fin de la partie |

## Côté technique

- **Mouvement indépendant des FPS**, grâce au delta time.
- **Ressources SDL libérées automatiquement**, avec `std::unique_ptr` et une garde RAII pour `SDL_Quit`.
- **Bot** avec vitesse limitée et zone morte, pour un mouvement sans tremblement.
- **États de jeu** séparés : partie en cours et fin de partie.

Tout le code est dans [`main.cpp`](main.cpp).

## Compiler sous Windows

1. Installer **Visual Studio** avec le développement Desktop en C++.
2. Télécharger **SDL3** pour Visual C++ (`SDL3-devel-...-VC.zip`) depuis les [versions de SDL](https://github.com/libsdl-org/SDL/releases).
3. Ouvrir `Pong.vcxproj`. Le projet cherche SDL3 dans `C:\var\lib\SDL3-3.4.22` : adapter ce chemin si besoin dans les propriétés du projet (*C/C++ > Général* et *Éditeur de liens > Général*).
4. Copier `SDL3.dll` (dossier `lib\x64`) à côté de `Pong.vcxproj`.
5. Compiler et lancer en **x64**.
