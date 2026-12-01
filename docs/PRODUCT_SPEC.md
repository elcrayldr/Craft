# CRAY LDR CRAFT — Product & Engineering Specification

## Product definition
A VST3 audio-effects crafting workstation. The 3×3 Minecraft crafting table is the primary interaction model, not a decorative skin around a conventional effects rack.

## Main screen composition
- Header: CRAY LDR CRAFT title and navigation.
- Main workbench: large 3×3 crafting table, visually dominant.
- Inventory: nine draggable effect ingredients with labels and hover descriptions.
- Result column: crafted item, recipe name, Craft / Clear actions.
- Footer: Play / Edit Craft navigation, Wet and Output controls.
- Pixel-art rendering; nearest-neighbour scaling for original Minecraft textures.
- Resizable from 820×620; default 1100×760.

## Ingredients
Pitch, Filter, Reverb, Delay, Chorus, Distortion, Saturation, Noise, Compressor.

## Recipes
Echo Chamber (Delay+Reverb), Slowed + Reverb (Pitch+Reverb), Underwater (Filter+Reverb), Dub Echo (Delay+Filter), Lo-Fi (Saturation+Noise), Dream (Delay+Pitch), Shimmer (Pitch+Chorus), Wasteland (Distortion+Noise), Old Radio (Filter+Distortion).

Recipes match independent of slot position. Duplicate ingredients are allowed. Unknown combinations use row-major order. Empty grid is bypass.

## Audio and host
- VST3, Windows x64, JUCE 8.0.6, C++17.
- Mono/stereo, 44.1–192 kHz.
- Host-automatable Wet, Output and all nine slot parameters.
- APVTS state serialization for DAW save/restore.
- No allocation, locks, disk I/O or GUI operations in the audio callback.
- Atomic chain updates and parameter smoothing are required.
- Current DSP algorithms are functional prototypes only. Pitch shifting, reverb quality, chorus, noise character, module controls and preset tuning remain engineering work before commercial release.

## Minecraft asset integration
The pinned Resources/MinecraftAssets git submodule contains the original assets/minecraft/textures/gui/container/crafting_table.png and related game textures. The plugin loads local files; it must not download assets at runtime. Keep asset use separate from distributable code and verify the user's rights before redistributing any texture-containing build.

## Release gate
A successful compile is not sufficient. Test recipe semantics, drag/drop, duplicate ingredients, custom order, parameter automation, state restoration, mono/stereo, sample rates, stability, UI scaling and CPU use. Finally load and audition in FL Studio 26 and Cubase 13.
