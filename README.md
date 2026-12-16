# Realtime Rendering Engine

A real-time OpenGL renderer in C++ and Qt 6 with HDR bloom, an ASCII art filter, GPU-instanced L-system plants and particles.

<!--
  Demo GIFs go here. Put the files in docs/media/ and uncomment:
  ![Mushroom forest](docs/media/mushroom_forest.gif)
  ![Neon reactor](docs/media/neon_reactor.gif)
  ![ASCII filter](docs/media/ascii.gif)
-->

## Features

- **HDR bloom.** The scene renders to a floating point buffer. A bright pass keeps pixels above a threshold, a ping-pong Gaussian blur spreads them, and the result is added back to the image.
- **Tone mapping.** Exposure-based tone mapping and gamma correction bring HDR brightness into the displayable range.
- **ASCII filter.** Replaces each screen cell with a character from a glyph atlas chosen by brightness, in colour or monochrome. Inspired by Acerola's video.
- **Depth shading.** Fades distant geometry towards black between a start and an end distance, in the lighting shader.
- **GPU instancing.** Each plant shape is built once and drawn at every placement with one instanced draw call, and repeated OBJ meshes get one call per material, so hundreds of plants stay fast.
- **L-system plants.** Five presets (tree, bush, fan coral, frond, spore tree) are grown from L-system rules with a 3D turtle and turned into meshes.
- **OBJ loading with materials.** Loads `.obj` files with their `.mtl` colours, split by material. Faces with more than three sides are triangulated, missing normals are generated, and a bad file is skipped with an error instead of crashing.
- **Particles.** Objects marked as emitters spawn particles from their surface. Particles are drawn as soft, camera-facing quads that fade out as they age.

## Sample scenes

| Scene | What it shows |
|---|---|
| `scenefiles/mushroom_forest_instanced.json` | Instanced OBJ mushrooms, hundreds of L-system plants and spore particles. Loads at startup. |
| `scenefiles/neon_reactor.json` | Emissive walls and point lights, a good scene for bloom and tone mapping. |

Use **Load Scene** in the sidebar to switch between them.

## Controls

### Camera

| Input | Action |
|---|---|
| W / A / S / D | Move forward, left, back, right |
| Space | Move up |
| Ctrl (⌘ Command on macOS) | Move down |
| Left mouse drag | Look around |

### Sidebar

| Control | Range | What it does |
|---|---|---|
| Load Scene | | Opens a scene file (`.json`). |
| **Tessellation** | | |
| Parameter 1 | 1 to 25 | Smoothness of the built-in shapes (higher is smoother and heavier, no effect on OBJ meshes). |
| Parameter 2 | 1 to 25 | Second smoothness value, controls the slices around the sphere, cone and cylinder. |
| **Camera** | | |
| Near Plane | 0.01 to 10 | Closest distance the camera sees, anything nearer is clipped. |
| Far Plane | 10 to 100 | Farthest distance the camera sees, anything farther is clipped. |
| **Particles** | | |
| Density | 1 to 500 | Particles spawned per emitter tick (about 60 ticks per second). |
| Life | 0.1 to 10 | How long particles live. |
| **L-Systems** | | |
| Iterations | 1 to 8 | How many times the L-system rules are applied (higher grows bigger, denser plants). |
| **Depth Shading** | | |
| Strength | 0 to 1 | How dark far parts get (0 is off, 1 fades them to black). |
| Start Distance | 0 to 20 | Distance from the camera where dimming begins. |
| End Distance | 0 to 20 | Distance where dimming reaches full strength. |
| **Post-processing** | | |
| Bloom | on or off | Turns the glow effect on. |
| Bloom Threshold | 0 to 10 | How bright a pixel must be to glow (lower means more glow). |
| Bloom Intensity | 0 to 3 | How strongly the glow is added back to the image. |
| Tone Mapping | on or off | Compresses HDR brightness into the displayable range and applies gamma. |
| Exposure | 0.01 to 4 | Brightness before tone mapping (higher is brighter). |
| **ASCII** | | |
| ASCII | on or off | Turns the ASCII filter on. |
| ASCII Cell Size | 4 to 32 | Pixels per character (smaller means more detail). |
| ASCII Color | on or off | Colours each character with the scene colour, or draws it in white. |
| ASCII Contrast | 0.2 to 1.5 | Brightness curve before picking a character (lower is brighter and denser). |
| ASCII Max Glyph | 1 to 9 | Highest character in the 10 glyph set the filter may use (9 is the densest). |

The particle pool holds 5000 particles, so Density × 60 × Life is capped at 5000. When one slider would go past the cap, it stops at the highest allowed value.

## Download

A prebuilt macOS app is on the [Releases](../../releases) page. Download `RealtimeRenderingEngine-macOS.dmg`, open it and drag the app into Applications. It is a universal app (Apple Silicon and Intel) and needs macOS 12 or later.

The app is not notarized, so macOS blocks it the first time. Open **System Settings → Privacy & Security** and click **Open Anyway**, or run:

```sh
xattr -dr com.apple.quarantine "/Applications/Realtime Rendering Engine.app"
```

There is no Windows download. Windows builds have to be made on Windows (see below).

## Building

You need Qt 6 (Core, Gui, OpenGL, OpenGLWidgets), CMake 3.16 or newer and a C++20 compiler. GLEW, GLM and tinyobjloader are included in `external/`.

### Qt Creator

1. Open `CMakeLists.txt` in Qt Creator.
2. Pick a Qt 6 desktop kit and click **Configure Project**.
3. Press **Run**.

### Command line

```sh
cmake -S . -B ../build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=~/Qt/6.9.3/macos
cmake --build ../build
open ../build/RealtimeRenderingEngine.app     # macOS
```

Change `CMAKE_PREFIX_PATH` to your Qt install. Without Ninja, leave out `-G Ninja`.

### macOS package

```sh
scripts/package-macos.sh
```

Builds a universal Release app, bundles Qt with `macdeployqt` and writes `dist/Realtime Rendering Engine.app` and `dist/RealtimeRenderingEngine-macOS.dmg`. Set `QT_DIR` if Qt is not in `~/Qt/6.9.3/macos`.

The project has only been built and tested on macOS. `CMakeLists.txt` has the Windows settings (static GLEW, `opengl32`), but the Windows build is untested.

## Project layout

```
src/
  rendering/        OpenGL setup, camera, shapes, mesh and instanced drawing
  postprocessing/   framebuffers, bloom, tone mapping and ASCII passes
  plants/           L-system rules, turtle and plant meshes
  particles/        particle emitters
  utils/            scene file parsing, OBJ loading, resource paths
  ui/               Qt main window and sidebar
shaders/            GLSL shaders (compiled into the app as Qt resources)
textures/           ASCII glyph atlas
scenefiles/         sample scenes
meshes/             OBJ models and materials used by the scenes
external/           GLEW, GLM, tinyobjloader
scripts/            packaging script
docs/media/         screenshots and GIFs for this README
```

## Credits

- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) by Syoyo Fujita and contributors (MIT license).
- Acerola, [I Tried Turning Games Into Text](https://www.youtube.com/watch?v=gg40RWiaHRY), the inspiration for the ASCII filter.
- LearnOpenGL: [Instancing](https://learnopengl.com/Advanced-OpenGL/Instancing) and [Bloom](https://learnopengl.com/Advanced-Lighting/Bloom).

Built as the final project for Brown University's CS 1230 (Computer Graphics) by:

- Umar Sheikh
- juliicory
- Ivan-out
