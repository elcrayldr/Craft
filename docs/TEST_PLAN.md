# CRAY LDR CRAFT — Verification plan

## Automated tests
The CrayLdrCraftTests target verifies all nine two-item recipes in both ingredient orders, duplicates, empty grids and row-major custom-chain ordering. GitHub Actions builds this target and runs it with CTest.

## Manual GUI tests
1. Confirm the embedded original crafting-table frame and all nine embedded item sprites render without an external assets folder.
2. Launch at 1100×760 and minimum 820×620.
3. Drag every inventory item to all grid positions.
4. Replace and swap occupied slots; remove an item by clicking its slot.
5. Confirm recipe matching ignores slot position and order.
6. Confirm Edit Craft controls follow the selected slot.
7. Change module parameters, disable a module, reorder modules and verify the settings move with the module.
8. Confirm controls remain visible and usable at minimum and maximum editor sizes.

## Audio tests
1. Test each ingredient alone with sine, pink noise, transient percussion, bass and vocal material.
2. Test all nine recipes and custom chains, including repeated ingredients.
3. Verify Wet at 0%, 50% and 100%, Output range, bypass ramp and peak protection.
4. Test silence, full-scale impulses, clipped input, long playback and finite output.
5. Test mono/stereo at 44.1, 48, 88.2, 96, 176.4 and 192 kHz.
6. Measure CPU, modulation artifacts, reverb decay, delay timing, pitch stability and limiter behaviour.

## Host integration
1. Scan and instantiate the VST3 in FL Studio 26 and Cubase 13.
2. Automate Wet, Output, Bypass and all module controls.
3. Save, close and reopen projects; confirm slot layout, parameters and sound restore.
4. Duplicate plugin instances and confirm independent state.
5. Test undo, removal, plugin reload and long sessions.

## Release gate
A successful Windows CI build and recipe tests are necessary but not sufficient. Do not market the DSP as commercial-grade until it has been auditioned and measured in the named DAWs on representative material.
