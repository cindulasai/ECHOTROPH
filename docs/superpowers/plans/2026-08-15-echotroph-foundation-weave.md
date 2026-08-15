# ECHOTROPH Foundation and Weave Implementation Plan

> **For Codex:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task.

**Goal:** Produce a buildable, host-loadable ECHOTROPH vertical instrument that transforms sustained
mono Lyra-like input through causal living memory and Weave into finite mono-compatible stereo.

**Architecture:** Pure C++20 libraries own audio math, analysis, memory, organism, engine, and state.
JUCE is a leaf adapter. Every output sample is computed only after the current input sample is
sanitized/analyzed/pushed. The same engine runs inside Catch2 tests and `echotroph_render`.

**Tech Stack:** C++20, CMake 3.25+, Ninja, JUCE 8.0.13, Catch2 v3, pluginval/auval.

---

## Task 1: Reproducible scaffold and provenance

**Files:** `CMakeLists.txt`, `CMakePresets.json`, `cmake/Dependencies.cmake`,
`cmake/ProjectOptions.cmake`, `src/CMakeLists.txt`, `tests/CMakeLists.txt`, `LICENSE`,
`THIRD_PARTY_NOTICES.md`.

1. Add `tests/unit/BuildContractTests.cpp` that includes a pure `echotroph/core/Version.h`, checks
   semantic version fields, and asserts JUCE is not visible through pure target compile definitions.
2. Configure with `cmake --preset dev`; expect failure because targets/headers do not exist.
3. Add AGPL license, pinned FetchContent/source-cache declarations for JUCE/Catch2, warnings,
   sanitizer options, pure library targets, and test discovery.
4. Reconfigure/build/run `ctest --preset dev -R BuildContract`; expect pass.
5. Record upstream URL, tag/commit, license, included role, modifications, and notices for both
   dependencies. Run a CMake provenance completeness check.

## Task 2: Core units, containers, interpolation, and keyed variation

**Files:** `tests/unit/UnitsTests.cpp`, `tests/unit/FixedContainersTests.cpp`,
`tests/unit/DspMathTests.cpp`, `tests/unit/KeyedRandomTests.cpp`, `src/core/Units.h`,
`src/core/Finite.h`, `src/core/FixedVector.h`, `src/core/RingBuffer.h`, `src/core/SpscQueue.h`,
`src/core/Smoother.h`, `src/core/Windows.h`, `src/core/FractionalDelay.h`, `src/core/Filters.h`,
`src/core/KeyedRandom.h`, `src/core/LatticeNoise.h`.

1. Write table-driven failing tests for unit conversion, NaN/Inf rejection, ring wrap, full/empty
   queue behavior, equal-power complement, smoothing time, fractional impulse delay, keyed repeat,
   distinct key dimensions, and modulation continuity/range.
2. Run `ctest --preset dev -R "Units|FixedContainers|DspMath|KeyedRandom"`; expect missing symbols.
3. Implement only fixed-capacity/noexcept primitives. The delay convention is `delay=0` reads the
   newest pushed sample; tests cover integer and fractional delay at all supported rates.
4. Run the filter again; expect pass under debug and ASan/UBSan. Add allocation assertions around
   fixed-container steady-state operations.

## Task 3: Parameter timeline and state envelope

**Files:** `tests/unit/ParameterTimelineTests.cpp`, `tests/unit/StateEnvelopeTests.cpp`,
`src/engine/ParameterDescriptor.h`, `src/engine/Parameters.cpp`,
`src/engine/ParameterTimeline.cpp`, `src/engine/StateEnvelope.cpp`,
`src/engine/ProjectState.cpp`.

1. Test every stable ID/default/display mapping from the functional spec, sample-offset ordering,
   same-sample coalescing, smoothing, discrete transitions, Trace composition order, state CRC/size
   limits, unknown fields, corrupt/non-finite values, and round trip.
2. Run `ctest --preset dev -R "ParameterTimeline|StateEnvelope"`; expect failures.
3. Implement one constexpr descriptor table, fixed event span, bounded parser, and validated pending
   state. Keep parsing/string work outside callback code.
4. Run focused tests; expect pass. Fuzz 10,000 generated envelopes with a fixed seed and require no
   crash, excessive allocation, or current-state mutation on failure.

## Task 4: Causal living tape and descriptors

**Files:** `tests/unit/LivingTapeTests.cpp`, `tests/unit/FlowAnalyzerTests.cpp`,
`src/memory/LivingTape.cpp`, `src/memory/PinStore.cpp`, `src/analysis/FlowAnalyzer.cpp`,
`src/analysis/DescriptorTimeline.cpp`.

1. Test absolute index/ring wrap, readable bounds, current-sample push, future-read rejection,
   sanitized storage, prepared pin expiry, descriptor timestamps, envelope time constants, band/flux
   response, silence collapse, attack acceptance, slow drift, and continuity deadline.
2. Add a future-mutation fixture: two inputs share samples `0..k` and differ after `k`; descriptor
   and tape results through `k` must agree.
3. Run `ctest --preset dev -R "LivingTape|FlowAnalyzer"`; expect missing behavior.
4. Implement per-sample tape and causal 512/128 descriptor path with fixed buffers. Begin with the
   envelope plus deterministic eight-band filter-bank path; spectral sophistication may refine later
   without changing timestamps/contracts.
5. Run at 44.1/48/88.2/96/192 kHz and boundaries 1/8192; expect pass and zero callback allocation.

## Task 5: Memory opportunity and bounded query

**Files:** `tests/unit/MemoryQueryTests.cpp`, `src/memory/LivingMemory.cpp`,
`src/memory/MemoryQuery.cpp`.

1. Test hysteresis/refractory timing, steady-drone refresh, click-free Hold/capture/release, a maximum
   of 32 proposals, age strata, near/deep/kin/contrast/pin scoring, invalid/silent exclusion,
   stable/feral temperature, fallback, seed repeat, and partition independence.
2. Run `ctest --preset dev -R MemoryQuery`; expect failures.
3. Implement accepted-node ring, normalized bounded scoring, keyed candidate proposal/selection, and
   prepared pin-copy policy using absolute sample IDs.
4. Run focused/property tests with millions of random valid/invalid queries; expect finite indices,
   bounded work, and repeatability.

## Task 6: Weave test-first organism

**Files:** `tests/unit/WeaveTests.cpp`, `src/organisms/Weave.h`, `src/organisms/Weave.cpp`.

1. Test 20 ms–4 s mapping, max eight strands, complementary seam residual, unity/source-relative
   ratio accuracy, reverse, strand energy normalization, phase attraction/repulsion bounds, anchor
   transition, pin use, silence, reset, tail, and rapid automation.
2. Run `ctest --preset dev -R Weave`; expect missing organism.
3. Implement prepared strand states and fixed memory reads. Update coupling every 16 samples and
   interpolate; never jump a read head or allocate a voice.
4. Render impulse, sustained drone, chirp, and noise; run analytic measurements. Refine mappings only
   while tests remain green and record listening hypotheses separately from regression goldens.

## Task 7: Input, stereo, feedback, and output safety

**Files:** `tests/unit/InputConditionerTests.cpp`, `tests/unit/OutputSafetyTests.cpp`,
`tests/property/SafetyPropertyTests.cpp`, `src/engine/InputConditioner.cpp`,
`src/engine/StereoSafety.cpp`, `src/engine/GlobalChain.cpp`.

1. Test trims, DC removal, NaN/Inf replacement, Lyra-like step/feedback gestures, protected wet mid,
   equal-power mix, correlation guard, return-energy bounds, ceiling, limiter unity below threshold,
   click-free bypass, and rapid extreme automation.
2. Run focused tests; expect failure.
3. Implement sanitize/trim/headroom, protected M/S composer, bounded return controller, transparent
   peak/energy safety gain, final finite guard, and rate-limited status.
4. Run property tests across random finite/non-finite streams and a shortened maximum-feedback soak;
   expect no non-finite, unbounded level, or >0.5 dB protected-mid mono loss.

## Task 8: Engine, causality, partition equivalence, and real-time guard

**Files:** `tests/property/EngineRenderPropertyTests.cpp`,
`tests/allocation/RealtimeGuardTests.cpp`, `src/engine/EchotrophEngine.h`,
`src/engine/EchotrophEngine.cpp`, `src/core/RealtimeContract.h`.

1. Test prepare/reset/layout validation, zero/one/changing blocks, event offsets, future mutation,
   partitions `{single, fixed, irregular, zero-inserted}`, seed repeat, transport jumps, missing tempo,
   8192 chunking, and editor independence.
2. Instrument global allocation and lock entry inside a declared callback scope. First run must fail
   when a deliberate test allocation occurs and pass after it is removed.
3. Implement the exact per-sample ordering from Technical Spec §2 and fixed snapshots/events.
4. Run `ctest --preset dev -R "EngineRender|RealtimeGuard"` under sanitizers; expect all partitions
   within tolerance and zero forbidden operations.

## Task 9: Offline renderer

**Files:** `tests/integration/RendererTests.cpp`, `tools/render/main.cpp`,
`tools/render/RenderReport.cpp`, `tools/fixtures/FixtureGenerator.cpp`.

1. Test missing/invalid arguments, WAV decode/encode, mono-to-stereo, scene/seed/timeline, irregular
   partitions, engine parity, finite failure, report fields/hashes, and deterministic exit status.
2. Run `ctest --preset dev -R Renderer`; expect executable/behavior failure.
3. Implement the CLI using JUCE audio formats only in the tool layer and the pure engine for DSP.
4. Render the generated sustained Lyra-like fixture in single/fixed/irregular partitions and compare.
   Archive JSON locally; do not label synthetic results “Lyra-validated.”

## Task 10: JUCE processor and essential editor

**Files:** `tests/plugin/ProcessorTests.cpp`, `tests/plugin/AccessibilityModelTests.cpp`,
`src/plugin/PluginProcessor.cpp`, `src/plugin/PluginEntry.cpp`,
`src/ui/PluginEditor.cpp`, `src/ui/LivingMemoryView.cpp`, `src/ui/AccessibleControls.cpp`.

1. Test bus layouts, prepare/process/release, APVTS descriptor parity, state round trip, latency/tail,
   editor open/close independence, keyboard focus/actions, accessible roles/values, and event overflow.
2. Run focused tests; expect missing plug-in/editor.
3. Implement a thin processor and essential native-vector editor: organism selector (Weave enabled),
   memory X/Y, eight macros, Hold, Mix/bypass, status, real memory nodes, scalable layout.
4. Build VST3/AUv2, run pluginval strictness 10 and auval where applicable, then perform a host smoke
   at mono-in/stereo-out. Record failures as tests before fixes.

## Vertical-slice exit gate

Run the full suite, sanitizer build, allocation guard, corpus partitions, plugin validator, state
round trip, keyboard path, CPU measurement, and gain-matched Weave listening review. The phase is
complete only when the evidence demonstrates sustained-input usefulness, sample causality, block
invariance, finite safe output, protected mono sum, callback safety, and a loadable plug-in.
