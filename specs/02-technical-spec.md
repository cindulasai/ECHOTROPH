# ECHOTROPH Technical Specification

**Status:** Binding engineering contract  
**Baseline:** C++20, CMake 3.25+, JUCE 8.0.13 pinned  
**Targets:** macOS/Windows VST3; macOS AUv2; offline renderer and optional development app  
**Audio rates/layouts:** 44.1–192 kHz; mono, stereo, mono-in/stereo-out; blocks 0–8192

## 1. Architecture

The audio domain is independent of JUCE. The framework layer translates host buses, timing,
automation, state, and accessibility into stable domain types. The offline renderer executes the
same `EchotrophEngine` used by the plug-in.

```text
CMakeLists.txt
cmake/                    dependency pins, warnings, sanitizers, packaging helpers
LICENSE                   AGPL-3.0-or-later text
THIRD_PARTY_NOTICES.md
src/
  core/                   fixed containers, math, interpolation, time, safety, random fields
  analysis/               envelopes, filter bank/STFT descriptors, flow detector
  memory/                 causal tape, descriptor ring, bounded query, pins
  organisms/              interface, Weave, Murmur, Graft, Tide, Bloom, transitions
  performance/            Root and Trace
  engine/                 parameters, routing, global chain, state model, EchotrophEngine
  plugin/                 JUCE processor/editor, APVTS bridge, host timing/state
  ui/                     native-vector components, model/event bridge, accessibility
tools/
  render/                 echotroph_render command-line renderer
  fixtures/               deterministic fixture generator; no release factory content
tests/
  unit/                   primitive/algorithm contracts
  property/               partition, causality, boundedness, parameter/state fuzz
  integration/            engine, renderer, state, transitions
  plugin/                 processor/layout/state/automation tests
  listening/              manifest, level matching, measurement and report tooling
  allocation/             audio-thread allocation/lock guard
docs/
  manual/                 user and build documentation
  evidence/               generated locally; release archives contain signed reports
packaging/                 macOS and Windows definitions
```

Static libraries are `echotroph_core`, `echotroph_analysis`, `echotroph_memory`,
`echotroph_organisms`, `echotroph_engine`, and `echotroph_ui`. Only `echotroph_plugin` and the UI
bridge may link JUCE. Tests link Catch2 in non-release builds. The first implementation writes DSP
in-project; Signalsmith Stretch or any other external engine is optional behind a provenance gate.

## 2. Core audio API and causality

```cpp
namespace echotroph {
using SampleIndex = std::int64_t;

struct PrepareSpec {
    double sampleRate;
    std::uint32_t maximumBlockSize;
    std::uint32_t inputChannels;
    std::uint32_t outputChannels;
    Quality quality;
};

struct SampleFrame { float left; float right; };

class EchotrophEngine {
public:
    void prepare(const PrepareSpec&, PreparedResources&&);
    void reset(ResetReason) noexcept;
    void setTimeline(const EventSpan&, const TransportTimeline&) noexcept;
    void process(const AudioBlockView& input, AudioBlockView output) noexcept;
    [[nodiscard]] LatencySamples latency() const noexcept;
    [[nodiscard]] TailSamples tail() const noexcept;
};
}
```

Inside `process`, every sample follows this order:

1. obtain and finite-sanitize the current input sample;
2. apply scheduled parameter/transport events at that absolute sample;
3. update causal envelopes/descriptors whose newest timestamp is the current sample;
4. push only the current conditioned sample into the rolling tape;
5. make bounded event decisions keyed by absolute sample/event identity;
6. render organism reads whose maximum readable tape index is the current pushed sample;
7. process return, DC protection, safety gain, dry/wet, and output trim;
8. publish bounded visual/status events without waiting.

Writing a whole input block before rendering that block is prohibited. The tape exposes
`latestReadableIndex()` and rejects reads greater than it. Tests alter all samples after index `k`
and require outputs through `k` to remain equivalent.

## 3. Units, interpolation, and time

Domain types distinguish `Samples`, `Seconds`, `Hertz`, `Decibels`, `Normalized`, `Cents`, and
`Ratio` at public boundaries. Conversion functions validate finite values and clamp only where the
contract declares it.

- delay/memory reads use a bounded 8-tap, 32-phase windowed-sinc table for quality mode and a
  documented cubic fallback for economy mode;
- table phases interpolate continuously; indices use floor-based history convention where delay
  zero addresses the most recently pushed sample;
- equal-power crossfades use square-root or trigonometric complementary gains;
- parameter smoothing is specified in milliseconds and recalculated at prepare; discrete controls
  use transition managers, never scalar smoothing;
- host musical time is converted into an absolute-sample timeline before the inner loop; missing or
  discontinuous host state is explicit.

## 4. Fixed resources and real-time rules

`prepare` allocates every tape, descriptor, voice, delay line, transition slot, visual queue, state
scratch area, Root/Trace buffer, and FFT object needed for the selected configuration. Audio code is
`noexcept` and performs no heap allocation/deallocation, mutex/condition-variable operation, file or
network I/O, logging, locale/string work, OS call, waiting, or unbounded scan.

Declared hard bounds:

| Resource | Bound |
|---|---:|
| rolling tape | 32 seconds × two channels at current rate |
| descriptor hop | 128 samples scaled to approximately 2.67 ms at 48 kHz |
| descriptor candidates per query | 32 |
| pinned copies | 8 × maximum 4 seconds × two channels |
| Weave strands | 8 |
| Murmur grains/families | 96 / 8 |
| Tide delay voices | 12 |
| Bloom delay lines | 16 |
| active organism paths | current + one incoming + one retiring tail |
| Trace duration/events | 60 seconds / prepared fixed event capacity |
| visual events | fixed SPSC queue; overflow drops/coalesces visuals only |
| block size | 8192 samples; larger blocks are chunked without allocation |

Root storage is opt-in prepared memory. At 192 kHz stereo float, 300 seconds costs about 439 MiB
per layer; one undo layer approximately doubles that. The UI must disclose the calculated cost.

## 5. Determinism and variation

Audio randomness uses a documented stateless 64-bit mixer keyed by `(seed, organism, event,
voice, property)`. Event IDs derive from absolute sample time and deterministic per-time ordinals,
not process-call count. Smooth variation uses absolute-time lattice values with quintic interpolation.

Bit identity across compilers is not promised. Acceptance uses declared absolute/relative numeric
tolerance plus perceptual/spectral comparison. Within one supported build/platform, partitioned
renders must meet tight sample tolerance. Denormal handling and floating-point mode are set at the
processor boundary and recorded in evidence.

## 6. Memory analysis and query

The analysis path implements the causal behavior in Research 02:

- fast 3/50 ms envelope, body 80/400 ms envelope, and 1–8 s adaptive baseline;
- 512-sample causal Hann descriptor frame at 128-sample hop;
- RMS/peak, signed envelope change, eight-band normalized log energy, centroid, flatness, positive
  flux, age, and validity;
- robust rolling location/scale normalization with collapse guards;
- hysteresis, refractory time, integrated drift, and 250–1500 ms continuity deadline.

The query proposes at most 32 candidates from age strata, then scores normalized recency, salience,
descriptor similarity/contrast, and pin priority. Stable/feral changes a bounded selection
temperature. Empty or silent history cannot win a query. All descriptor and tape indices share an
absolute sample epoch so wrap and transport relocation cannot alias old material.

## 7. Organism interface

```cpp
struct OrganismContext {
    const LivingMemoryView& memory;
    ParameterFrame parameters;
    TransportFrame transport;
    SampleIndex sample;
};

class Organism {
public:
    virtual ~Organism() = default;
    virtual void prepare(const PrepareSpec&, OrganismResources&) = 0;
    virtual void reset(ResetReason) noexcept = 0;
    virtual SampleFrame processSample(SampleFrame live,
                                      const OrganismContext&) noexcept = 0;
    virtual LatencySamples latency() const noexcept = 0;
    virtual TailSamples tail() const noexcept = 0;
};
```

Actual hot-path dispatch may use `std::variant`/static visitation; the contract is conceptual and
does not require virtual calls. Every organism documents its maximum work, transition behavior,
latency, tail, silence behavior, and parameter domains. Details are binding in the functional spec
and Research 02.

## 8. Global chain and safety

Input conditioning order: finite guard → trim smoothing → optional DC blocker → soft headroom stage.
Output order: organism return → feedback DC/energy control → protected-mid stereo composition →
equal-power mix → safety gain → output trim → final finite guard.

The safety controller has separate peak and energy detectors, program-dependent attack/release, a
default true-sample-aware ceiling target no higher than -1 dBFS, and a hard finite fallback. It
publishes gain reduction and trigger reason. Normal passages below the threshold pass at unity;
tests bound spectral/dynamic alteration. Safety is never used to excuse an internally unstable
organism.

Mono-safe width uses `wetL=M+S` and `wetR=M-S`, with a protected `M` contribution and a correlation
guard that smoothly reduces only unsafe side energy. AA-002 requires no more than 0.5 dB protected
wet-mid loss in mono sum across the declared corpus.

## 9. Parameters and automation

The processor converts host parameter changes into sample-offset events. Events are sorted by
offset and stable ID before processing. A fixed queue carries only changes within prepared bounds;
dense excess is deterministically coalesced per continuous parameter at the same sample. The
functional spec defines initial stable IDs.

Host automation is the base value. Trace adds bounded normalized modulation. MIDI learn modifies
the same user gesture layer and records host gestures through JUCE's parameter protocol. Mapping,
smoothing, clamping, and display transformations share one `ParameterDescriptor` table to avoid UI,
state, and DSP drift.

## 10. State and scene schema

State uses a versioned binary envelope with UTF-8 JSON metadata and optional checksum-protected
binary sections. It begins with magic `ECTR`, schema major/minor, byte counts, and CRC32C. Parsing
occurs outside the audio callback into a validated immutable `PendingState`; the audio thread swaps
only prepared scalar/fixed structures at a safe boundary.

Required metadata includes product/schema version, parameter ID/value pairs, organism traits,
seed, sync/pitch/trail/routing, A/B snapshots, Trace metadata/events, Root capacity/configuration and
audio-presence reference, accessibility preferences, and provenance for factory scenes. Migrations
are pure functions with fixtures for every supported version. Unknown parameters are preserved in an
extension map; unknown mandatory major versions leave the running state unchanged and report error.

Root audio is stored only by explicit project-embedding/export policy. Default host state stores an
external asset reference plus content hash and a clear missing-media policy.

## 11. UI boundary

The editor reads immutable snapshots and bounded events from an SPSC bridge. It never calls DSP
objects directly. Painting, animation, file dialogs, preset indexing, waveform generation, and
accessibility announcements remain on non-audio threads. The UI is native JUCE vector drawing with
no web runtime. Custom components provide `AccessibilityHandler`, keyboard focus, value interfaces,
hit geometry, and 75–200% layout tests.

Visual event types include `MemoryAccepted`, `MemoryRead`, `PinChanged`, `SafetyGain`, `RootState`,
`TraceState`, and rate-limited meters. Every visual is causally downstream of an actual state event.

## 12. Offline renderer

`echotroph_render` accepts WAV/AIFF input, output path, scene/state, seed, optional tempo map,
automation event file, requested output layout, and block partition pattern. It emits audio plus a
JSON report containing revision, configuration, latency/tail, peak/RMS/LUFS where available, finite
status, safety activity, CPU ratio, memory choices, and hashes. It is the basis of deterministic,
causality, corpus, soak, and listening workflows; it does not use the plug-in wrapper.

## 13. Test and evidence strategy

Each production change starts with a meaningful failing Catch2 test. Required suites:

- **unit:** units, fixed containers, interpolators, filters, descriptors, queries, modulation,
  windows, delay transitions, FDN math, state migration;
- **property/metamorphic:** block partitions `{1, fixed, irregular, zero insertion}`, future-sample
  mutation, seed repeat, channel swap, gain scaling, rate scaling, parameter/state fuzz;
- **real-time:** allocator and lock interception around prepared process calls; bounded event and
  visual overflow; callback deadline histograms;
- **safety:** silence, impulses, DC, denormals, clipped/noisy/non-finite input, maximum feedback,
  rapid automation, two-hour soaks;
- **audio:** seam residual, ratio/delay accuracy, grain population, RT60/octave error, echo density,
  correlation/mono sum, latency/tail measurement;
- **integration:** renderer/engine parity, save/reload/migration, transitions, Root/Trace, missing
  tempo/media, editor lifetime independence;
- **platform:** pluginval strictness 10, auval, component inspection, supported host sessions,
  accessibility screen-reader scripts;
- **listening:** gain-matched randomized renders across sustained Lyra, voice, percussion, guitar,
  synth, noise, silence, impulse, and adversarial fixtures.

Golden outputs may detect regressions only. Quality decisions record hypothesis, stimuli, settings,
level matching, listeners, measurements, decision, and revision.

## 14. Performance gates

Reference machines are recorded in release evidence. Initial engineering targets at 48 kHz, stereo,
512-sample blocks, default scene, UI closed:

- average processing below 5% of one reference performance core per instance;
- callback p99 below 25% of available block duration and maximum below 70% during declared stress;
- visual thread cannot change rendered samples or callback deadline distribution materially;
- base engine memory below 64 MiB excluding explicitly prepared Root and pin capacity;
- no callback allocation/lock event in instrumented tests;
- offline renderer at least 10× real time for default Weave on the reference CI worker.

These are planning targets until measured. If an organism misses a target, quality modes must reduce
bounded work without changing parameter/state identity; the release report publishes actual figures.

## 15. Dependency and provenance gate

Every dependency is pinned by tag/commit and recorded with upstream URL, author, license, included
files, checksums where practical, modifications, purpose, and distribution obligations. A DSP
dependency additionally passes process-time allocation, reset, latency/tail, block partition,
non-finite, CPU, and gain-matched listening tests against the local baseline. Failure retains the
original implementation. No proprietary SDK is required to build the DSP or VST3 artifact.

