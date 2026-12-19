# SPONGE VOX VST3 — starter project

Bright cartoon-style vocal processing plugin for FL Studio on Windows 11.

## Build
1. Install Visual Studio 2022 with **Desktop development with C++** and CMake tools.
2. Download JUCE 7 or JUCE 8 from https://juce.com/get-juce/ and extract the folder as `JUCE` beside this CMakeLists.txt.
3. Open this folder in Visual Studio (Open a local folder) or run:
   `cmake -B build -S . -DCMAKE_BUILD_TYPE=Release`
   `cmake --build build --config Release`
4. The VST3 is produced in `build/SpongeVox_artefacts/Release/VST3/`.
5. In FL Studio: Options → Manage plugins → add the VST3 folder / rescan.

## Current prototype
- VST3 processor and parameter state save/restore.
- Bright aqua/yellow cartoon-inspired studio panel.
- Five selectable starter profiles: ONDA, MELO, BENZ, WHITE, TRAPPA.
- Input/output, low cut, compression, saturation, blend, and UI controls.
- Pitch/tune, space, delay and width controls are currently interface/preset placeholders, not fully implemented DSP.

## Important
The profiles are original processing starting points, not voice clones and not exact artist recreations. Replace JUCE folder with an official JUCE checkout before building. This is source code, not a compiled/installer-ready plugin.


See `INSTALL_WINDOWS.md` for the GitHub Actions build and FL Studio installation steps. The latest processor implements low-cut, compression, saturation, delay and reverb; pitch correction and stereo width remain planned modules.
