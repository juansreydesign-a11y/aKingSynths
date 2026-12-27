# Vintage Synth Collection

Starter repository for a JUCE/C++20 virtual synthesizer plugin.

## Current implementation status

This repository is the **Phase 1 foundation scaffold**, not the completed five-engine instrument.

Included:
- JUCE project configured with CMake.
- VST3 and Standalone targets.
- MIDI input and a simple polyphonic sine-wave test voice.
- Initial parameter state: engine selector, master gain and Dual Layer flag.
- Basic editor.
- GitHub Actions build workflow for Windows and macOS.

Not implemented yet:
- Prophet, CS-80, DX7, Juno and Jupiter DSP engines.
- Real Dual Layer audio routing.
- Modulation matrix, effects, preset browser and factory library.
- MPE and advanced MIDI expression.
- Production-grade analog circuit modeling and final GUI.

## Requirements

- Git
- CMake 3.22+
- A C++20 compiler
- Windows: Visual Studio 2022 with C++ workload
- macOS: Xcode command line tools

JUCE 8.0.6 is fetched by CMake from its upstream Git repository.

## Build locally

```bash
git clone https://github.com/YOUR-ACCOUNT/VintageSynthCollection.git
cd VintageSynthCollection
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

On macOS, use Xcode command line tools. On Windows, run from a Visual Studio Developer PowerShell or a shell with the compiler environment configured.

Build outputs are generated under `build/`.

## Build on GitHub

1. Create a new GitHub repository named `VintageSynthCollection`.
2. Upload the contents of this folder to the repository root.
3. Commit to `main`.
4. Open the **Actions** tab.
5. The workflow builds Windows and macOS artifacts.
6. Download the artifacts from the completed workflow run.

The workflow is a CI build, not a signed/notarized installer.

## Important development notes

- Do not claim a synth engine is implemented merely because it appears in the selector.
- Keep parameter IDs stable after projects begin using the plugin.
- Never allocate memory, perform disk I/O or block in the audio callback.
- Validate CPU use and audio behavior before increasing voice limits.
- Review JUCE and third-party dependency licenses before distribution.
