# Super Mano Bros

A 2D platformer written in **C** with the **[raylib](https://www.raylib.com/)** library.
You run, double-jump, shoot fireballs, collect coins, stomp enemies, travel through
tubes and reach the flag at the end of each level. The six levels are plain `.txt`
files, so you can edit them or add new ones in any text editor.

It is inspired by classic platform games.

> **About the graphics and sounds:** the course version used sprites and music
> taken from commercial games. Those files are **not** in this repository because
> they are copyrighted. The art and sounds here are simple original placeholders
> made by [`tools/generate_placeholder_assets.py`](tools/generate_placeholder_assets.py).
> See [ASSETS.md](ASSETS.md).

## Features

- Running, gravity and double jump
- Tile-based collision (ground, bricks, bonus boxes, stone, ice, tubes)
- Five enemy types, defeated by stomping on them or with fireballs
- Coins, score, floating "+score" effect, lives shown as hearts
- Entry and exit tubes that teleport the player inside a level
- Level selection screen with 6 levels
- Player name prompt and a high-score table saved to `scores.txt` (top 5 shown)
- Sound effects and looping background music, mute and fullscreen toggles
- Camera that follows the player

## Controls

| Key | Action |
| --- | --- |
| `←` / `→` | Move |
| `↑` | Jump (press again in the air for a double jump) |
| `Left Shift` | Shoot a fireball |
| `↓` | Enter a tube while standing on it |
| `Enter` | Confirm name / open level select |
| Arrow keys + `Space` | Choose a level and start it |
| `R` | Return to level select after game over or a finished level |
| `M` | Mute / unmute |
| `F` | Toggle fullscreen |

## Project structure

```
SUPERMANOBROS.sln            Visual Studio solution
CMakeLists.txt               Alternative cross-platform build (CMake)
SUPERMANOBROS/
├── main.c                   Game loop and state machine
├── player.c/.h              Movement, gravity, jumping, lives
├── anim.c/.h                Player sprite animation
├── level.c/.h               Map loading, drawing, collision, tubes, finish
├── enemy.c/.h               Enemies: loading, movement, drawing
├── coin.c/.h                Coins
├── fireball.c/.h            Fireballs
├── score.c/.h               Score and high-score table
├── save.c/.h                Player name prompt and saving scores
├── ui.c/.h                  Menus, level select, HUD, end screens
├── camera.c/.h              2D camera
├── audio.c/.h               Sound effects and music
├── maps/level1..6.txt       Level files (level0.txt is an unused test map)
├── assets/                  Placeholder sprites, screens and sounds
└── scores.txt               High scores (starts empty)
tools/
└── generate_placeholder_assets.py   Recreates everything in assets/
```

The game loads `assets/`, `maps/` and `scores.txt` relative to the **working
directory**, so run it from the `SUPERMANOBROS/` folder (both build options below
set this up for you).

## Building

The only dependency is **raylib** (version 5.x; it pulls in GLFW itself). raylib
is not included in this repository. Pick one of the two options below to get it.

### Option A: Visual Studio 2022 + vcpkg (the original setup, Windows)

The `.vcxproj` has no include or library paths of its own. It gets raylib through
vcpkg's Visual Studio integration.

1. Install [vcpkg](https://github.com/microsoft/vcpkg) once and enable the integration:
   ```powershell
   git clone https://github.com/microsoft/vcpkg C:\vcpkg
   C:\vcpkg\bootstrap-vcpkg.bat
   C:\vcpkg\vcpkg integrate install
   ```
2. Install raylib for 64-bit Windows:
   ```powershell
   C:\vcpkg\vcpkg install raylib:x64-windows
   ```
3. Open `SUPERMANOBROS.sln`, choose **x64** (Debug or Release), and press **F5**.
   Visual Studio starts the game with `SUPERMANOBROS/` as the working directory, and
   vcpkg copies `raylib.dll` / `glfw3.dll` next to the `.exe`.

### Option B: CMake (Windows, Linux, macOS)

Tested on Ubuntu 24.04 with gcc. Windows and macOS should work the same way.

If raylib is already installed (vcpkg, Homebrew `brew install raylib`, a Linux
package…), CMake uses it. Otherwise it downloads and builds raylib 5.5 automatically.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The build copies `assets/` and `maps/` next to the executable (`scores.txt` is
created there the first time a score is saved). Run it
from that folder, e.g. `cd build && ./SUPERMANOBROS`. On Windows with a
multi-config generator, use `build\Release\SUPERMANOBROS.exe`. On Linux, raylib
needs the usual X11/OpenGL development packages (see the
[raylib wiki](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux)).

## Level files

Every character in `maps/levelN.txt` is one 40×40 tile:

| Char | Meaning | Char | Meaning |
| --- | --- | --- | --- |
| `.` | Empty sky | `P` | Player start |
| `#` | Brick (solid) | `E` | Enemy |
| `G` | Dirt (solid) | `C` | Coin |
| `M` | Dirt with grass (solid) | `B` | Finish flag |
| `X` | Bonus box (solid) | `T` | Entry tube |
| `S` | Stone (solid) | `U` | Exit tube |
| `V` | Ice/glass (solid) | `N` | Friend character (decoration) |
| `D` | Cloud (decoration) | `I` | Bush (decoration) |
| `K` | Invisible wall that only blocks enemies | | |

To add a level, add a new `levelN.txt`, list it in the `levels[]` array in
`main.c`, raise `LEVEL_COUNT` in `level.h`, and add `assets/levels/levelN.png` as
its thumbnail.

## Changing the art

Every image and sound can be swapped. Keep the same file name and roughly the same
size (tiles are 40×40). To recreate the default placeholders:

```bash
pip install pillow lameenc
python tools/generate_placeholder_assets.py
```

## Project report (summary)

- **Goal:** build a stable, fun platformer in C with raylib, and learn game loops,
  collision detection and level design along the way.
- **Method:** the basic mechanics came first (movement, jumping, gravity), then
  coins, enemies and fireballs. Levels were designed as `.txt` maps so they were
  easy to edit. Each feature was tested as it was added. The game was developed
  on Windows (Visual Studio, VS Code) and macOS (Xcode).
- **Result:** a working platformer with jumping, fireballs, coins, enemies,
  teleporting tubes and editable levels. Problems such as the character getting
  stuck or falling through the map were fixed through testing.
- **Future ideas:** power-ups (grow / fire power), tubes that lead to new maps,
  two-player mode, stronger enemies and a story mode.

## References

- [raylib](https://www.raylib.com/) and the [raylib cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)
- [davidbuzatto/RayMario](https://github.com/davidbuzatto/RayMario) and
  [Quantum-Fringe-Entertainment/Raylib-Super-Mario-Clone](https://github.com/Quantum-Fringe-Entertainment/Raylib-Super-Mario-Clone):
  open-source raylib platformers studied for ideas on mechanics and project layout.
  No code from them is included here.

## License

The source code is released under the [MIT License](LICENSE). The placeholder
assets in `SUPERMANOBROS/assets/` are released under CC0 1.0 (see [ASSETS.md](ASSETS.md)).

## Legal

This is a non-commercial student project. It is not affiliated with, endorsed by or
connected to Nintendo or any other game company. All trademarks belong to their
owners. The placeholder assets in `SUPERMANOBROS/assets/` are original and released
under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) (see [ASSETS.md](ASSETS.md)).

---

## Türkçe

**Super Mano Bros**, C dili ve raylib kütüphanesiyle yazılmış 2D bir platform
oyunudur. Bölümler `maps/`
klasöründeki `.txt` dosyalarıdır.

- **Derleme:** Visual Studio 2022'de raylib'i vcpkg ile kurun
  (`vcpkg install raylib:x64-windows` ve `vcpkg integrate install`), sonra
  `SUPERMANOBROS.sln` dosyasını açıp x64 ile çalıştırın. Alternatif olarak CMake
  kullanabilirsiniz (yukarıdaki "Option B" bölümüne bakın).
- **Kontroller:** ok tuşları ile hareket ve zıplama, `Left Shift` ateş topu, `↓`
  boruya girme, `M` sessiz, `F` tam ekran.
- **Görseller ve sesler:** derste kullanılan sprite ve müzikler ticari oyunlardan
  alındığı için telif nedeniyle bu depoya **konmadı**. Yerlerine
  `tools/generate_placeholder_assets.py` ile üretilmiş, aynı dosya adlarına sahip
  özgün (CC0) geçici görseller ve sesler eklendi.
- **Lisans:** kaynak kod [MIT lisansı](LICENSE) ile yayınlanmıştır.
