# R2R Auto Punch Compressor

Professional JUCE-based Windows x64 VST3 / Standalone compressor project focused on preserving transient impact while controlling dynamics.

## Live metering and waveform
- **Post-process waveform scope:** 512-bin scrolling display. Each bin captures the minimum and maximum signal level across an 8-sample window, so short transients are represented by a peak envelope rather than a single sampled point.
- **Input / Output sample-peak meters:** measured directly from the audio samples.
- **Input / Output true-peak meters:** 4x oversampled FIR interpolation (JUCE polyphase half-band oversampling) estimates inter-sample peaks independently before and after processing. True-peak markers and TP dBFS readings are shown alongside sample peak and RMS.
- **Input / Output RMS meters:** calculated from block mean-square energy and smoothed with attack/release ballistics.
- **Gain-reduction meter:** reports the maximum calculated gain reduction within the current audio block.
- **Meter display:** live 30 Hz UI refresh; audio-thread values are exchanged through atomics.

## Controls
- Auto Amount — compression intensity.
- Kick Punch — transient emphasis blend.
- Release Speed — detector timing.
- Mix — dry/wet blend.
- Output — output trim.
- Ceiling — soft saturation ceiling.

## Build on Windows
Requirements: Visual Studio 2022 (Desktop C++), CMake 3.22+, Git. First configure downloads JUCE 8.0.6.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target R2RAutoPunchCompressor_VST3
```

VST3 output is normally under `build/R2RAutoPunchCompressor_artefacts/Release/VST3/`.

## Engineering status
True-peak metering uses 4x oversampled FIR interpolation to estimate inter-sample peaks; it is an estimate, not a guarantee of a standards-certified BS.1770 measurement. The project still needs a successful Windows build and DAW validation. The processor remains a broadband compressor; it does not yet provide independent kick/bass band separation or an external sidechain input. The project has not yet been compiled or validated in a DAW. Test with conservative settings and compare bypass at matched loudness before production use.

## Product
R2R Audio · Dark / cyan / neon-red interface · VST3 + Standalone · Windows x64
