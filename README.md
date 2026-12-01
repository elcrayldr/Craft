# CRAY LDR CRAFT

A Windows x64 VST3 audio-effects crafting workstation built with JUCE 8.0.6, C++17 and CMake.

## Interface and interaction

The primary interface uses the original Minecraft Java Edition crafting-table GUI frame and original vanilla item sprites. The selected textures are embedded in the plugin source so the interface does not depend on a separate assets folder at runtime. The optional Resources/MinecraftAssets submodule remains available for local asset inspection.

- 3×3 crafting grid with drag/drop, replacement, swap and click-to-remove.
- Nine original Minecraft item sprites represent the effect ingredients.
- Any grid position is accepted; duplicate ingredients are retained.
- Two-item recipes are recognized regardless of position or order.
- Unmatched combinations become a row-major custom effect chain.
- Craft applies a starting parameter map for the detected recipe.
- Edit Craft exposes per-slot Amount, Rate, Tone, Feedback, Mix and Enable controls.
- Move Left / Move Right reorders a module while carrying its parameter values.
- Play mode keeps the chain active for audio processing.
- Global Wet, Output and Bypass controls; input/output peak readouts.
- All controls are APVTS parameters and are serialized with the DAW project.

## Ingredients and initial recipes

| Ingredient | DSP role |
|---|---|
| Pitch | Granular dual-head pitch shifting, ±12 semitones |
| Filter | Variable low-pass |
| Reverb | Four-comb stereo reverb with diffusion |
| Delay | Interpolated delay, filtered feedback and adjustable time |
| Chorus | Interpolated modulated delay |
| Distortion | Driven waveshaping |
| Saturation | Soft-knee nonlinear saturation |
| Noise | Filtered noise layer |
| Compressor | Envelope-based dynamics compression |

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

## Audio implementation status

The current DSP is a functional first-pass implementation, not a commercially signed-off emulation suite. It includes sample-rate-aware processing, per-slot state, smoothed module controls, smoothed global Wet/Output/Bypass, a sample-peak safety limiter, finite-value protection and mono/stereo operation. It does not currently provide host-tempo-synced delay, oversampled true-peak limiting, or measured commercial-grade performance claims. The pitch algorithm is a granular effect and may exhibit artifacts at extreme intervals.

## Original Minecraft assets

Embedded GUI and item texture payloads were sourced from the PixiGeko/Minecraft-default-assets snapshot at commit 159720f848e04efb7cead0b5040e027624ae3f08. That repository identifies itself as unofficial and not endorsed by Mojang. Minecraft names, assets and trademarks remain subject to their respective rights holders. The optional submodule is pinned to the same snapshot.

## Build and tests

Requirements: Windows 10/11 x64, Visual Studio 2022 C++ workload, CMake 3.22+, Git and internet access for JUCE 8.0.6 FetchContent.

    git clone https://github.com/elcrayldr/Craft.git
    cd Craft
    cmake -S . -B build -A x64 -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release --target CrayLdrCraft_VST3 CrayLdrCraftTests
    ctest --test-dir build -C Release --output-on-failure

GitHub Actions runs the Windows x64 VST3 build and recipe logic tests. A successful CI build is not a substitute for installing and auditioning the plugin in FL Studio 26 and Cubase 13.
