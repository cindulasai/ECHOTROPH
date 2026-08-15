# ECHOTROPH Planning Decisions

This file resolves implementation-planning questions. Detailed evidence and primary links live in
`research/01-reference-device-teardown.md` through `research/07-legacy-artifact-audit.md`.

## Decision 1 — Original living-memory topology

**Decision:** One causal memory substrate feeds five continuous organisms rather than reproducing a
reference pedal's algorithm/variation grid.

**Rationale:** It covers the intended musical jobs while giving ECHOTROPH a coherent identity,
shared performance language, bounded architecture, and clean-room separation.

**Alternatives considered:** direct behavioral clone (rejected for originality and unverifiability),
large menu of shallow engines (rejected for usability/quality), generic grain cloud (insufficient
identity and coverage).

## Decision 2 — Lyra-first capture

**Decision:** Combine multi-timescale envelopes, causal spectral/band change, drift integration, and
a continuity deadline.

**Rationale:** Lyra often evolves without conventional note attacks. Attack-only capture can become
silent or stale; timer-only capture generates redundant history.

**Alternatives considered:** transient detector alone, fixed periodic slicing, offline ML classifier.

## Decision 3 — Per-sample causal memory update

**Decision:** sanitize, analyze, push, decide, and render for the current sample inside block loops.

**Rationale:** Prewriting an entire block exposes future input to current reads and makes sound depend
on host block size. Sample causality is testable through future mutation.

**Alternatives considered:** block prewrite (rejected), forced one-sample outer blocks (correct but
unnecessarily expensive and awkward for event/host adaptation).

## Decision 4 — Keyed living variation

**Decision:** stateless mixed keys for discrete choices and absolute-time interpolated lattice noise
for smooth motion.

**Rationale:** It preserves organic variation while making decisions independent of callback count,
thread timing, and UI state.

**Alternatives considered:** stateful PRNG in each process call, chaotic attractors, UI-generated
randomness.

## Decision 5 — Pitch relationship

**Decision:** default Follow uses source-relative cents/ratios; Ratio, Scale, and Free are explicit.

**Rationale:** The Lyra's drifting tuning is musical source information. Automatic absolute Western
quantization would erase it.

**Alternatives considered:** always chromatic, pitch detection plus forced scale, no pitch motion.

## Decision 6 — Stereo and safety

**Decision:** protect a wet mid, add side decorrelation after summation, control unsafe correlation,
and use independent bounded feedback plus a transparent final safety controller.

**Rationale:** A mono Lyra should become spacious without disappearing in mono or relying on
unbounded polarity tricks. Final limiting alone cannot stabilize an internal feedback network.

**Alternatives considered:** Haas-only width, randomized independent channels, hard clipping,
unconditional brickwall limiting.

## Decision 7 — DSP dependencies

**Decision:** implement the first vertical slice locally with standard C++ DSP. Pin JUCE 8.0.13 for
host/UI and Catch2 v3 for tests. Evaluate Signalsmith Stretch only for Deep Graft after the adoption
gate. Treat Clouds, CloudSeed, Dragonfly, Airwindows, DaisySP, Surge, Vital, and ChowDSP as study or
selective-source candidates, never an engine bundle.

**Rationale:** Local bounded code minimizes licensing, integration, allocation, and identity risk.
Selective reuse remains available when measured quality benefit is material.

**Alternatives considered:** copying five open-source engines, proprietary SDKs, inventing every
primitive without consulting proven research.

## Decision 8 — Native accessible interface

**Decision:** JUCE native-vector controls with first-class accessibility handlers, keyboard model,
semantic visual event bridge, fixed layout constraints, and Reduced Motion.

**Rationale:** Custom audio controls need direct screen-reader semantics and must not burden the
audio thread. A web runtime adds footprint and integration risk without a required benefit.

**Alternatives considered:** decorative OpenGL scene, embedded web UI, generic stock property panel.

## Decision 9 — State and audio assets

**Decision:** versioned validated state envelope; ordinary project state stores Root configuration
and explicit asset reference rather than silently embedding minutes of audio.

**Rationale:** Host states must remain predictable, bounded, migratable, and corruption-safe. Root's
maximum buffers can be hundreds of MiB.

**Alternatives considered:** raw framework tree only, always embed loop audio, never restore Root.

## Decision 10 — Release formats and license

**Decision:** AGPL-3.0-or-later; VST3 macOS/Windows and AUv2 macOS v1; exact corresponding source,
notices, revisions, and reproducible instructions accompany binaries.

**Rationale:** This is compatible with the intended fully open-source JUCE path and makes provenance
enforceable. Format scope matches primary hosts without diluting validation.

**Alternatives considered:** permissive project license while incorporating copyleft DSP, commercial
JUCE path, AAX/mobile/Linux scope in v1.

