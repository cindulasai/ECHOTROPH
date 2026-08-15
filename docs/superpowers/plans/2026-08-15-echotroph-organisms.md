# ECHOTROPH Organisms Implementation Plan

> **For Codex:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task.

**Goal:** Complete Murmur, Tide, Bloom, and Graft as audibly distinct bounded organisms with safe
transitions, honest latency/tails, and controlled quality evidence.

**Architecture:** Every organism implements the prepared fixed-resource contract and queries the
same living memory. A rack allows one current, one incoming, and one retiring path. Test/implement
pairs stay separate; analytic gates precede gain-matched listening decisions.

**Tech Stack:** Existing pure C++20 engine/Catch2 harness; local DSP baseline; optional Signalsmith
Stretch only after provenance and real-time adoption tests.

---

## Task 1: Bounded organism rack and transitions

**Files:** `tests/integration/OrganismTransitionTests.cpp`, `src/organisms/OrganismRack.cpp`,
`src/organisms/TransitionManager.cpp`.

Write failing tests for shared macro forwarding, exact active-slot bound, 20–250 ms complementary
crossfade, trails/cut, second switch during transition, reset, parameter extremes, latency/tail
aggregation, and no allocation. Implement static dispatch and deterministic least-audible retirement;
run focused tests and a 10,000-switch stress sequence.

## Task 2: Murmur grain families

**Files:** `tests/unit/MurmurTests.cpp`, `src/organisms/Murmur.cpp`.

Test duration/rate domains, 96/8 pools, distribution confidence, window energy, related family
trajectories, mutation donors, pitch/direction, equal-power pan, fade-before-steal, silence, seed and
partition repeat. Implement fixed family/grain states and absolute spawn timestamps. Render the
corpus, inspect population/energy reports, then conduct a gain-matched review against Weave.

## Task 3: Tide returning delay field

**Files:** `tests/unit/TideTests.cpp`, `src/organisms/Tide.cpp`.

Test 10 ms–8 s accuracy, twelve-voice bound, free/sync multiplier mapping, missing tempo, keyed spline
lobes equal to zero at anchors, reconvergence error, transition policy, damping, orthogonal feedback,
energy envelope, stereo/mono, and soak. Implement fixed delays, Doppler/two-head/stride movement
selection, normalized mixing, and RT60-like Regen mapping. Listen for pitch smear/combing and retain
the simplest transition policy that passes measurements and review.

## Task 4: Bloom velvet-network FDN

**Files:** `tests/unit/BloomTests.cpp`, `src/organisms/Bloom.cpp`.

Test real prime/mutually coprime delay selection, normalized Hadamard energy, band RT60 error, sparse
velvet pulse density/sign determinism, echo-density growth, modulation sidebands, I/O normalization,
correlation/mono, freeze energy/release, sample-rate scaling, and soak. Implement a 16-line prepared
FDN with per-line damping and fixed seeded diffusers. Tune with octave-band measurements and
gain-matched listening; do not substitute “nearest odd” delays.

## Task 5: Live Graft

**Files:** `tests/unit/GraftLiveTests.cpp`, `src/organisms/GraftLive.cpp`.

Test descriptor-compatible/contrast donor selection, 40 ms–2 s segments, RMS/polarity matching,
5–80 ms equal-energy seams, replace/alternate/layer modes, transient preservation, two-read donor
transition, silence and rapid switching. Implement fixed seam states and prohibit raw anchor jumps.
Compare to bypass and Weave at matched loudness for source identity and seam audibility.

## Task 6: Deep Graft

**Files:** `tests/unit/GraftDeepTests.cpp`, `src/organisms/GraftDeep.cpp`,
`docs/provenance/signalsmith-stretch.yml` if evaluated.

Test fixed overlap-add reconstruction, geometric magnitude interpolation, phase trajectory ownership,
frequency smoothing, transient depth reduction, reset, exact latency, bounded work, no allocation,
partition adaptation, and rate scaling. Implement the smallest local 1024/256 baseline first. Evaluate
Signalsmith Stretch only by pinning source/license, isolating it behind the same contract, and proving
material quality or risk benefit. Ship the winning measured path and archive the decision.

## Task 7: Integration, identity, and gate

**Files:** `tests/integration/LatencyTailTests.cpp`, `src/engine/EchotrophEngine.cpp`,
`src/engine/Parameters.cpp`, `tests/listening/organism-manifest.yml`,
`docs/evidence/organism-review.md`.

Wire traits, mappings, latency/tails, transitions, state, renderer, and UI selection. Run analytic
suites at all rates/layouts/partitions, allocation guard, rapid switches, feedback soak, and the
gain-matched randomized corpus. Expert reviewers must identify intended organism behavior at least
80%; diagnose failures by measurement/listening hypothesis and add regression tests before tuning.

