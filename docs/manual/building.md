# Build and install ECHOTROPH

## What is available now

The verified 0.1.0 artifact is a macOS arm64 VST3 development build. It is ad-hoc signed for local
testing, not Developer ID signed or notarized. Windows VST3 and macOS AUv2 are specification targets
but are not produced by the current CMake target.

## Prerequisites

- macOS with Apple Command Line Tools
- CMake 3.25 or newer
- Ninja
- Git and an internet connection for the first dependency fetch

JUCE and Catch2 are fetched at the exact revisions recorded in `cmake/Dependencies.cmake`.

## Build and test

From the repository root:

```sh
cmake --preset release
cmake --build --preset release --parallel 2
ctest --preset release --output-on-failure
cmake --build build/release --target echotroph_package_vst3
```

The resulting plug-in is:

```text
build/release/src/ECHOTROPH_artefacts/Release/VST3/ECHOTROPH.vst3
```

The packaging target creates `build/release/dist/ECHOTROPH-0.1.0-macOS-arm64-VST3.zip`.

The undefined-behavior suite is:

```sh
cmake --preset dev-sanitize
cmake --build --preset dev-sanitize --parallel 2
ctest --preset dev-sanitize --output-on-failure
```

`dev-address` preserves the combined AddressSanitizer/UndefinedBehaviorSanitizer configuration.
Apple's AddressSanitizer runtime hangs during its own allocator initialization on the macOS 26.5.1
Command Line Tools environment used for this build, before ECHOTROPH code runs. UBSan is therefore
the completed local sanitizer gate; ASan still needs a compatible CI runner.

## Install in a DAW

1. Copy `ECHOTROPH.vst3` into `~/Library/Audio/Plug-Ins/VST3/`.
2. Restart the DAW or rescan VST3 plug-ins.
3. Insert ECHOTROPH on a mono or stereo audio track.

The current bundle is arm64-only. An Intel or universal macOS host will not load it.

## Connect a Lyra-8 safely

Route the Lyra-8 through an audio interface input, create a mono or stereo audio track, and insert
ECHOTROPH. Start with interface gain conservative, ECHOTROPH Input at its centre value, Mix near
50%, Regen below 40%, and the default Weave organism. Raise interface gain only after checking the
track meter. ECHOTROPH removes persistent DC, sanitizes invalid samples, maintains a protected mono
mid, and applies a final safety gain stage, but it cannot undo analog clipping before the interface.

Memory moves from recent to deep material. Temper moves from stable to more varied selection.
Activity changes event density, Form changes organism structure, Time changes the process scale,
Regen controls return energy, Space changes stereo extent, and Mix is equal-power dry/wet. Hold
freezes the useful memory selected at the current Memory/Temper position.
Hold copies up to 250 ms of that selection into prepared, bounded storage and loops it with a short
seam blend, so the held material remains audible after the 32-second rolling tape overwrites its
original location.

## Offline verification render

```sh
build/release/tools/echotroph_make_fixtures /tmp/echotroph-input.wav
build/release/tools/echotroph_render \
  --input /tmp/echotroph-input.wav \
  --output /tmp/echotroph-weave.wav \
  --organism weave \
  --report /tmp/echotroph-weave.json
```

Valid organism names are `weave`, `murmur`, `graft`, `tide`, and `bloom`.
