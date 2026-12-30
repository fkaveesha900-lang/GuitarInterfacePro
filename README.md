# Guitar Interface Pro — VST3 starter project

**Target:** Windows 10, REAPER, Aria Pro II STG-003 (three single coils; bridge pickup).

This is the first source-code build of the plugin, not a compiled or tested `.vst3` binary yet.

## What is included
- Input trim
- Simple downward-expansion gate
- Adjustable low-cut and high-cut filters
- Body and presence EQ
- Gentle compression
- Output trim
- Parameter saving and a compact plugin UI

The initial values are only a starting point for a bridge single-coil guitar. They are not a measured correction profile for your particular guitar or PC input.

## Build requirements
This project uses JUCE 8.0.6 and CMake. CMake fetches JUCE from its official GitHub repository during configuration, so an internet connection is needed for the first configure.

To build a Windows VST3, use a Windows C++ compiler toolchain (Visual Studio Build Tools with the C++ workload, or another supported MSVC toolchain) plus CMake. You do **not** need the full Visual Studio IDE, but the compiler toolchain is still a substantial download. A Linux build cannot produce a native Windows VST3.

## Build on Windows
Open a terminal in this folder:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target GuitarInterfacePro_VST3
```

The VST3 bundle will be under:

```text
build/GuitarInterfacePro_artefacts/Release/VST3/
```

Copy the `.vst3` bundle to:

```text
C:\Program Files\Common Files\VST3\
```

Then restart REAPER and scan for new plugins.

## Suggested REAPER chain
Audio input (your guitar's line-in) → Guitar Interface Pro → Helix Native.

Start with Input low enough that hard picking does not clip. Set the gate only high enough to reduce idle hiss; too much gate will cut note tails. Adjust Body and Presence to taste. This plugin cannot create a proper Hi-Z input or undo poor conversion/noise from the PC's line input. A real instrument input is still the proper hardware fix.


## Build without downloading the Windows compiler to your PC

The `.github/workflows/build-windows.yml` workflow lets GitHub's Windows runner compile the VST3:
1. Create a GitHub repository and upload the contents of this project.
2. Open the repository's **Actions** tab.
3. Select **Build Guitar Interface Pro (Windows VST3)** and run the workflow (or push to `main`).
4. When it finishes, download the `GuitarInterfacePro-Windows-VST3` artifact from the run summary.
5. Extract the downloaded artifact and copy the `.vst3` folder into `C:\Program Files\Common Files\VST3\`.

This avoids installing the large Visual Studio toolchain on your own PC. GitHub still needs to download JUCE during the cloud build. The workflow is included but has not yet been run; it does not mean a compiled plugin is already available.
