# Asset Credits

## Sprites and sounds — original, CC0

All sprites in `assets/sprites/` and all sounds in `assets/sounds/` are **original works** created for
OPERATION: CAMPUS STRIKE. They are generated procedurally by `tools/gen_assets.py` (Python + Pillow, fixed seed,
deterministic). No third-party art or audio is included.

They are dedicated to the public domain under **CC0 1.0 Universal**
(https://creativecommons.org/publicdomain/zero/1.0/).

To regenerate them: `python tools/gen_assets.py` (needs Pillow).

| Folder | Files |
|--------|-------|
| `sprites/player/` | `player.png` (64×64, faces +x) |
| `sprites/enemies/` | `grunt.png`, `rifleman.png`, `shotgunner.png`, `sniper.png`, `guard.png`, `elite.png` (64×64, face +x) |
| `sprites/environment/` | `ammo_crate.png`, `medkit.png` (32×32) |
| `sounds/` | `pistol`, `rifle`, `shotgun`, `sniper`, `enemy_shot`, `reload`, `empty`, `hit_wall`, `hit_dummy`, `footstep_a`, `footstep_b`, `explosion`, `pickup` (`.wav`, 16-bit mono 22050 Hz) |

## Font

The default raylib font is used (part of raylib, zlib/libpng licence, © Ramon Santamaria).

## Libraries

- raylib — zlib/libpng licence — https://www.raylib.com/
