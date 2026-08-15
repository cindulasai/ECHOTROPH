# ECHOTROPH Performance, Interface, and Release Implementation Plan

> **For Codex:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task.

**Goal:** Complete Root, Trace, scenes/automation/state, the accessible production interface, and
reproducible macOS/Windows release proof around the validated five-organism engine.

**Architecture:** Root/Trace use prepared fixed audio/event storage; file and simplification work is
off-thread. One descriptor table connects DSP, host, UI, state, and accessibility. Release artifacts
are generated from exact source and cannot outrun validator, hardware, usability, or license evidence.

**Tech Stack:** C++20 engine, JUCE 8.0.13 UI/plug-in/file adapters, Catch2, CMake/CPack plus platform
packaging/signing tools, pluginval, auval, VoiceOver, Narrator.

---

## Task 1: Root audio loop

**Files:** `tests/unit/RootLoopTests.cpp`, `tests/integration/RootAssetTests.cpp`,
`src/performance/RootLoop.cpp`, `src/performance/RootAsset.cpp`.

Test disclosed memory cost for 60/120/300 s, prepared allocation failure, state transitions,
pre/post routing, seamless record/play/overdub, one undo, erase, reverse, 0.5/1/2 speed, free/quantized
start, tempo absence/jumps, WAV/hash references, missing media, and callback allocation. Implement
fixed main/undo buffers and off-thread asset I/O; never embed large audio without explicit policy.

## Task 2: Trace gesture loop

**Files:** `tests/unit/TraceTests.cpp`, `src/performance/Trace.cpp`,
`src/engine/ParameterTimeline.cpp`.

Test eligible controls, 60 s/capacity bounds, timestamp order, overflow status, interpolation,
off-thread simplification error, record/play/loop/clear, 0–200% depth, host-base + Trace composition,
clamping, state round trip, and block partitions. Implement fixed capture/playback and explicit
visual contribution; exclude routing, commands, and safety choices.

## Task 3: Scenes, A/B, state migration, automation, and MIDI

**Files:** `tests/unit/SceneTests.cpp`, `tests/unit/SnapshotMorphTests.cpp`,
`tests/integration/StateMigrationTests.cpp`, `tests/plugin/AutomationHostTests.cpp`,
`src/engine/SceneRepository.cpp`, `src/engine/SnapshotMorph.cpp`,
`src/engine/StateMigration.cpp`, `src/plugin/HostTimeline.cpp`, `src/plugin/MidiMapping.cpp`.

Test original factory provenance, search/tags/import/export, corrupt/newer content, semantic A/B
morph, discrete switches, migrations/unknown fields, Root/Trace restore, sample-offset automation,
tempo ramps/loops/jumps, offline parity, MIDI gesture protocol, and append-only IDs. Implement file
work outside audio, pure migration functions, and one descriptor-driven automation path.

## Task 4: Complete interface and accessibility

**Files:** `tests/plugin/AccessibilityModelTests.cpp`, `tests/plugin/UiLayoutTests.cpp`,
`src/ui/Theme.cpp`, `src/ui/Layout.cpp`, `src/ui/AccessibleControls.cpp`,
`src/ui/PluginEditor.cpp`, `src/ui/PerformanceStrip.cpp`, `src/ui/SceneBrowser.cpp`,
`src/ui/AccessibilitySettings.cpp`.

Test semantic parity, focus order, every keyboard action, screen-reader role/value, announcement
priority, 36 px targets, 75/100/150/200% layouts, contrast, non-color states, Reduced Motion, editor
stress/overflow, and snapshot consistency. Implement the living-memory focal surface, macro deck,
organisms/traits, Root/Trace, scenes/A/B, meters/safety, inspector/settings, and native-vector theme.
Run canonical VoiceOver and Narrator scripts before visual-polish tuning.

## Task 5: Usability and audio iteration

**Files:** `docs/evidence/usability-report.md`, `docs/evidence/organism-review.md`,
`docs/evidence/lyra-session-report.md`, `tests/listening/release-manifest.yml`.

Run 10 first-time users on the 60-second transformation and three-minute scene tasks. Run blinded
gain-matched organism identification. Run a documented real Lyra-8 session over the declared corpus
and level conditions. For every failure, state a hypothesis, add an objective/interaction regression
where possible, adjust one variable, and repeat. Do not convert targets into claims early.

## Task 6: Reproducibility, provenance, and SBOM

**Files:** `tests/integration/ProvenanceTests.cmake`, `cmake/BootstrapDependencies.cmake`,
`cmake/GenerateSbom.cmake`, `cmake/PackageSource.cmake`, `CONTRIBUTING.md`,
`docs/manual/building.md`, `THIRD_PARTY_NOTICES.md`.

Automate completeness checks for every included external file, pinned revision/checksum, license,
modification, notice, corresponding-source obligation, and absence of runtime network endpoints.
Prove a network-free build from the
documented source cache on clean macOS/Windows images. Generate SPDX SBOM, exact source manifest,
checksums, and build/test instructions beside every binary.

## Task 7: Platform packages and validation

**Files:** `packaging/macos/`, `packaging/windows/`, `.github/workflows/release-macos.yml`,
`.github/workflows/release-windows.yml`, `docs/evidence/host-matrix.md`.

Implement universal macOS VST3/AUv2 component package and Windows x64 VST3 installer according to
Specs 03/04. Keep signing optional for public source builds and required for labeled releases. Run
pluginval strictness 10, auval, Ableton/Logic/Reaper plus one additional host, automation/state/offline
bounce/layout/editor/accessibility scenarios, clean install/upgrade/repair/uninstall, signature and
checksum inspection. Any failure blocks the package.

## Task 8: Release audit

**Files:** `docs/evidence/fuzz-report.md`, `docs/evidence/soak-report.md`,
`docs/evidence/release-audit.md`, `docs/evidence/release-summary.md`, `CHANGELOG.md`,
`docs/manual/index.md`.

Run sanitizers, state/parameter/input fuzz, two-hour maximum automation/feedback/editor soaks, CPU
and memory measurement, accessibility scripts, host matrix, real Lyra, usability, listening,
provenance, clean-room/prohibited-source/trade-dress, and exact-source checks. Audit every public
claim against a passing artifact. Publish
actual limits and known weaknesses; withhold any unsupported “best,” “replacement,” “zero latency,”
or “Lyra-validated” wording.
