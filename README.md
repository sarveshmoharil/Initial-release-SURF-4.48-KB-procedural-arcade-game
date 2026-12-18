@'
# SURF 🌊

### A tiny procedural surfing arcade game written in C.

**4,480 bytes. No game engine. No external assets. Just C.**

SURF is a lightweight, procedurally generated terminal arcade game built as an experiment in extreme executable size optimization.

The game generates its ocean environment dynamically using deterministic coordinate-based hashing instead of storing a conventional map.

## Features

- 🌊 Procedurally generated ocean
- 🏝️ Dynamic docks, rocks and obstacles
- 🦈 Moving sharks
- 🛟 Collectible buoys
- 🌅 Dynamic day/night lighting
- 🌊 Animated water and waves
- 🎮 Player steering, boosting and braking
- ❤️ Three-life gameplay system
- 🏆 Distance-based scoring and high scores
- 💾 Persistent player state and autosaving

## Controls

| Key | Action |
|---|---|
| A | Steer left |
| D | Steer right |
| S | Boost |
| W | Brake |
| Q | Save and quit |

## Screenshots

Gameplay screenshots coming soon.

## Technical Specifications

| Property | Value |
|---|---|
| Language | C |
| Platform | Windows |
| Architecture | x86 (32-bit) |
| Executable format | PE32 |
| Executable size | 4,480 bytes |
| Rendering | ANSI 24-bit true colour |
| World generation | Deterministic procedural generation |
| Persistence | Binary save system |
| External assets | None |

## Running the Game

Download `surf.exe` from this repository.

Run it in Windows Terminal:

```powershell
.\surf.exe