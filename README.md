# CRAY LDR CRAFT

A personal-use audio effects crafting VST3 for Windows, built with JUCE 8.0.6, C++17 and CMake.

## Project status
**Stage:** specification and repository bootstrap. No compiled plugin or DSP implementation is claimed yet.

## Core concept
A Minecraft-native visual experience used as an audio-effects crafting interface:
- Classic Minecraft inventory layout and 3x3 crafting table.
- Drag-and-drop audio-effect ingredients into any of the nine crafting slots.
- Recipe recognition independent of slot position.
- Instant Craft applies a curated recipe preset; Edit Craft opens the generated DSP chain.
- Play and Crafting screens.
- Designed for individual tracks and the master bus.

## Important asset boundary
The intended private build may use genuine Minecraft game assets supplied locally by the owner. This public repository must not contain Minecraft-owned textures, sprites, fonts, sounds, extracted game files, or downloaded Google Images copies unless the relevant rights and permissions explicitly allow redistribution.

Google Images is a discovery tool, not a licence.

The source tree separates local-only assets at Resources/OriginalMinecraft/ from project-generated resources at Resources/Generated/. The local-only directory is ignored by Git.

Do not commit, push, attach to releases, or distribute a build containing Minecraft assets without confirming applicable permissions. Making a repository private later does not erase public clones, caches, forks, or previous downloads.

## Initial ingredient set
1. Pitch
2. Filter
3. Reverb
4. Delay
5. Chorus
6. Distortion
7. Saturation
8. Noise
9. Compressor

## Initial recipes
| Ingredients | Result |
|---|---|
| Delay + Reverb | Echo Chamber |
| Pitch + Reverb | Slowed + Reverb |
| Filter + Reverb | Underwater |
| Delay + Filter | Dub Echo |
| Saturation + Noise | Lo-Fi |
| Delay + Pitch | Dream |
| Pitch + Chorus | Shimmer |
| Distortion + Noise | Wasteland |
| Filter + Distortion | Old Radio |

Recipes are recognized regardless of positions in the 3x3 grid. Duplicate ingredients are allowed. Unknown combinations produce a custom chain in row-major order (left-to-right, top-to-bottom).

## Audio-engine requirements
- Real DSP for every ingredient; no visual-only processing.
- Mono and stereo support; 44.1–192 kHz.
- Correct host latency reporting where applicable.
- Parameter smoothing and click-free transitions.
- No allocation, disk I/O, blocking mutexes, or GUI work in the audio callback.
- Robust handling of denormals and non-finite values.
- Host automation and complete state save/restore.
- Shared DSP engine between Instant Craft and Edit Craft.

## UI requirements
- Pixel-art rendering with nearest-neighbour scaling.
- Genuine Minecraft assets only in the owner's local build, subject to applicable rights.
- Resizable JUCE interface; initial target 1100x760.
- Inventory, crafting grid, result slot, tooltips, ingredient drag/drop, Play and Crafting screens.
- No 3D engine or WebView for the first version.

## Build target
- Windows x64 VST3; JUCE 8.0.6; C++17; CMake.
- FL Studio 26 and Cubase 13 compatibility targets.

## Validation gate
A successful compile is not sufficient. Validate DSP behaviour, recipe matching, drag/drop, duplicate ingredients, custom-chain order, parameter automation, state restoration, mono/stereo, sample rates, stability, and actual loading/operation in FL Studio 26 and Cubase 13.

## Repository layout target
Source/Audio, Source/DSP, Source/Crafting, Source/Recipes, Source/State, Source/Plugin, Source/UI, Resources/Generated, Resources/OriginalMinecraft (local-only), Tests, cmake.