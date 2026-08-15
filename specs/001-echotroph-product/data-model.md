# ECHOTROPH Domain Model

All audio-thread collections below have prepared fixed capacity. Persistent entities are versioned.

## AudioTimeline

Fields: absolute sample index, sample rate, maximum block, transport epoch, playing/recording flags,
tempo validity/value, time signature, project sample/beat, loop range, sorted parameter events.

Rules: sample index never derives from callback count; discontinuities increment transport epoch;
missing tempo is explicit; events at one sample use stable parameter-ID order.

## ParameterDescriptor and ParameterFrame

Descriptor fields: stable ID, name, unit, default, normalized/domain mapping, discrete choices,
smoothing/transition policy, automation flag, accessibility text, state introduction version.

Frame fields: base host value, user/MIDI gesture, Trace modulation, mapped smoothed value.

Relationship: one descriptor table drives host publication, DSP mapping, state, UI, and tests.

## LivingTape

Fields: two-channel sample ring, absolute newest/oldest index, validity epoch, sample rate/capacity.

Rules: push exactly the current sample; reads cannot exceed newest or precede oldest; wrap preserves
absolute identity; invalid input is sanitized before storage.

## DescriptorFrame

Fields: newest sample timestamp, RMS/peak, envelope change, eight-band normalized energy, centroid,
flatness, flux, salience, validity, transport epoch.

Relationship: fixed descriptor ring aligns timestamps to LivingTape; candidates reference absolute
time, never raw ring offsets.

## MemoryNode

Fields: stable event ID, anchor/range, descriptor summary, salience, creation time, pin slot/state,
validity, recent read activity.

Transitions: candidate → accepted → active/aged → expired; accepted ↔ pinned; pinned material moves
to a prepared copy slot before tape expiry or releases explicitly.

## MemoryQuery

Fields: near/deep/kin/contrast/pinned weights, stable/feral temperature, requested duration, validity
rules, key tuple. Result fields: node/anchor, score, event ID, fallback reason.

Rules: at most 32 proposals; weights normalized; invalid/silent/future ranges are ineligible.

## OrganismState

Common fields: organism ID, eight macro values, prepared quality, seed, active event IDs, latency,
tail, energy/safety status. Variant payloads have fixed pools for Weave strands, Murmur families and
grains, Graft seams/spectral frames, Tide voices, or Bloom lines/diffusers.

Transitions: inactive → incoming → current → retiring → inactive. At most one current, one incoming,
and one retiring state exist.

## RootLoop

Fields: prepared capacity, routing (pre/post), transport state, recorded length, read/write phase,
speed, direction, quantization, main buffer, undo buffer, external asset reference/hash.

Transitions: unavailable → ready → recording → playing ↔ overdubbing → stopped; erase returns ready;
undo swaps prepared layers. Capacity changes require non-audio preparation.

## TraceGesture

Fields: prepared event capacity, duration, record/play/loop state, depth, ordered events containing
timestamp, parameter ID, normalized value, interpolation.

Rules: only declared continuous controls; fixed storage in playback; simplification preserves a
declared maximum normalized error and occurs off the audio thread.

## Scene and ProjectState

Fields: schema/product version, name/tags/author, parameter map, organism traits, seed/routing,
A/B snapshots, Trace, Root configuration/reference, accessibility preferences, unknown extensions,
checksum and provenance.

Transitions: bytes → bounded parse → validated pending state → migrated state → prepared state →
atomic handoff. Any failure leaves current engine state intact and produces a non-audio error.

## EvidenceRecord

Kinds: source provenance, analytic test, property/fuzz/stress, validator/host, accessibility,
hardware session, listening decision. Fields: revision, environment, stimulus/source, procedure,
settings, expected gate, result/artifact hashes, reviewer/date, limitations.

Relationship: every release claim and external source file maps to at least one EvidenceRecord.

