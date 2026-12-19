# SPONGE PUNCH — revised GUI source

This source revision updates the JUCE editor toward the approved Sponge Punch reference:
- dark charcoal studio surface with muted pink accents and patch-cable styling;
- six default pedals in the main signal chain;
- a right-side voice calibration / input monitor panel;
- a visible 17-effect pedal library grid;
- artist profile selector and existing processor controls retained.

The `createEditor()` implementation is now present in `PluginProcessor.cpp` to resolve the reported LNK2001 symbol.

## Important implementation status
This is a JUCE source package, not a prebuilt Windows VST3 binary. The GUI library grid is currently a visual catalog; full drag-from-library-to-chain interactions, 20-second calibration capture, and dedicated DSP for every listed effect are not implemented in this revision. Build and validate with the repository's Windows GitHub Actions workflow before installing in FL Studio.
