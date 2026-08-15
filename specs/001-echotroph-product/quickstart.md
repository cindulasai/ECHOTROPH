# ECHOTROPH Validation Quickstart

This guide describes the intended clean workflow. Exact dependency bootstrap commands are finalized
with the first source scaffold; all dependencies are pinned and no runtime network is required.

## Prerequisites

- CMake 3.25 or newer and Ninja;
- C++20 compiler (Apple Clang/Xcode on macOS; Visual Studio 2022 Build Tools on Windows);
- pinned JUCE and Catch2 revisions resolved by the documented dependency bootstrap;
- optional pluginval and platform host validators for plug-in validation.

## Configure and test

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev --output-on-failure
```

Expected: all unit, property, integration, plug-in, and allocation tests compiled for the current
phase pass. A release build treats compiler warnings as errors for project code.

## Render the deterministic smoke corpus

```sh
build/dev/tools/echotroph_render \
  --input tests/fixtures/lyra_sustained.wav \
  --output build/evidence/weave.wav \
  --scene tests/fixtures/scenes/weave-default.ectscene \
  --seed 42 --blocks irregular --report build/evidence/weave.json
```

Expected: finite non-silent output, report with revision/configuration/latency/tail/levels/safety/CPU,
and a zero exit status. Re-render with `--blocks single,fixed,irregular`; the comparison command must
meet the declared equivalence tolerance.

## Causality and real-time gates

```sh
ctest --preset dev -R "causality|partition|allocation|feedback"
```

Expected: changing future input does not change earlier output; partitions agree; prepared process
calls allocate/lock zero times; bounded feedback remains finite.

## Build and inspect the plug-in

```sh
cmake --build --preset release --target ECHOTROPH_VST3
pluginval --strictness-level 10 --validate-in-process <path-to-ECHOTROPH.vst3>
```

On macOS also build `ECHOTROPH_AU` and run `auval` with the published codes. Expected: validator
success, correct mono/stereo layouts, state reload, automation, editor reopen, and no network access.

## Manual Lyra path

1. Connect Lyra-8 output to a correctly padded/interface input; start with interface gain low.
2. Insert ECHOTROPH on a mono or stereo track and leave the default Weave scene.
3. Raise Activity, move Living Memory toward Deep, then increase Space and Mix.
4. Confirm memory continues to refresh during a sustained passage, safety status remains legible,
   and mono sum keeps the central wet signal.
5. Repeat with each organism, save/reopen the project, and record the session in the evidence form.

This hardware session is required before publishing a “Lyra-validated” claim.

