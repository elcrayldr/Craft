# CRAY LDR CRAFT — Verification plan

This document is the acceptance checklist for the first usable beta. Do not mark a test passed from source inspection alone; record the build, host, sample rate and result.

## Crafting logic
1. Place Delay and Reverb in each of the 36 possible ordered slot pairs. All must resolve to Echo Chamber.
2. Repeat for the other eight two-ingredient recipes.
3. Confirm ingredient order and cell position do not alter a two-item recipe.
4. Place two identical ingredients. Confirm duplicates are retained and unmatched combinations become custom chains.
5. Fill 3–9 cells with mixed ingredients. Confirm custom chain order follows row-major order.
6. Remove one ingredient and confirm the recipe/chain updates.
7. Empty all nine cells. Confirm the plugin is true dry bypass of the chain.

## GUI
1. Launch at 1100×760 and minimum 820×620.
2. Confirm original crafting-table texture is loaded from Resources/MinecraftAssets when the submodule is initialized.
3. Confirm pixel art is not bilinearly blurred.
4. Drag each of the nine inventory ingredients into every grid row/column.
5. Drag from inventory to a filled slot and confirm replacement.
6. Click an occupied slot to remove its ingredient.
7. Confirm result name, clear action, bypass switch and Wet/Output controls remain visible at every supported size.
8. Confirm the editor does not intercept host keyboard shortcuts or DAW transport.

## Audio
1. Test each ingredient alone with sine, pink noise, transient percussion, bass and vocal material.
2. Confirm the effect is audible and changes the expected property; do not treat an algorithmic placeholder as a finished effect.
3. Test all nine recipes and custom chains, including repeated modules.
4. Compare Wet at 0%, 50% and 100%; verify Output gain in dB.
5. Toggle bypass during playback and confirm click-free transition behaviour.
6. Confirm finite output with silence, full-scale impulses and long playback.
7. Test mono and stereo at 44.1, 48, 88.2, 96, 176.4 and 192 kHz.
8. Measure CPU and latency; report any latency to the host.

## Host integration
1. Scan and instantiate the VST3 in FL Studio 26.
2. Scan and instantiate the VST3 in Cubase 13.
3. Automate Wet, Output and Bypass.
4. Save project, close DAW, reopen project and confirm identical slot layout and sound.
5. Duplicate plugin instances and confirm independent state.
6. Test plugin removal, undo and project reload.

## Release criteria
A Windows CI build must pass, all crafting logic tests must pass, and the plugin must be auditioned in both named DAWs. DSP must be upgraded from prototype quality before any commercial release.
