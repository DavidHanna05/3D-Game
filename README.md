# DMET 502 Project 2: Graveyard 3D World

Built on the 3D_LAB Visual Studio project (OpenGL 4.3 core, GLFW, GLAD, GLM, Assimp, stb_image).

## Build and run
1. Open `Template.sln` in Visual Studio 2022 and pick **Debug | x64**.
2. Build and run (F5). A post-build step copies `assimp-vc143-mt.dll` next to the `.exe` for you.
3. Run from Visual Studio so the working folder is the project folder. Paths like `models/...`, `shaders/...` and `sounds/...` are relative to it.

## Who owns which file
Only edit your own files. Each member's code is in their own folder (`M1/` to `M4/`); the lab files (`camera.h`, `shader.h`, `model.h`, `mesh.h`, `stb_image.h`) stay at the root. All folders are on the include path, so write `#include "globals.h"` without a folder name.

| Member | Files |
|---|---|
| M1 | `main.cpp`, `M1/` (`globals.h`, `scene.h`, `player.h`, `audio.h`, `objects_m1.h`), `models/player`, `models/ground`, `models/cemetery/{iron_gate,coffin,tombstone,dead_tree}` |
| M2 | `M2/` (`camera_control.h`, `ui_buttons.h`, `objects_m2.h`), `shaders/ui.*`, `textures/ui/*`, `models/cemetery/{lantern,scarecrow,angel_statue,wooden_fence}` |
| M3 | `M3/` (`lights.h`, `objects_m3.h`, `shaders/model.vert`, `shaders/model.frag`), `models/chapel/{church_bell,candle_stand,altar,broken_wall}` |
| M4 | `M4/` (`interaction.h`, `horror.h`, `objects_m4.h`), `models/chapel/{sarcophagus,potion_bottle,church_pew,stone_pillar}` |

Every file is an empty **skeleton**: includes plus the Section 5 signatures with `// TODO Mx` bodies, so the project compiles from day 1. `globals.h` and `scene.h` hold the shared interfaces exactly as in Section 5.

## Conventions
- Every function is defined in its header. Only `main.cpp` includes them, so there is just one compile unit.
- Models, shaders, textures and sounds stay in the shared folders below (paths like `models/...` are relative to the project folder).
- Put each model in its folder as `<folder_name>.obj` plus its `.mtl` and textures, for example `models/chapel/altar/altar.obj`. Texture paths in the `.mtl` must be plain file names.
- Sounds go in `sounds/`: `footsteps.wav boundary.wav music.wav view.wav interact.wav horror.wav`.
