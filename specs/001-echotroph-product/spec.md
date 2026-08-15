# Feature Specification: ECHOTROPH Living-Memory Audio Effect

**Feature Branch**: `001-echotroph-product`

**Created**: 2026-08-15

**Status**: Approved for planning

**Input**: Build ECHOTROPH as a fully open-source, original, visually compelling audio plug-in
that covers granular-pedal performance workflows, is specifically dependable with SOMA Lyra-8,
and provides best-in-class effects through research, testing, and iteration rather than cloning.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Transform a Lyra drone immediately (Priority: P1)

A performer routes a mono Lyra-8 through ECHOTROPH, chooses an organism, and creates an evolving
stereo texture without needing sharp note attacks, a tuning setup, or an advanced panel.

**Why this priority**: This is the product's primary job and its minimum viable musical value.

**Independent Test**: Give a first-time user a dry Lyra recording and the default interface. The
user can obtain a deliberate, non-silent, level-safe transformation using organism selection,
Memory/Temper, Activity, and Mix only.

**Acceptance Scenarios**:

1. **Given** a continuous mono drone with no new attack for ten seconds, **When** the user raises
   Activity and moves Memory toward Deep, **Then** the effect continues selecting and transforming
   valid material rather than becoming silent or repeating only the initial attack.
2. **Given** drifting microtonal input, **When** the default pitch relationship is active, **Then**
   pitch motion remains relative to the source and does not snap it to a hidden Western key.
3. **Given** mono input, **When** the user raises Width/Space, **Then** stereo output expands while
   its mono sum retains the central wet signal without hollow cancellation.
4. **Given** a sudden loud Lyra feedback gesture, **When** Regen is high, **Then** the output stays
   finite, level-bounded, and responsive without an abrupt mute or click.

---

### User Story 2 - Perform the living memory (Priority: P1)

A sound designer sees which moments ECHOTROPH remembers, selects or pins a memory, and moves a
two-axis surface between recent/deep and stable/feral behavior while hearing an immediate,
continuous response.

**Why this priority**: Living memory, not a generic grain cloud, is the durable product identity.

**Independent Test**: Use a source containing three recognizably different sections. The display
shows selectable memories for each, pinning one makes it dominate, and releasing it returns to
automatic selection without a click.

**Acceptance Scenarios**:

1. **Given** changing input, **When** a salient memory is created, **Then** a corresponding node
   appears and subsequent read activity is visibly connected to actual audible use.
2. **Given** a pinned node, **When** the user changes organisms, **Then** the new organism uses the
   pinned source according to its own behavior and transitions without discontinuity.
3. **Given** the same source, settings, seed, and timeline, **When** two passes are rendered, **Then**
   memory selection and audible variation are equivalent.

---

### User Story 3 - Choose distinct original organisms (Priority: P1)

A user selects Weave, Murmur, Graft, Tide, or Bloom and obtains a clearly distinct musical process
while retaining consistent performance controls.

**Why this priority**: The product must offer category breadth without reproducing another device's
algorithm/variation grid.

**Independent Test**: Process the same Lyra, voice, and percussive passages through default scenes
for all five organisms. Expert listeners can identify the intended behavior from the rendered
result and none is merely a parameter variation of another.

**Acceptance Scenarios**:

1. **Given** one source and equalized output level, **When** each organism is selected, **Then**
   Weave produces braided recurrence, Murmur clustered grains, Graft live/past hybridization, Tide
   drifting returns, and Bloom growing spatial density.
2. **Given** an organism change during playback, **When** the change occurs, **Then** audio remains
   continuous and old tails transition according to the selected trail behavior.
3. **Given** Stable and Feral extremes, **When** Temper moves between them, **Then** the result grows
   in transformation and variation without losing all source relationship at intermediate values.

---

### User Story 4 - Capture audio and gestures during performance (Priority: P2)

A performer records a phrase before or after the effect with Root, then records control movement
with Trace and repeats or overdubs both without opening another plug-in.

**Why this priority**: Integrated capture is essential to pedal-like performance but can follow the
first complete living-memory instrument.

**Independent Test**: Record a dry phrase, play it through an organism, record a Memory/Temper
gesture, loop both, reverse the phrase, undo the last overdub, and return safely to the live input.

**Acceptance Scenarios**:

1. **Given** Root in pre-effect mode, **When** a loop plays, **Then** changing organisms transforms
   the recorded phrase as if it were live input.
2. **Given** Root in post-effect mode, **When** a loop plays, **Then** the captured effected phrase
   remains stable while live input can use another setting.
3. **Given** a Trace recording, **When** it loops, **Then** its visible bounded movement combines
   predictably with host automation and can be cleared immediately.
4. **Given** no prepared loop capacity, **When** Record is pressed, **Then** recording does not stall
   audio and the user receives a clear instruction to prepare capacity.

---

### User Story 5 - Recall and automate a production (Priority: P2)

An audio engineer automates controls, saves a host project, reopens it, compares A/B snapshots,
and exports offline with the same intentional result.

**Why this priority**: Reliable recall and automation are the main advantage over standalone
hardware.

**Independent Test**: Build a project with tempo changes, parameter automation, one organism
switch, an A/B morph, and a saved scene; reopen and render it twice using different host block
partitions.

**Acceptance Scenarios**:

1. **Given** saved state, **When** the project reopens, **Then** all parameters, scene identity,
   memory/gesture settings, routing, and seed restore; Root audio restore status is explicit.
2. **Given** sample-offset automation, **When** the host renders offline, **Then** events occur at
   the same musical/sample positions as real-time playback within declared numeric tolerance.
3. **Given** an older supported state, **When** a newer plug-in loads it, **Then** known behavior is
   migrated and unknown content cannot crash or corrupt the instance.

---

### User Story 6 - Use the complete interface accessibly (Priority: P2)

A keyboard or screen-reader user can operate every sound-affecting control, understand current
state, and reduce animation without losing audio functionality.

**Why this priority**: Accessibility cannot be retrofitted after custom controls and visual state
become architectural dependencies.

**Independent Test**: Complete organism selection, memory pinning, parameter editing, preset save,
Root record/play, Trace clear, bypass, and settings using keyboard and VoiceOver/Narrator only.

**Acceptance Scenarios**:

1. **Given** Reduced Motion, **When** audio plays, **Then** memory remains understandable through a
   static/low-motion representation and no control or status disappears.
2. **Given** a color-vision deficiency simulation, **When** state changes, **Then** shape, pattern,
   text, or position distinguishes it without color alone.
3. **Given** 200% interface scale, **When** the smallest supported editor is used, **Then** essential
   performance controls remain readable and reachable without overlap.

---

### User Story 7 - Build and inspect the open-source instrument (Priority: P3)

A contributor obtains one source revision, builds the supported plug-ins, runs the full test suite,
and identifies the origin and modification history of every incorporated DSP dependency.

**Why this priority**: Reproducible source and provenance are product requirements, not an afterthought.

**Independent Test**: On a documented clean development environment, follow the quickstart to
produce a testable plug-in and matching offline renderer without proprietary DSP software.

**Acceptance Scenarios**:

1. **Given** a source release, **When** a contributor follows its instructions, **Then** dependency
   revisions, patches, licenses, tests, and release artifacts are reproducible.
2. **Given** an external algorithm or code file, **When** it is inspected, **Then** its source,
   license, revision, modifications, and ECHOTROPH use are documented.

### Edge Cases

- Host supplies no tempo/position, stops, loops, jumps backward, prerolls, or ramps tempo.
- Block size is zero, one, changes without preparation, or reaches the declared maximum.
- Sample rate changes between supported rates or unsupported layouts are proposed.
- Input is silence, denormal-scale noise, DC, NaN/Inf, full scale, clipped, or channel-swapped.
- Memory is empty, entirely silent, wrapped many times, pinned to an expiring region, or held while
  the host relocates.
- Every performance parameter is automated rapidly and simultaneously.
- Organism, quality, pitch relationship, preset, direction, speed, and bypass change mid-tail.
- The editor opens/closes repeatedly, visual events overflow, or rendering is slower than requested.
- Root capacity cannot be prepared, disk export fails, or project state omits loop audio.
- State is corrupt, from a newer version, missing fields, or contains unknown fields.
- Feedback receives sustained maximum-level input for hours.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: The system MUST process mono or stereo live audio into a valid mono/stereo output
  without requiring MIDI notes.
- **FR-002**: The system MUST maintain a rolling living memory and identify useful material from
  attacks, slow timbral change, and continuous non-silent input.
- **FR-003**: Users MUST be able to bias automatic memory toward recent, deep, similar, contrasting,
  or manually pinned material.
- **FR-004**: Users MUST be able to pin and release a visible memory without stopping audio.
- **FR-005**: The system MUST provide the five organisms Weave, Murmur, Graft, Tide, and Bloom with
  the distinct behaviors defined in User Story 3.
- **FR-006**: All organisms MUST share Memory, Temper, Activity, Form, Time, Regen, Space, and Mix
  performance meanings while providing a small set of organism-specific traits.
- **FR-007**: Default pitch transformations MUST remain relative to source tuning; absolute scale
  quantization MUST require an explicit user choice.
- **FR-008**: The system MUST offer host-synchronized and free-time operation with a usable fallback
  when timing is absent.
- **FR-009**: Users MUST be able to hold/release the currently useful memory or effect state without
  a discontinuity or uncontrolled level change.
- **FR-010**: The system MUST provide mono-compatible stereo width and make safety gain activity visible.
- **FR-011**: Root MUST support prepared 60, 120, and 300-second capacities; pre/post routing;
  record, play, overdub, stop, erase, undo; reverse; half/normal/double speed; and free/quantized
  operation.
- **FR-012**: Trace MUST record, play, loop, clear, and depth-scale up to 60 seconds of declared
  continuous performance controls.
- **FR-013**: Users MUST be able to save, browse, search, compare, morph, import, and export original
  scenes without an online account.
- **FR-014**: Users MUST be able to map MIDI continuous controls and momentary Hold without making
  MIDI necessary for ordinary use.
- **FR-015**: Every published control MUST be automatable where the host format permits and MUST
  expose stable identity, value text, units, and default.
- **FR-016**: Project state MUST restore parameters, routing, seed, A/B snapshots, Trace, and Root
  configuration; Root audio persistence or absence MUST always be explicit.
- **FR-017**: Users MUST be able to bypass with trails or mute tails intentionally and return to a
  dry-safe result immediately.
- **FR-018**: The system MUST expose input, output, safety, memory, Root, and Trace status without
  requiring the advanced inspector.
- **FR-019**: The interface MUST remain fully usable with keyboard and supported screen readers.
- **FR-020**: Users MUST be able to reduce nonessential motion and increase interface scale without
  losing sound control or status.
- **FR-021**: The system MUST work without telemetry, activation, cloud services, or network access.
- **FR-022**: Source releases MUST contain reproducible build/test instructions and complete
  dependency provenance under an open-source license.
- **FR-023**: The system MUST preserve audio behavior whether the editor is open, closed, resized,
  or overloaded with visual events.
- **FR-024**: The system MUST reject or safely normalize corrupt/non-finite input and state without
  propagating non-finite output.

### Audio and Interaction Acceptance *(mandatory for ECHOTROPH features)*

- **AA-001**: Each organism MUST produce intentional output on the declared sustained Lyra corpus
  and at least one voice, percussion, guitar, and noise stimulus.
- **AA-002**: Continuous operation and every declared transition MUST be free of unintended clicks,
  NaN/Inf, unbounded feedback, unexplained silence, and >0.5 dB loss of protected wet mid on mono sum.
- **AA-003**: At least 8 of 10 new users MUST reach an intentional transformation in 60 seconds and
  save a scene in three minutes without reading a manual.
- **AA-004**: All common tasks MUST complete by keyboard/screen reader; normal text MUST meet 4.5:1
  contrast, state MUST not depend on color, and 75-200% scale plus Reduced Motion MUST be usable.
- **AA-005**: Given the same input, parameter/event timeline, transport, state, and seed, output MUST
  be equivalent across repeated real-time/offline passes and declared block partitions.
- **AA-006**: Default processing MUST remain within the declared CPU/memory budget on reference
  systems while visual load cannot create audio dropouts.

### Originality and Evidence Constraints *(mandatory)*

- **OE-001**: The product MUST cover granular/micro-loop/delay/reverb/looping jobs without using
  another product's algorithm/variant matrix, control layout, names, factory content, or trade dress.
- **OE-002**: Every adopted implementation MUST trace to primary research or an OSI-licensed source
  with revision, files, modifications, notices, and corresponding-source obligations documented.
- **OE-003**: Release claims MUST be supported by archived analytic, property, fuzz, stress, host,
  accessibility, real Lyra-8, and gain-matched listening evidence.
- **OE-004**: Proprietary firmware, decompiled code, protected presets/artwork, and confidential
  information MUST NOT be acquired or used.

### Key Entities

- **Living Memory**: Rolling valid audio history plus descriptors, salience, age, and pin state.
- **Organism**: One of five continuous transformations with shared performance controls and traits.
- **Scene**: Versioned original settings including organism, traits, A/B snapshots, seed, and routing.
- **Root Loop**: Prepared audio capacity, routing, transport state, phrase, and one undo layer.
- **Trace**: Timestamped bounded parameter gesture and playback configuration.
- **Performance State**: Stable control identities, values, host timing, seed, and migration version.
- **Evidence Record**: Source/revision/license or test stimulus/procedure/result supporting a decision.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: 8/10 first-time users create an intentional Lyra transformation within 60 seconds.
- **SC-002**: 8/10 first-time users save a usable scene within three minutes.
- **SC-003**: Five-organism blind behavior checks correctly identify the intended process in at
  least 80% of evaluated renders after gain matching.
- **SC-004**: All declared real-time/offline block partitions produce equivalent output under the
  project's numeric/perceptual tolerance and no test observes future-sample influence.
- **SC-005**: A minimum two-hour maximum-automation/feedback soak produces no crash, non-finite
  output, unbounded level, audio-thread allocation/lock violation, or state corruption.
- **SC-006**: Supported host validation, plug-in validation, and platform component validation pass
  for every release candidate.
- **SC-007**: The complete keyboard/screen-reader task suite passes on macOS and Windows, and fixed
  UI palettes pass declared contrast/state tests.
- **SC-008**: Real Lyra-8 validation covers every corpus category in Research 01 with archived
  settings, renders, level notes, and listening decisions.
- **SC-009**: A clean documented environment can reproduce all supported plug-in/test artifacts
  from published source without proprietary DSP dependencies.
- **SC-010**: Every shipped third-party source file has a complete provenance/adoption record and
  the distribution satisfies its source and notice obligations.

## Assumptions

- A Lyra-8 reaches ECHOTROPH through a correctly configured audio interface and host; the plug-in is
  not a physical input device.
- Users may apply ECHOTROPH to other instruments; Lyra-first behavior cannot make those sources worse.
- The first release is noncommercial and fully open source under AGPL-3.0-or-later.
- Root capacity is selected/prepared outside the audio callback and audio is not silently embedded
  in ordinary host state.
- Formal trademark clearance for ECHOTROPH occurs before a broadly promoted public release.
- Subjective audio quality is improved iteratively through controlled listening; no document alone
  establishes “best in the world.”
