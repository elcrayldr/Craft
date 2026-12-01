# CRAY LDR CRAFT

A Windows x64 VST3 audio-effects crafting workstation built with JUCE 8.0.6, C++17 and CMake.

## Current implementation status

**Windows x64 VST3 CI build passed on 2026-12-01. Not yet validated in FL Studio or Cubase.** The repository now contains:
- JUCE/CMake VST3 project configuration and a Windows GitHub Actions build workflow.
- A large 3×3 crafting-table UI concept with nine ingredient tiles, drag-to-slot placement and click-to-remove.
- Recipe matching independent of slot position, duplicate ingredient support and row-major custom chains.
- Nine initial recipes and nine ingredient IDs.
- Wet/Output, host-automatable bypass, live input/output peak readings and nine grid-slot host parameters, APVTS state save/restore.
- An initial allocation-free DSP prototype for all nine ingredient types, with atomic chain updates and 10 ms Wet/Output smoothing.
- A local texture loader targeting the original Minecraft crafting-table GUI texture in the pinned asset submodule.

The DSP algorithms are **prototypes**, not finished commercial-grade effects. Pitch shifting, reverb, chorus, per-module controls, recipe-specific preset tuning and full Play/Edit Craft screens still need engineering and listening tests. A successful CI build will not prove correct behaviour in FL Studio or Cubase.

## Main interaction

The crafting table is the primary interface. Drag Pitch, Filter, Reverb, Delay, Chorus, Distortion, Saturation, Noise or Compressor from the inventory into any of the nine cells. Drop position does not affect recipe recognition. Duplicate ingredients are allowed. Removing a cell updates the chain. Unmatched combinations become a custom chain in row-major order.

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

## Minecraft resources

The repository links the community-maintained Minecraft default-assets snapshot as a Git submodule at Resources/MinecraftAssets, pinned to commit 159720f848e04efb7cead0b5040e027624ae3f08. The GUI loader looks for assets/minecraft/textures/gui/container/crafting_table.png. Clone with:

```powershell
git clone --recurse-submodules https://github.com/elcrayldr/Craft.git
```

The submodule pointer is not a copy of the assets into this repository. Do not redistribute textures or a texture-containing binary unless the relevant permissions allow it. The external asset repository states that it is not official or endorsed by Mojang.

## Build

Requirements: Windows 10/11 x64, Visual Studio 2022 C++ workload, CMake 3.22+, Git with submodule support, internet access for the JUCE 8.0.6 FetchContent checkout.

```powershell
git clone --recurse-submodules https://github.com/elcrayldr/Craft.git
cd Craft
cmake -S . -B build -A x64 -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target CrayLdrCraft_VST3
```

## Validation gate

Before release, validate the UI and asset alignment, all DSP modules, recipe behaviour, duplicate ingredients, custom order, host automation, state restoration, mono/stereo, 44.1–192 kHz, stability, CPU use and actual loading/playback in FL Studio 26 and Cubase 13. See docs/PRODUCT_SPEC.md, docs/ROADMAP.md and docs/TEST_PLAN.md.
