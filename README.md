# DMET 502 Project 2: Graveyard 3D World

Built on the 3D_LAB Visual Studio project (OpenGL 4.3 core, GLFW, GLAD, GLM, Assimp, stb_image).

## Build and run
1. Open `Template.sln` in Visual Studio 2022 and pick **Debug | x64**.
2. Build and run (F5). A post-build step copies `assimp-vc143-mt.dll` next to the `.exe` for you.
3. Run from Visual Studio so the working folder is the project folder. Paths like `models/...`, `shaders/...` and `sounds/...` are relative to it.

## Who owns which file
Only edit your own files. See the team plan, Section 4.

| Member | Files |
|---|---|
| M1 | `main.cpp`, `globals.h`, `scene.h`, `player.h`, `audio.h`, `objects_m1.h`, `models/player`, `models/ground`, `models/cemetery/{iron_gate,coffin,tombstone,dead_tree}` |
| M2 | `camera_control.h`, `ui_buttons.h`, `shaders/ui.*`, `textures/ui/*`, `objects_m2.h`, `models/cemetery/{lantern,scarecrow,angel_statue,wooden_fence}` |
| M3 | `shaders/model.*`, `lights.h`, `objects_m3.h`, `models/chapel/{church_bell,candle_stand,altar,broken_wall}` |
| M4 | `interaction.h`, `horror.h`, `objects_m4.h`, `models/chapel/{sarcophagus,potion_bottle,church_pew,stone_pillar}` |

Every file is an empty **skeleton**: includes plus the Section 5 signatures with `// TODO Mx` bodies, so the project compiles from day 1. `globals.h` and `scene.h` hold the shared interfaces exactly as in Section 5.

## Conventions
- Every function is defined in its header. Only `main.cpp` includes them, so there is just one compile unit.
- Put each model in its folder as `<folder_name>.obj` plus its `.mtl` and textures, for example `models/chapel/altar/altar.obj`. Texture paths in the `.mtl` must be plain file names.
- Sounds go in `sounds/`: `footsteps.wav boundary.wav music.wav view.wav interact.wav horror.wav`.
