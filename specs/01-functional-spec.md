# ECHOTROPH Functional Specification

**Status:** Binding behavior contract  
**Scope authority:** [`001-echotroph-product/spec.md`](001-echotroph-product/spec.md)  
**Engineering authority:** [`02-technical-spec.md`](02-technical-spec.md)

## 1. Processing contract

ECHOTROPH accepts mono or stereo audio without MIDI. Mono input may produce stereo output; stereo
input retains intentional channel relationships. Dry audio remains centered and phase coherent.
The wet stereo path protects a mid component and meters any safety gain reduction. Bypass offers
either trails or an intentional tail cut; both return to a dry-safe state without a click.

Supported rates are 44.1, 48, 88.2, 96, and 192 kHz. The plug-in accepts host blocks from zero to
8192 samples and tolerates block-size changes, transport jumps, missing tempo, and offline rendering.

## 2. Default performance surface

The essential view contains no more than the following sound/performance groups:

1. organism selector: Weave, Murmur, Graft, Tide, Bloom;
2. Living Memory X/Y surface with selectable/pinnable memory nodes;
3. Memory, Temper, Activity, Form, Time, Regen, Space, and Mix macros;
4. Hold, Root state, Trace state, scene browser, A/B, bypass;
5. input, output, safety, memory, Root, Trace, sync, and latency status.

Every sound-affecting control exposes a stable automation identity, accessible name, normalized
value, display text, unit when meaningful, default, keyboard editing, and reset action. A user can
reach every common action without dragging. Reduced Motion replaces continuous travel with static
state, short fades, and text/shape updates; no sound function disappears.

## 3. Stable shared parameters

Parameter identifiers are append-only after the first public build. Normalized values are `[0,1]`
unless noted. Musical mappings occur inside the DSP and are persisted by state version.

| Stable ID | Name | Default | Behavior |
|---|---|---:|---|
| `organism` | Organism | Weave | discrete five-way selection with click-free transition |
| `memory` | Memory | 0.35 | recent at 0, deep at 1; pinned memory retains priority |
| `temper` | Temper | 0.28 | stable at 0, feral at 1; bounded at every value |
| `activity` | Activity | 0.42 | sparse at 0, dense/active at 1 |
| `form` | Form | 0.50 | organism-specific structural continuum |
| `time` | Time | 0.44 | short/fast at 0, long/slow at 1; sync mapping when enabled |
| `regen` | Regen | 0.30 | no return at 0, organism's safe maximum at 1 |
| `space` | Space | 0.55 | close/narrow at 0, deep/wide at 1 |
| `mix` | Mix | 0.50 | dry at 0, wet at 1, equal-power in between |
| `input_trim_db` | Input | 0 dB | -24 to +18 dB, smoothed |
| `output_trim_db` | Output | 0 dB | -24 to +12 dB, smoothed |
| `hold` | Hold | off | momentary or latched per setting; freezes selection/state safely |
| `sync` | Sync | off | free time or host musical time with missing-tempo fallback |
| `pitch_relation` | Pitch | Follow | Follow, Ratio, Scale, Free |
| `trail_mode` | Trails | Trails | Trails or Cut during bypass/organism change |
| `bypass` | Bypass | off | click-free dry path; obeys trail mode |

Root and Trace actions are commands, not continuously automatable parameters. Their visible state is
persisted separately. Advanced organism traits receive stable IDs before publication.

## 4. Living Memory

ECHOTROPH keeps the most recent 32 seconds of valid input after conditioning. It derives bounded
descriptors for level, change, band distribution, centroid, flatness, flux, age, and validity.
Useful memories arise from attacks, body gestures, slow drift, a continuity deadline, manual pin,
Hold, transport cues, and organism requests. A steady non-silent drone therefore keeps generating
fresh choices without fabricating a rapid event stream.

The X axis biases recent to deep history. The Y axis moves from stable, related selections toward
more contrasting and varied selections. Temper cannot permit silence, invalid history, future
samples, or an expiring pinned region. When a pin's underlying ring range must expire, the system
copies the bounded pin segment into a prepared pin slot or releases it with an explicit status and
crossfade; it never reads overwritten memory.

Visual nodes are a view of actual descriptor/memory records. Read arcs or highlights correspond to
real DSP selections delivered through a bounded lock-free visual event queue. Overflow reduces
visual detail only.

## 5. Organisms

### 5.1 Weave

Weave maintains up to eight related strands. Each strand loops a bounded remembered segment with
continuous seams, source-relative ratio, direction, energy normalization, and smooth pan. Phase
coupling attracts or weakly repels strand timing so recurrence braids and separates without raw
read-head jumps.

- Form: loose strands → strongly knotted phase relationships.
- Time: 20 ms fragments → 4 s phrases.
- Regen: rebroadcasts the braid through bounded input return.
- Traits: Strand count, Knot, Direction bias, Ratio spread.

### 5.2 Murmur

Murmur maintains up to 96 grains organized into at most eight families. Descendants migrate near a
parent memory; they do not pick unrelated random positions on every grain. Voice stealing fades
before reuse.

- Form: soft clouds → asymmetric particulate gestures.
- Time: 20–800 ms grain duration and related spawn spacing.
- Activity: 0.5–120 requested grains per second, capped by pool/quality.
- Traits: Family count, Mutation, Window shape, Reverse chance.

### 5.3 Graft

Graft joins the present to compatible or contrasting remembered donors. Live mode uses level-matched
equal-energy seams. Deep mode uses a phase-consistent spectral hybrid and reports its latency.

- Form: replace → alternate → layer/hybrid.
- Time: 40 ms–2 s donor segments or declared spectral frame scale.
- Temper: compatible donor/phase ownership → contrasting donor and deeper hybridization.
- Traits: Tissue, Live/Deep, Transient preserve, Donor relation.

### 5.4 Tide

Tide uses twelve related delay voices. Keyed drift moves them away from and back to declared
reconvergence anchors. Delay transitions select smooth Doppler, crossfade, or interpolated movement
according to rate; feedback maps to a stable decay target rather than an unsafe raw coefficient.

- Form: clustered returns → polymetric field.
- Time: 10 ms–8 s base time or musical multipliers.
- Space: energy-normalized pan and decorrelation after the protected mid.
- Traits: Return shape, Drift, Reconvergence, Damping.

### 5.5 Bloom

Bloom is a 16-line normalized feedback delay network with validated delay lengths, frequency-aware
decay, sparse velvet diffusion, bounded modulation, energy-normalized I/O vectors, and protected wet
mid. Freeze holds a slowly controlled tank-energy target and transitions in/out over 250–1000 ms.

- Form: sparse early structure → dense diffuse growth.
- Time: room scale and decay envelope.
- Regen: musically mapped decay/freeze approach, never an exposed unity coefficient.
- Traits: Density, Tone, Modulation, Freeze spill.

## 6. Organism and quality transitions

An organism change instantiates no resources on the audio thread. Prepared old/new paths crossfade
over 20–250 ms according to source and trail mode. Tail-bearing organisms may remain in a bounded
retiring slot. A second change during transition resolves deterministically by fading the least
audible retiring path; no unbounded chain of tails is retained. Quality changes occur only through
prepared configurations and report any latency change to the host at a safe boundary.

## 7. Root phrase looper

Root provides prepared capacities of 60, 120, or 300 seconds. Capacity allocation occurs outside
the audio callback and exposes memory cost before confirmation. Routing is pre-effect or post-effect.
Actions are Record, Play, Overdub, Stop, Erase, Undo, Reverse, and half/normal/double speed. Start and
stop may be free or quantized when valid host timing exists; absent timing falls back to free mode
with visible status.

One undo layer is preallocated with the selected capacity. Ordinary project state records Root
configuration and phrase presence but does not silently embed minutes of audio. Explicit loop export
and import use documented WAV files. A missing external phrase restores as a clear, silent Root state.

## 8. Trace gesture recorder

Trace records up to 60 seconds of timestamped changes to Memory, Temper, Activity, Form, Time,
Regen, Space, Mix, and declared organism traits. It supports record, play, loop, clear, and 0–200%
depth. Events are simplified outside the audio thread within a declared error tolerance and played
from fixed storage. Trace is additive in normalized modulation space after host automation and before
mapping/clamping; its contribution is visible. Commands and discrete safety/routing choices are not
recorded.

## 9. Scenes, A/B, MIDI, and state

A scene stores organism, all published parameters/traits, routing, seed, A/B snapshots, Trace,
accessibility preferences, and Root configuration. Scenes are original factory/user content in a
versioned JSON-based container with stable parameter IDs and optional binary sections. Unknown fields
survive a load/save cycle where practical. Corrupt or newer states fail safely and preserve dry audio.

Search uses name, tags, organism, and author; no network is required. A/B morph interpolates
continuous parameters using their semantic domain and switches discrete values at declared points
with normal transition rules. MIDI learn maps continuous controls and Hold; automation remains the
authoritative base and mappings are stored per scene or globally by explicit choice.

## 10. Accessibility and feedback

- normal text contrast is at least 4.5:1; state is never encoded only by color;
- hit targets are at least 36×36 logical pixels;
- 75–200% scale retains every essential control without overlap;
- tab order follows signal/performance order and focus is always visible;
- screen readers announce organism, control value/unit, pin/loop/trace/safety state, and errors;
- meters include hold values and text alternatives; rapidly changing values are rate-limited;
- Reduced Motion disables nonessential travel, particles, pulsing, and parallax.

## 11. Failure behavior

Non-finite input is replaced before entering memory or feedback and increments a rate-limited status
counter. Persistent unsafe energy invokes smooth bounded gain reduction, not an abrupt unexplained
mute. Empty memory uses current/most recent valid material or produces an explicit quiet wet path.
Allocation, import/export, and preparation failures leave the current audio configuration intact and
show a recoverable message outside the audio thread.

