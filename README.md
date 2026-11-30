# R2R Auto Punch Compressor

A JUCE-based Windows VST3/Standalone compressor starter project focused on automatic level control while retaining transient impact.

## Current controls
- **Auto Amount** — controls compression intensity.
- **Kick Punch** — blends transient-preserving behavior to help retain attack.
- **Release Speed** — adjusts detector attack/release timing.
- **Mix** — dry/wet parallel blend.
- **Output** — output trim.
- **Ceiling** — simple sample-peak output limit.
- **Gain Reduction** — live reduction readout.

## Build on Windows
Requirements:
- Visual Studio 2022 with Desktop development with C++
- CMake 3.22+
- Git
- Internet access on first configure (CMake fetches JUCE 8.0.6)

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target R2RAutoPunchCompressor_VST3
```

The VST3 output is normally placed under:
`build/R2RAutoPunchCompressor_artefacts/Release/VST3/`

## Important engineering note
This is the first functional DSP/UI foundation, not a mastered or independently validated release build. Test it at conservative settings and compare bypass/loudness-matched playback. The current processor is a broadband compressor with transient emphasis; it does **not** isolate the kick from bass and does not include an external sidechain input yet. A dedicated low-frequency/kick detector and external sidechain routing are planned follow-up features.

## Project identity
- Product: R2R Auto Punch Compressor
- Vendor: R2R Audio
- Format: VST3 + Standalone
- Target: Windows x64
- UI: dark / cyan / neon red
