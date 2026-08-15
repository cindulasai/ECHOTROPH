# Audio Engine Contract

## Preparation

`prepare(spec, resources)` validates 44.1–192 kHz, channels/layout, maximum block, quality, and fixed
resource capacities. Success leaves the engine ready for any block `0..maximumBlockSize`; failure
does not alter the last valid prepared engine. Preparation may allocate and create FFT/filter tables.

## Processing

`process(input, output)` is `noexcept`, allocation/lock/I/O-free, finite, and bounded. In-place and
separate buffers are supported where the adapter declares them. Zero samples change no audio state
except explicitly scheduled zero-time host metadata. Larger host buffers are adapted into bounded
chunks without changing the absolute event timeline.

For output sample `k`, the engine may use current/past input through `k`, prior engine state, events
whose offset is at/before `k`, and keyed values derived from those identities. It may not use input or
events after `k`. Equivalent inputs/timelines/seeds produce equivalent results across declared block
partitions within the numeric tolerance recorded by the test suite.

## Reset and discontinuity

Reset reasons are initial prepare, sample-rate/layout change, explicit clear, transport relocation,
and state replacement. Each subsystem declares whether history clears, tails fade, or absolute time
rebases. No reset produces an impulse from a finite bounded pre-state.

## Latency and tail

Each active configuration returns measured latency and tail. Transitions report the maximum required
latency/tail according to the host adapter policy and never silently change alignment mid-block.
Infinite/held tails use the format's documented sentinel only while actually held.

## Status boundary

Audio publishes fixed-size trivially copyable events to a non-blocking SPSC queue. Queue full means
coalesce/drop visual detail; it cannot change DSP. Critical persistent status also appears in the
latest immutable snapshot so dropped events cannot hide safety, Root, Trace, or error state.

