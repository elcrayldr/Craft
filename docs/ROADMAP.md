# CRAY LDR CRAFT — Implementation checklist

## Foundation delivered in source
- [x] JUCE 8.0.6 / CMake / VST3 project scaffold
- [x] 3×3 crafting grid with ingredient drag/drop and removal
- [x] Nine-ingredient inventory
- [x] Recipe matching independent of grid position
- [x] Custom chain in row-major order
- [x] Nine initial recipe definitions
- [x] Wet / Output host parameters, host bypass and nine host slot parameters
- [x] Lock-free input/output peak meter feed to the GUI
- [x] APVTS state serialization
- [x] Atomic chain publication to audio callback
- [x] Initial DSP implementation for all nine ingredient IDs
- [x] Minecraft GUI texture discovery through the pinned submodule
- [x] Windows x64 GitHub Actions build workflow

## Still required before a usable release
- [x] Compile Windows x64 VST3 in GitHub Actions (2026-12-01; artifact uploaded)
- [ ] Verify actual Minecraft crafting-table sprite alignment and pixel scaling
- [ ] Package only permitted GUI assets with the local plugin build
- [ ] Replace prototype pitch effect with a proper pitch shifter
- [ ] Replace prototype reverb with a quality stereo reverb
- [ ] Proper chorus with interpolated modulated delay
- [ ] Per-module controls, reorder, enable/disable, add/remove
- [ ] Recipe-specific parameter maps and Instant Craft presets
- [ ] Real Play and Edit Craft screen content
- [ ] Input/output meters, bypass and output clipping protection
- [ ] Smoothed Wet and Output parameters
- [ ] Unit tests for recipes, duplicates, custom order, state and DSP
- [ ] Verify VST3 scan and playback in FL Studio 26
- [ ] Verify VST3 scan and playback in Cubase 13
