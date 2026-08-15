# Tasks: ECHOTROPH Living-Memory Audio Effect

**Input:** [`spec.md`](spec.md), [`plan.md`](plan.md), [`research.md`](research.md),
[`data-model.md`](data-model.md), and [`contracts/`](contracts/)  
**Method:** mandatory red–green–refactor; test tasks precede their production tasks  
**MVP:** Phases 1–3 deliver a playable Weave VST3 vertical instrument

## Phase 1 — Reproducible project setup

- [x] T001 Create AGPL-3.0-or-later license and source-distribution policy in `LICENSE` and `docs/legal/source-distribution.md`
- [x] T002 Create pinned dependency/provenance records for JUCE and Catch2 in `cmake/Dependencies.cmake` and `THIRD_PARTY_NOTICES.md` (OE-002, SC-010)
- [x] T003 Create C++20 project options, warnings, sanitizer, and deterministic floating-point helpers in `CMakeLists.txt` and `cmake/ProjectOptions.cmake`
- [x] T004 Create developer/release CMake presets for macOS and Windows in `CMakePresets.json`
- [x] T005 Create layered source and test target skeletons in `src/CMakeLists.txt`, `tools/CMakeLists.txt`, and `tests/CMakeLists.txt`
- [ ] T006 [P] Create CI configuration for macOS/Windows clean builds and tests in `.github/workflows/build-test.yml` (SC-009)
- [x] T007 [P] Create provenance record schema and reviewer template in `docs/provenance/README.md` and `docs/provenance/record-template.yml` (OE-002)
- [x] T008 [P] Create evidence record schema and listening/hardware session templates in `docs/evidence/README.md`, `docs/evidence/listening-template.md`, and `docs/evidence/lyra-session-template.md` (OE-003)
- [x] T009 [P] Create deterministic analytic fixture generator tests in `tests/unit/FixtureGeneratorTests.cpp` (AA-001)
- [x] T010 Implement deterministic WAV fixture generator in `tools/fixtures/FixtureGenerator.cpp` and document generated fixture licenses in `tests/fixtures/README.md`

## Phase 2 — Blocking real-time foundation

- [x] T011 [P] Add failing unit tests for strong units, finite conversion, and range mappings in `tests/unit/UnitsTests.cpp` (FR-024)
- [ ] T012 [P] Add failing unit/property tests for fixed vectors, rings, SPSC overflow, and no heap fallback in `tests/unit/FixedContainersTests.cpp` and `tests/property/QueuePropertyTests.cpp`
- [ ] T013 [P] Add failing numeric tests for smoothing, equal-power windows, sinc delay accuracy, and denormal handling in `tests/unit/DspMathTests.cpp`
- [x] T014 Implement strong audio units and finite/range utilities in `src/core/Units.h` and `src/core/Finite.h`
- [x] T015 Implement fixed containers and bounded SPSC bridge in `src/core/FixedVector.h`, `src/core/RingBuffer.h`, and `src/core/SpscQueue.h`
- [ ] T016 Implement smoothing, window, interpolation, and filter primitives in `src/core/Smoother.h`, `src/core/Windows.h`, `src/core/FractionalDelay.h`, and `src/core/Filters.h`
- [x] T017 [P] Add failing keyed-random and absolute-time modulation tests in `tests/unit/KeyedRandomTests.cpp` (AA-005)
- [x] T018 Implement stateless keyed mixing and spline lattice noise in `src/core/KeyedRandom.h` and `src/core/LatticeNoise.h`
- [ ] T019 [P] Add failing parameter descriptor, mapping, sample-offset order, smoothing, and coalescing tests in `tests/unit/ParameterTimelineTests.cpp` (FR-015, AA-005)
- [ ] T020 Implement the single-source descriptor table and bounded parameter timeline in `src/engine/ParameterDescriptor.h`, `src/engine/Parameters.cpp`, and `src/engine/ParameterTimeline.cpp`
- [ ] T021 [P] Add failing audio-thread allocation/lock interception tests in `tests/allocation/RealtimeGuardTests.cpp` (SC-005)
- [ ] T022 Implement test-only allocation/lock guards and callback scope assertions in `tests/allocation/RealtimeGuard.cpp` and `src/core/RealtimeContract.h`
- [ ] T023 [P] Add failing versioned envelope parse, CRC, corrupt-size, unknown-field, and round-trip tests in `tests/unit/StateEnvelopeTests.cpp` (FR-016, FR-024)
- [ ] T024 Implement bounded state envelope parsing/serialization and pending-state validation in `src/engine/StateEnvelope.cpp` and `src/engine/ProjectState.cpp`
- [ ] T025 Create the shared test partition/corpus/report helpers in `tests/support/AudioTestHarness.cpp`, `tests/support/Partitions.h`, and `tests/support/Measurements.cpp`

## Phase 3 — User Story 1: Immediate Lyra transformation (P1, MVP)

**Goal:** A sustained mono Lyra-like source becomes an intentional safe stereo Weave texture from
the default surface within 60 seconds.

**Independent test:** Render the sustained fixture through the default Weave path and load the VST3;
the result is non-silent/finite, preserves protected mid in mono, remains active without attacks,
restores state, and meets the callback contract.

- [ ] T026 [P] [US1] Add failing input conditioning, DC, non-finite, trim, and abrupt-level tests in `tests/unit/InputConditionerTests.cpp` (FR-001, FR-024)
- [ ] T027 [P] [US1] Add failing protected-mid, correlation, feedback bound, limiter transparency, and two-hour-shortform soak tests in `tests/unit/OutputSafetyTests.cpp` and `tests/property/SafetyPropertyTests.cpp` (FR-010, SC-005)
- [x] T028 [US1] Implement input conditioning and finite telemetry in `src/engine/InputConditioner.cpp`
- [ ] T029 [US1] Implement mono-safe stereo composer, return controller, and output safety in `src/engine/StereoSafety.cpp` and `src/engine/GlobalChain.cpp`
- [ ] T030 [P] [US1] Add failing Weave seam, loop length, ratio, strand energy, coupling, pin, and transition tests in `tests/unit/WeaveTests.cpp` (FR-005, AA-001)
- [ ] T031 [US1] Implement the bounded Weave strand pool and phase-coupling process in `src/organisms/Weave.cpp` and `src/organisms/Weave.h`
- [ ] T032 [P] [US1] Add failing engine causality, partition, zero/changing block, layout, seed, and editor-independence tests in `tests/property/EngineRenderPropertyTests.cpp` (FR-001, FR-023, AA-005, SC-004)
- [ ] T033 [US1] Implement per-sample causal routing, events, Weave dispatch, and global chain in `src/engine/EchotrophEngine.cpp` and `src/engine/EchotrophEngine.h`
- [ ] T034 [P] [US1] Add failing offline render argument, engine parity, report, and failure-path tests in `tests/integration/RendererTests.cpp` (OE-003)
- [ ] T035 [US1] Implement `echotroph_render` WAV/AIFF processing and JSON evidence report in `tools/render/main.cpp` and `tools/render/RenderReport.cpp`
- [ ] T036 [US1] Implement the JUCE VST3/AUv2 processor adapter, layouts, APVTS bridge, state, latency/tail, and initial validator smoke in `src/plugin/PluginProcessor.cpp`, `src/plugin/PluginEntry.cpp`, and `tests/plugin/ProcessorTests.cpp` (FR-015, FR-016, SC-006)

## Phase 4 — User Story 2: Perform the living memory (P1)

**Goal:** Useful memories of attacks, drift, and continuity are visible, selectable, pinnable, and
deterministic; the central X/Y surface audibly controls recent/deep and stable/feral behavior.

**Independent test:** Three contrasting source sections create corresponding nodes; sustained input
keeps refreshing; pin/change/release is click-free and repeated partitions select the same anchors.

- [ ] T037 [P] [US2] Add failing causal tape wrap, delay convention, future-read rejection, invalid input, and pin-expiry tests in `tests/unit/LivingTapeTests.cpp` (FR-002, FR-004, SC-004)
- [ ] T038 [P] [US2] Add failing descriptor rate/band, salience-collapse, onset, drift, silence, continuity-deadline, and Hold capture/release tests in `tests/unit/FlowAnalyzerTests.cpp` (FR-002, FR-009, AA-001)
- [ ] T039 [P] [US2] Add failing 32-candidate bound, age-strata, near/deep/kin/contrast/pin, temperature, and keyed-repeat tests in `tests/unit/MemoryQueryTests.cpp` (FR-003, AA-005)
- [ ] T040 [US2] Implement causal living tape and prepared pin copies in `src/memory/LivingTape.cpp` and `src/memory/PinStore.cpp`
- [ ] T041 [US2] Implement multi-timescale flow envelopes and causal descriptor timeline in `src/analysis/FlowAnalyzer.cpp` and `src/analysis/DescriptorTimeline.cpp`
- [ ] T042 [US2] Implement hysteretic opportunity creation, click-free Hold/release, and bounded deterministic queries in `src/memory/LivingMemory.cpp` and `src/memory/MemoryQuery.cpp` (FR-009)
- [ ] T043 [P] [US2] Add failing visual snapshot/event overflow and actual-read trace tests in `tests/integration/VisualBridgeTests.cpp` (FR-018, FR-023)
- [ ] T044 [US2] Implement immutable snapshots and audio-to-UI event bridge in `src/engine/VisualBridge.cpp`
- [ ] T045 [US2] Implement Living Memory X/Y node surface, pin/release, keyboard node list, and real read/capture visuals in `src/ui/LivingMemoryView.cpp` and `src/ui/MemoryNodeList.cpp` (FR-004, FR-019)

## Phase 5 — User Story 3: Five distinct original organisms (P1)

**Goal:** Weave, Murmur, Graft, Tide, and Bloom have measurably/listenably distinct behaviors while
sharing macros and safe transition rules.

**Independent test:** Gain-matched corpus renders pass organism analytics and an 80% blind behavior
identification gate; rapid organism changes remain finite/click-free with correct latency/tail.

- [ ] T046 [P] [US3] Add failing organism interface, shared macro, trails/cut bypass, active/incoming/retiring bound, and repeated-switch tests in `tests/integration/OrganismTransitionTests.cpp` (FR-005, FR-006, FR-017)
- [ ] T047 [US3] Implement static organism dispatch and bounded transition/tail/bypass manager in `src/organisms/OrganismRack.cpp` and `src/organisms/TransitionManager.cpp` (FR-017)
- [ ] T048 [P] [US3] Add failing Murmur population/rate/window/family/voice-steal/pitch/seed tests in `tests/unit/MurmurTests.cpp` (AA-001)
- [ ] T049 [US3] Implement fixed grain/family pools and migrating memory trajectories in `src/organisms/Murmur.cpp`
- [ ] T050 [P] [US3] Add failing Tide delay accuracy, reconvergence, transition policy, damping, energy, and mono tests in `tests/unit/TideTests.cpp` (AA-001, AA-002)
- [ ] T051 [US3] Implement twelve-voice delay field, keyed returning drift, and stable decay mapping in `src/organisms/Tide.cpp`
- [ ] T052 [P] [US3] Add failing prime/coprime selection, FDN orthogonality, RT60 bands, echo density, freeze energy, and mono tests in `tests/unit/BloomTests.cpp` (AA-001, AA-002)
- [ ] T053 [US3] Implement 16-line Hadamard FDN, damping, velvet diffusion, modulation, and freeze in `src/organisms/Bloom.cpp`
- [ ] T054 [P] [US3] Add failing Live Graft seam, donor relation, RMS/polarity, transient, and segment transition tests in `tests/unit/GraftLiveTests.cpp` (AA-001)
- [ ] T055 [US3] Implement descriptor-aligned Live Graft donor joins in `src/organisms/GraftLive.cpp`
- [ ] T056 [P] [US3] Add failing Deep Graft latency, overlap-add, phase ownership, transient preserve, allocation, and partition tests in `tests/unit/GraftDeepTests.cpp` (AA-002, AA-005)
- [ ] T057 [US3] Implement the local bounded spectral Graft baseline behind a quality gate in `src/organisms/GraftDeep.cpp`
- [ ] T058 [P] [US3] Add failing per-organism latency/tail measurement and host notification tests in `tests/integration/LatencyTailTests.cpp` (FR-005, SC-006)
- [ ] T059 [US3] Wire all organisms, traits, macro mappings, transitions, latency, and tail into `src/engine/EchotrophEngine.cpp` and `src/engine/Parameters.cpp`
- [ ] T060 [US3] Create gain-matched five-organism analytic/listening protocol and baseline report in `tests/listening/organism-manifest.yml` and `docs/evidence/organism-review.md` (SC-003)

## Phase 6 — User Story 4: Root and Trace performance capture (P2)

**Goal:** Prepared audio and gesture loops perform reliably without callback allocation or hidden
state bloat.

**Independent test:** Record pre/post phrases, overdub/undo/reverse/speed/quantize, capture and scale
a gesture, and return to live input under missing tempo and capacity failure.

- [ ] T061 [P] [US4] Add failing Root capacity/memory-cost, state-machine, routing, seam, overdub/undo, speed/reverse, quantize/fallback tests in `tests/unit/RootLoopTests.cpp` (FR-011)
- [ ] T062 [US4] Implement prepared Root buffers, transport, routing, undo, resampling, and command handling in `src/performance/RootLoop.cpp`
- [ ] T063 [P] [US4] Add failing Root WAV asset hash, missing-media, import/export, and state-reference tests in `tests/integration/RootAssetTests.cpp` (FR-016)
- [ ] T064 [US4] Implement off-thread Root asset import/export and validated references in `src/performance/RootAsset.cpp`
- [ ] T065 [P] [US4] Add failing Trace capture, simplification tolerance, playback, depth, automation composition, overflow, and clear tests in `tests/unit/TraceTests.cpp` (FR-012)
- [ ] T066 [US4] Implement fixed Trace recording/playback and off-thread simplification in `src/performance/Trace.cpp`
- [ ] T067 [US4] Integrate Root pre/post routing and Trace modulation into `src/engine/EchotrophEngine.cpp` and `src/engine/ParameterTimeline.cpp`
- [ ] T068 [P] [US4] Add failing accessible Root/Trace command/state UI tests in `tests/plugin/PerformanceUiTests.cpp` (FR-018, FR-019)
- [ ] T069 [US4] Implement Root/Trace controls, capacity disclosure, state, errors, and Reduced Motion feedback in `src/ui/PerformanceStrip.cpp`

## Phase 7 — User Story 5: Recall, automation, and production (P2)

**Goal:** Scenes, A/B, automation, host state, migration, and offline renders recall an intentional
result safely.

**Independent test:** Save/reopen a tempo-changing automated project with organism transition,
A/B morph, Trace, Root reference, and older state; repeated offline partitions remain equivalent.

- [ ] T070 [P] [US5] Add failing scene schema, search/tag, import/export, factory provenance, and corrupt/newer file tests in `tests/unit/SceneTests.cpp` (FR-013, FR-024)
- [ ] T071 [US5] Implement original scene repository, validated file I/O, search, import, and export in `src/engine/SceneRepository.cpp`
- [ ] T072 [P] [US5] Add failing semantic A/B morph and discrete-transition tests in `tests/unit/SnapshotMorphTests.cpp` (FR-013)
- [ ] T073 [US5] Implement A/B snapshots and domain-aware morph in `src/engine/SnapshotMorph.cpp`
- [ ] T074 [P] [US5] Add failing v0/v1 migration, unknown preservation, Root/Trace restore, corrupt state, and project round-trip fixtures in `tests/integration/StateMigrationTests.cpp` (FR-016)
- [ ] T075 [US5] Implement state migration registry and fixture-backed v1 migrations in `src/engine/StateMigration.cpp` and `tests/fixtures/state/`
- [ ] T076 [P] [US5] Add failing sample-offset automation, tempo ramp/jump/loop, offline/realtime parity, and MIDI learn tests in `tests/plugin/AutomationHostTests.cpp` (FR-008, FR-014, FR-015)
- [ ] T077 [US5] Implement host playhead/event adaptation, MIDI learn, scene browser, and A/B controls in `src/plugin/HostTimeline.cpp`, `src/plugin/MidiMapping.cpp`, and `src/ui/SceneBrowser.cpp`

## Phase 8 — User Story 6: Complete accessible interface (P2)

**Goal:** Every sound task is operable and understandable with keyboard/screen reader at 75–200%
scale and Reduced Motion.

**Independent test:** Complete the canonical task script with VoiceOver and Narrator without pointer
input; palette/state/layout checks pass and audio is unchanged by UI stress.

- [ ] T078 [P] [US6] Add failing parameter-to-component semantic parity, focus order, keyboard action, and announcement-priority tests in `tests/plugin/AccessibilityModelTests.cpp` (FR-019, AA-004)
- [ ] T079 [P] [US6] Add failing 75/100/150/200% layout, 36px target, contrast, non-color state, and Reduced Motion snapshot tests in `tests/plugin/UiLayoutTests.cpp` (FR-020, SC-007)
- [ ] T080 [US6] Implement ECHOTROPH look/feel tokens, scalable constraint layout, focus model, and accessible base controls in `src/ui/Theme.cpp`, `src/ui/Layout.cpp`, and `src/ui/AccessibleControls.cpp`
- [ ] T081 [US6] Implement organism selector, eight macro deck, trait inspector, status strip, A/B, scene, bypass, and settings in `src/ui/PluginEditor.cpp`
- [ ] T082 [US6] Implement Reduced Motion, high-contrast/non-color states, scalable rendering, and rate-limited announcements in `src/ui/AccessibilitySettings.cpp`
- [ ] T083 [P] [US6] Create macOS VoiceOver and Windows Narrator canonical task scripts in `tests/accessibility/macos-voiceover.md` and `tests/accessibility/windows-narrator.md` (SC-007)
- [ ] T084 [US6] Run the task scripts and archive results/screenshots in `docs/evidence/accessibility-report.md`

## Phase 9 — User Story 7: Reproducible open-source instrument (P3)

**Goal:** A contributor builds and audits the plug-ins/test renderer from one published revision
without proprietary DSP software.

**Independent test:** Clean macOS and Windows environments follow the quickstart, verify dependency
records/checksums, build artifacts, run tests, and reproduce the evidence manifest.

- [ ] T085 [P] [US7] Add automated license/provenance/SBOM completeness and release-binary network-endpoint scans in `tests/integration/ProvenanceTests.cmake` (FR-021, FR-022, SC-010)
- [ ] T086 [P] [US7] Add clean dependency bootstrap checksum and offline-cache validation in `cmake/BootstrapDependencies.cmake` (SC-009)
- [ ] T087 [US7] Complete source build, contributor, architecture, testing, and evidence documentation in `docs/manual/building.md` and `CONTRIBUTING.md`
- [ ] T088 [US7] Generate reproducible SPDX SBOM and exact-source manifest in `cmake/GenerateSbom.cmake` and `docs/legal/sbom-policy.md`
- [ ] T089 [P] [US7] Add macOS universal/sign/notary/package validation workflow in `packaging/macos/` and `.github/workflows/release-macos.yml` (SC-006)
- [ ] T090 [P] [US7] Add Windows installer/sign/upgrade/uninstall validation workflow in `packaging/windows/` and `.github/workflows/release-windows.yml` (SC-006)
- [ ] T091 [US7] Build exact corresponding-source release bundles with checksums and notice verification in `cmake/PackageSource.cmake`

## Phase 10 — Cross-cutting release proof and polish

- [ ] T092 [P] Expand corpus render matrix for every organism/rate/layout/block/extreme in `tests/listening/release-manifest.yml` (AA-001)
- [ ] T093 [P] Run state/parameter/input fuzzing under ASan/UBSan and archive configuration/results in `docs/evidence/fuzz-report.md` (OE-003)
- [ ] T094 [P] Run two-hour maximum automation/feedback/editor-lifecycle soaks and archive CPU/memory/deadline/allocation/finite results in `docs/evidence/soak-report.md` (AA-006, SC-005)
- [ ] T095 [P] Run pluginval/auval and supported host matrix on both platforms and archive results in `docs/evidence/host-matrix.md` (SC-006)
- [ ] T096 Conduct 10-person first-use transformation/scene usability study and record anonymized outcomes in `docs/evidence/usability-report.md` (SC-001, SC-002)
- [ ] T097 Conduct gain-matched organism blind review and resolve failures in `docs/evidence/organism-review.md` (SC-003)
- [ ] T098 Conduct documented real Lyra-8 hardware validation for every corpus category in `docs/evidence/lyra-session-report.md` (SC-008)
- [ ] T099 Audit clean-room originality, prohibited-source exclusion, trade dress, every public claim, dependency, state ID, manual instruction, and corresponding-source artifact in `docs/evidence/release-audit.md` (OE-001, OE-002, OE-003, OE-004, SC-009, SC-010)
- [ ] T100 Publish only passed features/measurements and known limitations in `CHANGELOG.md`, `docs/manual/index.md`, and `docs/evidence/release-summary.md`

## Dependencies and ordering

- Phase 1 blocks all source work; Phase 2 blocks every user story.
- US1 is the MVP and blocks release of all later stories.
- US2 can refine memory after the Phase 2 minimal memory interface and must finish before final US3
  organism listening, because every organism queries it.
- Murmur, Tide, Bloom, and Live Graft test/implementation pairs can proceed independently after the
  transition manager; Deep Graft depends on the shared spectral primitives it introduces.
- US4 and US5 can proceed after US1+US2; US6 UI integration consumes the stable controls from US3–US5.
- US7 begins during setup but its clean-source proof requires all included components.
- Phase 10 begins only when implementation tasks for the release candidate are green.

## Parallel examples

- After T010, primitive test files T011–T013/T017/T019/T021/T023 can be authored independently;
  their implementations merge in dependency order.
- After T047, Murmur T048–T049, Tide T050–T051, Bloom T052–T053, and Live Graft T054–T055 touch
  separate files; each pair remains test-first.
- Packaging T089–T090 and documentation/provenance T085–T088 are platform/file independent once
  release metadata stabilizes.

## Execution strategy

Run the smallest test filter that proves each red/green step, then the affected library suite, then
the full suite before marking a task complete. Never mark an implementation task complete when its
preceding test passed before production behavior existed. Phase gates require archived evidence, not
only green self-generated goldens.
