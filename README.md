# Super Mario Galaxy 2 for macOS

An unofficial native port of **Super Mario Galaxy 2** for Apple Silicon Macs. The game runs as an ARM64 macOS application without a Wii emulator. This repository includes the C++ source for the port, the patches used to build it, and the tools used to compare it with the original Wii game.

[Browse the C++ source](port/claude-run/src/) · [Download the Mac build](https://github.com/nlarch/galaxy2-lab/releases/tag/c209) · [Read the development notes (French)](docs/comment-jai-fait.md)

## What's playable

Build **c209** includes the title screen, file selection, the prologue, and the first mission of **Sky Station Galaxy** (`IslandFleetGalaxy`). You can fight Peewee Piranha and collect the Power Star. Only the first galaxy is playable. The world map, some transitions, and several cutscenes still differ from the Wii version.

## Run on macOS

You'll need an Apple Silicon Mac and the extracted files from your own copy of the Wii game. The release includes the native application, graphics pipeline caches, a launcher, and a control configuration. Game data and save files are excluded.

1. Download and unzip [Galaxy2-c209-arm64.zip](https://github.com/nlarch/galaxy2-lab/releases/download/c209/Galaxy2-c209-arm64.zip).
2. Place the extracted game data in a folder named `disque` next to `Petari.app` and `Jouer.command`. Check that both `disque/files/` and `disque/sys/` exist.
3. Double-click `Jouer.command`. The launcher creates a separate `sauvegarde/` folder for saves and settings.

| Action | Keyboard or mouse |
| --- | --- |
| A | Space or left click |
| B | Right click |
| Spin | F or middle click |

## Explore the source

The port builds on **Petari** and **MacioGalaxy**, two community projects for the first Super Mario Galaxy. I used [Ghidra](ghidra/) to study the original Wii executable and identify where Galaxy 2 diverged from that shared engine.

- **Gameplay** — Start with the [Launch Star](port/claude-run/src/SuperSpinDriver.sjis.cpp), [Luma](port/claude-run/src/Tico.sjis.cpp), or [Peewee Piranha](port/claude-run/src/DinoPackunBaby.sjis.cpp). Files ending in `.sjis.cpp` retain their original encoding.
- **Build process** — [patches.py](port/claude-run/patches.py) assembles changes from the `port/claude-*` directories. [build.py](port/claude-run/build.py) recompiles modified units and links the app.
- **Development tools** — The [orchestrator](orchestrator/) and [dashboard](cockpit/) coordinated the early work. The [orchestration notes](docs/orchestration.md) explain why a single integrator took over builds and releases.

### Build status

**A clean clone cannot yet rebuild c209.** The build scripts reference absolute paths, object files, and libraries from the original development machine. Use the prebuilt release to play.

This snapshot includes 157 C++ files from the final build directory and the c209 patches. The dependency list and two source templates, Patakuri and RestartObj, come from the c208 archive. The [isolated rebuild check](docs/methode/archive-finale.md) applies to c208. Third-party components retain their respective rights.

## Verification

The [PowerPC comparison tool](docs/outils/compare_ppc.py) recompiles reconstructed functions for Wii and compares the output with the original executable. Of 1,250 functions tested, 1,071 matched byte for byte. That sample measures accuracy only for the functions tested.

[Recordings from Dolphin](docs/methode/ecarts-dolphin.md) provided a behavioral reference. Aligning the recordings at the same gameplay event made it possible to compare the prologue, boss fight, ship, and world map across both versions. The final build passed the [automated gameplay checks](port/claude-run/parcours-v1.sh) on November 12, 2026.

Run the Python tests for the development tools independently of the game with these commands from the repository root.

```sh
python3 -m unittest discover -s tests/orchestrator
python3 -m unittest discover -s tests/cockpit
```

[Development history (French)](docs/historique.md) · [Technical notes (French)](docs/comment-jai-fait.md)
