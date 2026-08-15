# Research 04 — Platform, Host, Build, and Validation Baseline

**Verified:** 2026-08-15

## 1. Framework and language

- Pin JUCE **8.0.13**, the latest stable release found during this review, rather than a floating
  branch. The [official release](https://github.com/juce-framework/JUCE/releases) includes 2026 UI
  painting and Windows rendering improvements.
- Use JUCE under AGPLv3; its [official license](https://github.com/juce-framework/JUCE/blob/master/LICENSE.md)
  confirms dual AGPLv3/commercial licensing and enumerates bundled third-party dependencies.
- C++20 and CMake 3.25+ remain appropriate. FetchContent revisions require full commit/tag pins;
  release builds must not require network after dependencies are populated.
- Pure DSP, organisms, memory, and render tools must compile without JUCE. The plug-in/UI adapter
  may use JUCE audio processor, parameter, accessibility, text, and graphics facilities.

## 2. Formats and hosts

Version 1 ships 64-bit VST3 on Windows/macOS and AUv2 on macOS. The
[Ableton format guide](https://help.ableton.com/hc/en-us/articles/5937501570460-Supported-Plug-in-Formats)
confirms VST3 support since Live 10.1 and AUv2 support on macOS. VST2 remains excluded; AAX, CLAP,
LV2, AUv3, Linux packages, and mobile are later decisions.

Primary manual hosts:

- Ableton Live 12 Lite/Standard on macOS and Windows;
- Reaper current stable on both platforms;
- GarageBand/Logic AU validation on macOS;
- FL Studio current demo/stable on Windows.

## 3. Processing contract

- Sample rates: 44.1, 48, 88.2, 96, and 192 kHz.
- Host block contract: 0 and 1-8192 samples; size may change without prepare.
- Layouts: mono-in/mono-out, mono-in/stereo-out, stereo-in/stereo-out where host permits.
- Host transport can be absent, stopped, jumping, looping, negative in preroll, or tempo-ramped.
- Automation points supplied inside a block are consumed at their sample offsets.
- Offline bounce may use different block slicing and faster-than-real-time execution.
- Reported latency and tail are measured per quality mode; no universal zero-latency claim.

## 4. Validation layers

1. Unit/property/metamorphic tests for DSP contracts.
2. Thread-local allocation and lock guards around the actual render callback.
3. Address/undefined/thread sanitizers in supported non-real-time test configurations.
4. Offline block-sequence matrix: 1, fixed powers, primes, maximum, and irregular sequences.
5. Parameter/state/transport fuzzing including editor lifetime and bus changes.
6. [pluginval](https://github.com/Tracktion/pluginval) at strictness 10; the project documents that
   high levels include parameter fuzz and repeated state restoration.
7. `auval` for AUv2.
8. Manual host sessions and two-hour feedback/automation soak.
9. Accessibility audit with VoiceOver, Narrator, keyboard-only input, contrast, scaling, and motion.
10. Real Lyra-8 corpus rendering and gain-matched listening notes.

Plugin validation complements but does not replace direct allocation/safety tests.

## 5. UI/host correctness

Steinberg's [parameter and automation documentation](https://steinbergmedia.github.io/vst3_dev_portal/pages/Technical%2BDocumentation/Parameters%2BAutomation/Index.html)
requires stable normalized/plain conversion and warns that adding choices can invalidate stored
normalized automation. Published discrete choices and IDs are therefore append-only.

The VST3 [content scaling interface](https://steinbergmedia.github.io/vst3_dev_portal/pages/Technical%2BDocumentation/Change%2BHistory/3.6.6/IPlugViewContentScaleSupport.html)
allows scale changes while an editor is attached. Resizing/scaling tests must move the editor
between displays and create/destroy it during playback.

## 6. macOS baseline

- Universal arm64/x86_64 plug-in bundles.
- The minimum deployment target will be selected from the overlap of pinned JUCE 8.0.13 and the
  declared host matrix during the packaging slice; legacy 10.15 is not retained without proof.
- Release distribution requires codesigned plug-ins, signed installer, notarization, stapling,
  `auval`, pluginval, and a clean-user/VM install. AGPL source and notices ship beside binaries.

## 7. Windows baseline

- MSVC 2022 x64, Windows 10 version 1607 or later consistent with JUCE 8.0.13.
- VST3 installs to `C:\Program Files\Common Files\VST3\`.
- Inno Setup may package the release, but the build also publishes a portable archive and source.
- An unsigned development installer is acceptable; a public binary must describe SmartScreen
  behavior honestly. Signing remains optional for a noncommercial open-source release.

## 8. CI and reproducibility

- Pinned macOS and Windows runner images, with scheduled forward-compatibility jobs.
- Dependency cache keys include URL, revision, and checksum/lock data.
- CI builds Debug tests, sanitizer-capable targets, and Release plug-ins.
- Golden audio remains small and generated/licensed; large real Lyra files may be downloaded from a
  separately documented test-data release with checksum and recording consent.
- Release artifacts include checksums, SBOM/provenance report, notices, source archive, and exact
  build metadata.
