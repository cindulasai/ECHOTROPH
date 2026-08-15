<!--
Sync Impact Report
- Version change: 1.0.0 -> 1.1.0
- Modified principles:
  - I. Original Work with Auditable Provenance: made complete open-source distribution mandatory
  - VIII. Truthful Claims and Dependency Governance: added source/modification obligations
- Added sections: none
- Removed sections: none
- Templates updated:
  - ✅ .specify/templates/plan-template.md
  - ✅ .specify/templates/spec-template.md
  - ✅ .specify/templates/tasks-template.md
- Runtime guidance reviewed:
  - ✅ AGENTS.md
  - ⚠ README.md will be replaced by the approved ECHOTROPH product design
- Deferred items: none
-->

# ECHOTROPH Constitution

## Core Principles

### I. Original Work with Auditable Provenance

ECHOTROPH MUST be an original instrument, not a firmware, preset, interface, naming, or
trade-dress clone. Product code MUST be written from documented public techniques, primary
research, compatibly licensed dependencies, and independently derived behavior. Every
adopted external technique or code dependency MUST have a provenance record containing its
source, author, license, version or commit, intended use, modifications, and attribution
obligations. ECHOTROPH and its complete buildable source MUST remain open source. Compatible
MIT, BSD, ISC, Apache, GPL, and AGPL code may be incorporated under its terms; proprietary or
source-incomplete dependencies MUST NOT enter the release build. Proprietary Strymon, Hologram
Electronics, or other pedal code, firmware, factory presets, and protected artwork MUST NOT be
acquired, inspected, or imitated.

### II. Lyra-First Musical Stewardship

The primary performance path is SOMA Lyra-8 through an audio interface into ECHOTROPH.
Every memory and transformation feature MUST work on sustained, noisy, dynamically evolving,
microtonal material without requiring sharp note onsets. Pitch behavior MUST preserve the
source's tuning by default; Western quantization may exist only as an explicit optional mode.
Mono input MUST produce intentional, mono-compatible stereo without hollowing, unstable image
movement, or destructive summing. Feedback paths MUST remain expressive under Lyra-level
dynamics while protecting the listener and downstream equipment from runaway output.

### III. Real-Time Safety and Render Determinism

After preparation, the audio thread MUST perform no heap allocation, deallocation, lock
acquisition, file or network access, logging, string construction, or unbounded work. DSP MUST
be invariant to host block partitioning: the same input samples, automation timeline, transport,
and seed MUST produce equivalent output for fixed, single-sample, and irregular block sequences.
Random decisions MUST be derived from absolute event/sample identity rather than call count.
Algorithms MUST NOT read input samples that occur later than the sample currently being rendered.
All feedback, state growth, and numerical ranges MUST be bounded, denormal-safe, and tested at
44.1, 48, 88.2, 96, and 192 kHz.

### IV. Test-First, Evidence-Backed Quality

Implementation MUST follow red-green-refactor: a meaningful failing test precedes production
code. Generated golden files may lock intentional behavior, but MUST NOT be treated as proof of
audio quality. Quality claims require independent evidence: analytic invariants, metamorphic and
property tests, spectral/time-domain measurements, parameter and state fuzzing, stress/soak
tests, real host validation, and gain-matched listening evaluation on a declared corpus. A Lyra-8
compatibility claim requires real Lyra-8 recordings or a documented hardware session; synthetic
drones are useful regression fixtures but are not a substitute.

### V. Bounded, Composable DSP

The DSP domain MUST remain independent of the plug-in framework and executable through an
offline renderer. Shared primitives MUST have explicit units, channel semantics, latency, memory
bounds, reset behavior, and thread contracts. Effect organisms MUST compose through narrow typed
interfaces and a common memory substrate; no engine may hide file I/O, allocation, global mutable
state, or an unbounded voice/event list. Complexity MUST be justified by a measurable musical or
quality benefit. Simpler designs win when listening and measurement cannot distinguish them.

### VI. Performance-First, Accessible Interaction

The default view MUST make a rewarding Lyra transformation possible within sixty seconds without
opening an advanced panel or reading a manual. Visual motion MUST reveal actual capture, memory,
gesture, or signal state; decorative animation disconnected from audio is prohibited. Every
control MUST expose its name, value, unit, default, automation identity, keyboard operation, and
screen-reader role. Information MUST NOT rely on color alone. Default text contrast MUST meet
WCAG 2.2 AA guidance, hit targets MUST be at least 36 by 36 logical pixels, the interface MUST
remain usable at 75-200% scale, and users MUST be able to reduce or disable nonessential motion.
Visual rendering MUST never compromise the audio thread.

### VII. Stable State and Host Citizenship

Published parameter identifiers and meanings are append-only. Project state and presets MUST be
versioned, forward-tolerant, and migration-tested. Automation MUST be sample-accurate where the
host supplies sample offsets, and continuous controls MUST be smoothed without blocking deliberate
gestures. ECHOTROPH MUST tolerate arbitrary and changing block sizes, zero-length blocks, transport
jumps, sample-rate changes, editor creation/destruction, offline rendering, mono/stereo layouts,
and missing host timing. Reported latency and tail length MUST match measured behavior.

### VIII. Truthful Claims and Dependency Governance

The project MUST distinguish targets from verified results. Terms such as "zero latency",
"bit-identical", "Lyra-validated", "best", or "replacement" MUST NOT appear as release claims
until the corresponding acceptance gate passes and evidence is archived. Dependencies MUST be
pinned, checksummed where practical, reviewed for maintenance and license compatibility, and
recorded in a third-party notices file together with local modifications. A dependency is accepted
only when it materially improves verified quality or reduces risk; copying five engines is not a
quality strategy. Source availability does not remove the obligation to design a coherent,
original instrument.

## Product and Engineering Constraints

- The product name is ECHOTROPH, subject to formal trademark clearance before public release.
- The project and distributable source are licensed AGPL-3.0-or-later so the JUCE open-source
  path and incorporated copyleft DSP remain transparent. Every binary release MUST provide the
  corresponding source, build instructions, dependency revisions, local patches, and notices.
- Version 1 targets 64-bit VST3 on macOS and Windows and AUv2 on macOS. A standalone target may be
  built for development and hardware-session testing but is not a release promise by default.
- The implementation baseline is C++20, CMake 3.25 or newer, and a stable pinned JUCE 8 release.
- The pure DSP, effect-organism, memory, and offline-render layers MUST compile without JUCE.
- Supported processing rates are 44.1-192 kHz; supported maximum host blocks are at least 1-8192
  samples; stereo and mono-in/stereo-out layouts are mandatory.
- External DSP code included in the product MUST use an OSI-approved license compatible with the
  project's AGPL-3.0-or-later distribution. License-specific source, notice, relinking, and offer
  obligations MUST be satisfied. No proprietary or source-available-only dependency is allowed.
- No telemetry, online activation, cloud dependency, or network requirement is permitted in v1.
- Audio safety requires a default output ceiling, bounded regeneration, DC protection in feedback
  paths, finite-value guards, and click-free state transitions. Safety processing MUST be tested
  not to flatten normal performance dynamics.

## Specification and Delivery Workflow

1. Every independently testable subsystem receives its own Spec Kit feature specification, plan,
   task list, quality checklist, and traceability identifiers.
2. Research decisions cite primary papers, official manuals, standards, or original repositories.
   Secondary reviews may motivate a question but MUST NOT be the sole authority for DSP behavior.
3. Each requirement maps to acceptance tests before implementation. Each plan names exact files,
   interfaces, commands, expected failures, and expected passing evidence.
4. The initial deliverable is a vertical Lyra path: input conditioning, flow-aware memory,
   one original organism, safe stereo output, essential UI, offline rendering, and host loading.
   Later organisms cannot bypass this quality gate.
5. Every feature review checks originality, licensing, real-time safety, block invariance, state
   compatibility, accessibility, CPU/memory budgets, and user-facing musical value.
6. The release candidate requires sanitizer-clean tests, allocator-guard tests, pluginval and
   auval where applicable, host-matrix sessions, long-form automation/feedback soak tests, preset
   migration tests, and a documented listening evaluation using real Lyra-8 material.
7. Unresolved safety, provenance, or determinism failures block release. Subjective polish may be
   iterated, but it cannot waive objective correctness gates.

## Governance

This constitution supersedes conflicting statements in legacy Mycelia research, specifications,
and plans. Amendments require a written rationale, a migration impact report, updates to dependent
templates/specifications, and semantic versioning: MAJOR for incompatible principle changes,
MINOR for new or materially expanded obligations, and PATCH for non-semantic clarification.
Every specification and implementation review MUST record constitution compliance. Deviations
must be placed in the plan's Complexity Tracking table with evidence that the simpler compliant
alternative cannot meet an approved requirement. The product owner approves scope and musical
direction; verified evidence, licensing obligations, and safety gates cannot be waived implicitly.

**Version**: 1.1.0 | **Ratified**: 2026-08-15 | **Last Amended**: 2026-08-15
