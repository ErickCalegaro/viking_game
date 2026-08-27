# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```sh
make clean all   # Full rebuild (also triggered by Ctrl+Shift+B in VS Code)
make all         # Incremental build
make clean       # Remove build artifacts
```

The executable is generated at `output/VikingGame_V.V.VV.exe` (version from `config.mk`). SDL2 DLLs are copied automatically from `res/` to `output/` on build.

**Toolchain:** GCC via MinGW (w64devkit), C17 standard. Libraries live in `lib/` (pre-compiled SDL2 `.a` files).

**Configuration (`config.mk`):**
- `APP_VERSION` — semantic version used in the output filename
- `LOG_LEVEL` — verbosity: `LOG_NONE` | `LOG_FATAL` | `LOG_ERROR` | `LOG_WARN` | `LOG_INFO` | `LOG_DEBUG`

## Architecture

**Language/Runtime:** C17 + SDL2, SDL2_image, SDL2_ttf. No scripting layer.

### Entity-Component System (ECS)

The core is in `entity.c/h`. Each entity is an `EntityHandle` (int index into component arrays). Components available: `Position`, `Scale`, `Health`, `Collision`, `Velocity`. Max 100 entities (`MAX_COMPONENTS`).

Global entity handles declared in `screen.h`:
- `ghPlayerHandle` — the Viking player
- `ghEnemyHandle` — active enemy (Wolf / Troll / Warrior)

### Game State Machine

`main.c` owns the top-level loop. States:

```c
STATE_MENU, STATE_PAUSE, STATE_DEATH, STATE_TRAVEL,
STATE_LEVEL_1 … STATE_LEVEL_5, STATE_GAMEOVER, STATE_WIN
```

Only `STATE_LEVEL_1` is fully implemented. All other states are stubs.

### Per-Frame Flow

```
main_Loop()
  └─ level_1_Loop()
        ├─ screen_Update()   // move entities, apply velocity, handle input
        └─ screen_Render()   // clear → tilemap → player → enemies → present
```

### Rendering Pipeline (`screen.c`)

`screen_Render()` draws in order: tilemap, player `t_GameObject`, enemy `t_GameObject`. Each `t_GameObject` holds a texture, sprite animation state, and source/destination SDL rects.

### Tilemap (`map.c`, `level_1.c`)

- Grid: 20 rows × 40 columns, 32×32 px tiles → 1280×640 canvas (matches default window).
- Level 1 tile data is a hardcoded 2D array in `level_1.c`. Tile index 12 = AIR.
- `collision.c` uses the tilemap for tile-based collision (`collision_CheckVector`).

### Sprite Animation (`sprite.c`, `object.c`)

Animation types: `IDLE`, `WALK`, `JUMP`. Frame-based, speed configurable per sprite. `SDL_RendererFlip` handles left/right facing.

### Return Type Convention

All non-trivial functions return `e_Ret` (defined in a shared header):

```c
RET_OK, RET_ABORT, RET_COLLISION, RET_INV_PARAM,
RET_INIT_ERROR, RET_SDL_ERROR, RET_MAP_ERROR, RET_POS_ERROR, RET_OBJ_ERROR
```

## Adding a New Level

1. Create `src/level_N.c` and `inc/level_N.h` following the `level_1` pattern.
2. Define a 20×40 tile array and implement `level_N_Init()` / `level_N_Loop()`.
3. Add the `STATE_LEVEL_N` case to the state machine in `main.c`.
4. Add the new `.c` file — the Makefile picks up all `src/*.c` automatically.

## Key Constants

| Symbol | Value | Location |
|--------|-------|----------|
| `SPEED` | 3 px/frame | `screen.h` or `control.h` |
| `MAX_COMPONENTS` | 100 | `entity.h` |
| Tile size | 32 px | `map.h` |
| Target FPS | 60 | `main.c` (frame delay = 1000/60 ms) |
| Window size | 1280×640 | `screen.c` |
