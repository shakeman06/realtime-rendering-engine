# Realtime Rendering Engine

A real-time OpenGL renderer in C++ and Qt 6 with HDR bloom, an ASCII art filter, GPU-instanced L-system plants and particles.

## Features

- **HDR bloom.** The scene renders to a floating point buffer. A bright pass keeps pixels above a threshold, a ping-pong Gaussian blur spreads them, and the result is added back to the image.
- **Tone mapping.** A shoulder curve leaves values below 0.8 unchanged and rolls brighter values off smoothly towards white, so highlights keep their detail instead of clipping while colours and contrast stay as they are.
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

<img src="docs/media/forest_plain.png" alt="Mushroom forest with effects off" width="49%"> <img src="docs/media/forest_all_effects.png" alt="Mushroom forest with bloom, tone mapping and ASCII on" width="49%">

![Neon reactor scene with effects off, bloom on and ASCII on](docs/media/neon_reactor_strip.png)

Use **Load Scene** in the sidebar to switch between them.

## Custom scenes

Save this example as a `.json` file anywhere the app can read it, then open it with **Load Scene** in the sidebar.

```json
{
  "globalData": {"ambientCoeff": 0.3, "diffuseCoeff": 0.9, "specularCoeff": 0.2},
  "cameraData": {"position": [0, 1, 4], "focus": [0, 0, 0], "up": [0, 1, 0], "heightAngle": 45},
  "groups": [
    {"lights": [{"type": "directional", "color": [1, 1, 1], "direction": [-1, -2, -3]}]},
    {"translate": [-0.7, 0, 0], "primitives": [{"type": "sphere", "diffuse": [1, 0.4, 0.1]}]},
    {"translate": [0.7, 0, 0], "primitives": [{"type": "cube", "diffuse": [0.2, 0.6, 1]}]}
  ]
}
```

- **Objects.** Set `type` to `sphere`, `cube`, `cylinder`, `cone`, `mesh` or `lsystem`.
- **Lights.** All use `color`. A `directional` light needs `direction`, a `point` light needs `attenuationCoeff`, and a `spot` needs both plus `angle` and `penumbra` in degrees.
- **Transforms.** Groups accept `translate` and `scale` as XYZ triples, `rotate` as `[x, y, z, degrees]` and `matrix` as four rows of four numbers.
- **Groups.** Nest `groups` or reuse a named entry from `templateGroups` with `{"name": "example"}`.
- **OBJ meshes.** A `mesh` needs `meshFile`. Use an absolute path or a path relative to the JSON file, such as `models/tree.obj`. The packaged `.app` can load both from outside the bundle. Material paths are relative to the OBJ.
- **Plants.** Set `lsystem` to `tree`, `bush`, `fanCoral`, `frond` or `treeSpore` on an `lsystem` object.
- **Particles.** Add `"emitter": true` to a built-in shape or mesh to emit particles.
- **Materials.** Use RGB triples for `ambient`, `diffuse`, `specular` and `emissive`, and a number for `shininess`.
- **Scene options.** Set `backgroundColor` and `useHDRLighting` in `globalData`.

## Controls

### Camera

| Input | Action |
|---|---|
| W / A / S / D | Move forward, left, back, right |
| Space | Move up |
| Ctrl (⌘ Command on macOS) | Move down |
| Left mouse drag | Look around |

### Sidebar

#### Scene

| Control | Range | What it does |
|---|---|---|
| Load Scene | | Opens a scene file (`.json`). |

#### Tessellation

| Control | Range | What it does |
|---|---|---|
| Parameter 1 | 1 to 25 | Smoothness of the built-in shapes (higher is smoother and heavier, no effect on OBJ meshes). |
| Parameter 2 | 1 to 25 | Second smoothness value, controls the slices around the sphere, cone and cylinder. |

#### Camera

| Control | Range | What it does |
|---|---|---|
| Near Plane | 0.01 to 10 | Closest distance the camera sees, anything nearer is clipped. |
| Far Plane | 10 to 100 | Farthest distance the camera sees, anything farther is clipped. |

#### Particles

| Control | Range | What it does |
|---|---|---|
| Density | 1 to 500 | Particles spawned per emitter tick (about 60 ticks per second). |
| Life | 0.1 to 10 | How long particles live. |

The particle pool holds 5000 particles, so Density × 60 × Life is capped at 5000. When one slider would go past the cap, it stops at the highest allowed value.

#### L-Systems

| Control | Range | What it does |
|---|---|---|
| Iterations | 1 to 8 | How many times the L-system rules are applied (higher grows bigger, denser plants). |

#### Depth Shading

| Control | Range | What it does |
|---|---|---|
| Strength | 0 to 1 | How dark far parts get (0 is off, 1 fades them to black). |
| Start Distance | 0 to 20 | Distance from the camera where dimming begins. |
| End Distance | 0 to 20 | Distance where dimming reaches full strength. |

#### Post-processing

| Control | Range | What it does |
|---|---|---|
| Bloom | on or off | Turns the glow effect on. |
| Bloom Threshold | 0 to 10 | How bright a pixel must be to glow (lower means more glow). |
| Bloom Intensity | 0 to 3 | How strongly the glow is added back to the image. |
| Tone Mapping | on or off | Rolls off values brighter than the display can show so highlights keep their detail; darker values are left unchanged. |
| Exposure | 0.01 to 4 | Brightness before tone mapping, only used when Tone Mapping is on (higher is brighter; 1.0 matches the brightness with Tone Mapping off). |

#### ASCII

| Control | Range | What it does |
|---|---|---|
| ASCII | on or off | Turns the ASCII filter on. |
| ASCII Cell Size | 4 to 32 | Pixels per character (smaller means more detail). |
| ASCII Color | on or off | Colours each character with the scene colour, or draws it in white. |
| ASCII Contrast | 0.2 to 1.5 | Brightness curve before picking a character (lower is brighter and denser). |
| ASCII Max Glyph | 1 to 9 | Highest character in the 10 glyph set the filter may use (9 is the densest). |

## Download

A prebuilt macOS app is on the [Releases](https://github.com/shakeman06/realtime-rendering-engine/releases) page. Download `RealtimeRenderingEngine-macOS.dmg`, open it and drag the app into Applications. It is a universal app (Apple Silicon and Intel) and needs macOS 12 or later.

The app is not notarized, so macOS blocks it the first time. Open **System Settings → Privacy & Security** and click **Open Anyway**.

Download [RealtimeRenderingEngine-Windows.zip](https://github.com/shakeman06/realtime-rendering-engine/releases/latest/download/RealtimeRenderingEngine-Windows.zip), extract it and double-click `RealtimeRenderingEngine.exe`.

If Windows says "Windows protected your PC" and you trust the download, click **More info**, then **Run anyway**.

## Contributors

- [@shakeman06](https://github.com/shakeman06)
- [@juliicory](https://github.com/juliicory)
- [@van-outline](https://github.com/van-outline)

## Credits

- [GLEW](https://github.com/nigels-com/glew)
- [GLM](https://github.com/g-truc/glm)
- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) (MIT license)
- Acerola's [I Tried Turning Games Into Text](https://www.youtube.com/watch?v=gg40RWiaHRY) inspired the ASCII filter.
- LearnOpenGL's guides to [Instancing](https://learnopengl.com/Advanced-OpenGL/Instancing) and [Bloom](https://learnopengl.com/Advanced-Lighting/Bloom).
