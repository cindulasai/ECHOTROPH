# Implementation Plan: ECHOTROPH Living-Memory Audio Effect

**Branch**: `001-echotroph-product` | **Date**: 2026-08-15 | **Spec**: [`spec.md`](spec.md)

**Input**: Build the complete original, Lyra-first ECHOTROPH instrument under the project
constitution. Delivery is incremental; every phase leaves a playable, independently testable result.

## Summary

Implement a framework-independent C++20 audio engine with a sample-causal 32-second living memory,
five bounded transformation organisms, safe mono-compatible stereo output, Root audio looping, Trace
gesture looping, stable state/automation, and a native accessible JUCE interface. Prove the engine
first through an offline renderer and test-first vertical Weave slice, then add organisms and
performance systems without weakening determinism, real-time safety, provenance, or usability.

## Technical Context

**Language/Version**: C++20; CMake 3.25 or newer

**Primary Dependencies**: JUCE 8.0.13 pinned for plug-in/UI integration; Catch2 v3 pinned for tests;
standard library for initial DSP; optional DSP dependencies only after the provenance/adoption gate

**Storage**: versioned state/scene files and explicit WAV/AIFF Root assets; no database or network

**Testing**: Catch2 unit/property/integration tests, allocator/lock instrumentation, renderer corpus,
sanitizers, pluginval, auval, host sessions, accessibility scripts, controlled listening reports

**Target Platform**: 64-bit macOS and Windows VST3; macOS AUv2; offline renderer on build hosts

**Project Type**: native audio plug-in plus pure DSP libraries and command-line renderer

**Performance Goals**: default 48 kHz/512-sample stereo path below 5% average of one declared
reference performance core; callback p99 below 25% and max below 70% of block duration; offline
default Weave at least 10× real time on reference CI; UI load causes no sample or deadline changes

**Constraints**: no audio-thread allocation, lock, I/O, logging, strings, waiting, or unbounded scans;
no telemetry/activation/cloud; finite output and bounded feedback; reproducible fully open source

**Scale/Scope**: five organisms, 32-second memory, eight shared macros, Root up to prepared 300 s,
Trace up to 60 s, two plug-in formats across two operating systems, essential and advanced UI views

**Audio Contract**: mono/stereo/mono-to-stereo; 44.1–192 kHz; blocks 0–8192 and changes; sample-offset
automation; source-relative pitch default; organism-declared latency/tail; click-free transitions

**Real-Time Budget**: fixed resources listed in `../02-technical-spec.md` §4; current/incoming/one
retiring organism; 32 query candidates; fixed voice pools and queues; larger blocks are chunked

**Evidence Corpus**: analytic signals plus licensed Lyra, voice, percussion, guitar, synth, and noise
fixtures; real Lyra-8 hardware-session recordings required before compatibility release claim

**Dependency/License Decision**: project AGPL-3.0-or-later; JUCE modules under AGPL-compatible path;
Catch2 test-only; every future source records URL/revision/license/files/modifications/notices and must
outperform or derisk the local baseline under real-time and listening gates

## Constitution Check

*Pre-research and post-design gate: PASS.*

- [x] Clean-room originality and provenance are documented in Research 03, 05, and OE requirements.
- [x] Flow-aware continuity and source-relative pitch cover sustained/noisy/microtonal sources.
- [x] Fixed resource bounds and forbidden callback operations are specified.
- [x] Per-sample push/analyze/render order and future-sample mutation tests enforce causality.
- [x] Tests precede code and include analytic, property, fuzz, stress, host, and listening evidence.
- [x] DSP remains framework-independent and is exercised through `echotroph_render`.
- [x] Native-vector controls, motion, contrast, keyboard, screen-reader, and scaling are specified.
- [x] Stable parameter IDs and versioned migration-safe state are specified.
- [x] AGPL distribution, dependency provenance, corresponding source, and truthful claims are gated.

## Delivery Architecture

```mermaid
flowchart LR
  H["Host / offline timeline"] --> E["EchotrophEngine"]
  I["Current input sample"] --> C["Input conditioning"]
  C --> M["Causal living memory"]
  M --> O["Selected organism"]
  E --> M
  E --> O
  C --> O
  O --> S["Protected-mid stereo + safety"]
  S --> X["Output"]
  E -. bounded events .-> U["UI snapshot/event bridge"]
  U --> V["Accessible vector editor"]
```

The engine owns the timeline, memory, organisms, Root/Trace, state-facing model, and global chain.
The JUCE processor adapts buses/events only. The editor consumes immutable snapshots/events only.

## Project Structure

### Documentation

```text
specs/001-echotroph-product/
├── spec.md
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
├── contracts/
│   ├── audio-engine.md
│   ├── parameter-state.md
│   └── ui-accessibility.md
├── checklists/
└── tasks.md
```

### Source and tests

```text
CMakeLists.txt
cmake/
src/
├── core/
├── analysis/
├── memory/
├── organisms/
├── performance/
├── engine/
├── plugin/
└── ui/
tools/
├── render/
└── fixtures/
tests/
├── unit/
├── property/
├── integration/
├── plugin/
├── allocation/
└── listening/
docs/manual/
packaging/{macos,windows}/
```

**Structure Decision**: one native CMake project with layered static libraries. Pure DSP libraries
never link JUCE. Framework, renderer, tests, and packaging are leaf targets so the same engine is
testable without a host and host behavior cannot leak into algorithm code.

## Implementation Phases

### Phase 1 — Foundation and Weave vertical instrument

Create reproducible build/test scaffolding, typed core primitives, causal tape/descriptors/query,
parameter timeline, input/global safety, Weave, engine, state v1, offline renderer, plug-in processor,
essential Living Memory UI, and validator smoke. Exit requires sustained-Lyra usefulness, partition
equivalence, future-sample causality, allocation guard, mono safety, state reload, keyboard access,
and measured CPU.

### Phase 2 — Complete organism palette

Add Murmur, Tide, Bloom, and Graft in that risk order, each behind its own analytic/listening gate.
Add bounded organism/tail transitions and honest latency/tail reporting. Deep Graft remains disabled
until its spectral path meets allocation, phase, latency, and quality evidence.

### Phase 3 — Performance and production

Add prepared Root capacity/undo/routing, fixed Trace capture/playback, scenes/search/import/export,
A/B semantic morph, MIDI learn, migration fixtures, advanced inspector, complete accessibility, and
host sample-offset automation coverage.

### Phase 4 — Release evidence and packaging

Run clean source builds, sanitizers, validators, host/accessibility matrix, two-hour soaks, controlled
listening, real Lyra-8 session, dependency audit, SBOM/notices, signing/notarization paths, installers,
checksums, and corresponding-source verification. Only passed claims enter public documentation.

## Phase Gates

| Gate | Required evidence |
|---|---|
| G1 Causal core | future-sample mutation and partition suites pass at every declared rate/block |
| G2 Real-time | prepared callback records zero allocation/lock/I/O; bounded stress meets deadline |
| G3 Musical | organism analytics pass and gain-matched corpus report supports intended identity |
| G4 Safety | finite/property/feedback soak and protected-mid mono-sum gates pass |
| G5 Host/state | validator, automation, latency/tail, migration, save/reload, editor independence pass |
| G6 Interaction | 60-second usability target trial plus keyboard/screen-reader/scale/motion checks |
| G7 Open source | exact source builds artifacts and every included file has provenance/notices |

## Post-Design Constitution Check

PASS with no exceptions. Fixed capacities, pure-DSP layering, prepared transitions, explicit Root
memory cost, deterministic keyed variation, accessible UI contracts, state migration, and provenance
records resolve all constitution constraints. No complexity waiver is required.

## Complexity Tracking

No constitution violations or justified exceptions.

