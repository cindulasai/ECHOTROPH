# Research 02 — ECHOTROPH DSP Algorithms

**Verified:** 2026-08-15  
**Role:** Mathematical design and candidate parameters; binding behavior lives in the specs

## 1. Conventions

- `fs`: sample rate in Hz, 44.1-192 kHz.
- `S`: absolute input sample index since reset; increments exactly once per input frame.
- Audio: `float` at external/core boundaries; `double` for phases, time, filter design, and
  descriptor statistics.
- Stereo frames use explicit left/right or mid/side types; a mono source is never represented by a
  null second channel.
- Parameters are evaluated at sample offsets supplied by the host and smoothed according to their
  semantic class.
- All capacities and event/voice counts are fixed after `prepare()`.

## 2. Sample-causal living memory

### 2.1 Audio tape

The rolling tape stores 32 seconds of stereo input after conditioning. Capacity is rounded up to an
alignment-friendly integer, not exposed as a musical length. Each sample callback follows:

1. sanitize and condition input `x[S]`;
2. push `x[S]` to the tape;
3. update causal analysis due at `S`;
4. render organisms for `S` using only positions allowed at `S`;
5. advance `S`.

Fractional reads use an 8-tap polyphase windowed-sinc table with at least 2048 fractional phases,
generated during prepare and normalized for unity DC gain per phase. A requested source position is
clamped so the newest interpolation tap is no later than `S`; no interpolation kernel may obtain a
future sample. Linear and cubic modes may exist in benchmarks but are not release defaults.

Acceptance targets over supported sample rates:

- unity-rate passband magnitude error below 0.01 dB through 18 kHz at 48 kHz;
- fractional-delay magnitude error below 0.1 dB through 18 kHz at 48 kHz;
- no out-of-range read under randomized positions/rates and tape wrap;
- identical output for block sizes 1, 7, 64, 257, 1024, 8192, and irregular sequences.

### 2.2 Descriptor timeline

A causal 512-sample Hann analysis frame with 128-sample hop derives:

- RMS and peak;
- fast/slow envelope and signed envelope change;
- eight-band normalized log energy;
- spectral centroid and flatness;
- positive spectral flux relative to the previous frame;
- age and input-validity flags.

The analysis timestamp is the newest sample in the frame. It does not delay dry audio. Descriptor
storage is a fixed ring aligned to the 32-second tape.

Running robust location/scale statistics normalize change features. Salience is a bounded weighted
sum of positive flux, envelope change, spectral contrast, and time since the previous accepted
memory. Silence and invalid input cannot become salient merely because statistics collapse.

### 2.3 Continuity capture

Attack-only detection is rejected for Lyra. A memory opportunity occurs when any condition holds:

- salience crosses an adaptive threshold after hysteresis/refractory time;
- integrated low-rate spectral/envelope drift exceeds a threshold;
- the continuity deadline expires while valid non-silent audio continues;
- a host tick, manual pin, Hold, Root command, or organism-specific request requires a boundary.

The continuity deadline is 250-1500 ms from Activity/Time. This guarantees a stable drone continues
to populate memory without fabricating hundreds of identical events.

### 2.4 Bounded memory queries

An organism query specifies a blend of **near**, **deep**, **kin**, **contrast**, and **pinned**.
Rather than scanning every frame, a keyed sampler proposes at most 32 candidates from recency and
age strata. Each candidate receives:

`score = wr*recency + ws*salience + wk*similarity + wc*(1-similarity) + wp*pinned`

Weights are normalized and clamped. Similarity is the distance between normalized descriptor
vectors with level contribution capped so “same timbre at another touch level” remains related.
Stable mode selects from a softmax with low temperature; Feral raises temperature and contrast but
never selects invalid/silent frames. Candidate proposal and selection are keyed, so host block
partitioning cannot change the choice.

## 3. Deterministic living variation

A stateful random generator is allowed only for non-render tasks. Audio decisions use a stateless
64-bit mixing function keyed by:

`(project seed, organism ID, event ID, voice ID, property ID)`.

Smooth variation uses absolute-time lattice noise. Values at lattice points are keyed; adjacent
points are interpolated with a quintic smoothstep. This produces bounded smooth “living” motion
without iterative chaos, call-order dependence, or cross-platform divergence amplified by a
chaotic attractor. Each modulation stream declares minimum/maximum rate, range, and slew.

## 4. Flow detector

The old dual-envelope onset detector becomes one input to a multi-timescale flow state:

- 3/50 ms fast envelope for sharp changes;
- 80/400 ms body envelope for gestures;
- 1-8 s baseline for drone evolution;
- positive complex/spectral flux at descriptor hop rate;
- band-distribution distance for timbral movement.

The complex-domain onset research by Duxbury et al. motivates using both magnitude and phase change
instead of energy alone. The first vertical slice may begin with envelope and band-flux components,
but its interface and tests must include steady-drone continuity before a spectral detector lands.

## 5. Weave algorithm

Weave owns a fixed pool of eight strands. A strand stores memory anchor, loop length, phase, playback
ratio, direction, amplitude, pan, age, and transition state.

- Loop length: 20 ms to 4 s, derived from Time and descriptor boundaries.
- Window: complementary sqrt-Hann head/tail with overlap selected to keep summed power stable.
- Ratio in Follow mode: `2^(cents/1200)`, centered at unity; Feral widens cents and reverse chance.
- Ratio mode may draw from declared just ratios but never quantizes the source's absolute pitch.
- New anchors use a living-memory query. Changes crossfade old/new reads; a read head never jumps.

The “braid” is a control-rate phase-coupling model. Every 16 samples, strand phase velocities
receive a bounded coupling term derived from pairwise phase difference. Positive Knot attracts
periodic alignment; high Temper mixes weak attraction and repulsion. Coupling changes phase speed,
not source pitch beyond the declared Spread limit. Interpolated control values avoid zippering.

Tests measure loop-boundary residual, strand energy normalization, phase reconvergence, ratio
accuracy, reverse transitions, memory pin behavior, and sustained-input output coverage.

## 6. Murmur algorithm

Murmur uses at most 96 grains grouped into at most eight families. A family has a parent descriptor,
event ID, memory trajectory, pitch center, pan center, and remaining descendants.

- Grain duration: 20-800 ms.
- Spawn rate: 0.5-120 grains/s, capped by pool and CPU quality mode.
- Window: sqrt-Hann, Tukey, or asymmetric attack/release selected continuously by Form.
- Families choose one parent by query; descendants migrate locally instead of choosing unrelated
  random offsets every grain.
- Mutation can choose a contrast donor, reverse direction, or widen source-relative cents.
- Pan is equal-power; family pan moves smoothly and decorrelation occurs after summation.

Keyed event intervals may use an exponential distribution, but the next absolute spawn sample is
computed from event identity and retained as a sample timestamp. Density automation re-evaluates
future scheduling without emitting catch-up bursts.

Tests include population bounds, expected-rate confidence intervals, window energy, family
cohesion, pitch/rate accuracy, silence behavior, seed repeatability, and no click when voices are
stolen. Stealing always fades an existing voice before reusing its slot.

## 7. Graft algorithm

### 7.1 Live path

Live Graft chooses descriptor-aligned donor segments and joins them to current audio with matched
RMS, optional polarity choice, and 5-80 ms equal-energy seams. Segment duration is 40 ms to 2 s.
The join can replace, alternate, or layer according to Tissue. A donor change always has two active
read states during its seam; raw memory jumps are forbidden.

### 7.2 Deep path

Deep Graft uses a fixed-overlap STFT and reports its actual latency. Candidate baseline: 1024-sample
analysis at 48 kHz with 256-sample hop, scaled by sample rate to maintain time resolution. Live and
donor spectra are independently phase-tracked.

Magnitude interpolation is geometric above the noise floor to avoid excessive energy:

`|Y_k| = exp((1-t) ln(|L_k|+eps) + t ln(|D_k|+eps)) - eps`

Phase propagation follows the live trajectory for stable partials and the donor trajectory for
bins dominated by donor energy, with frequency-smoothed crossfades around ownership transitions.
Transient frames reduce spectral graft depth and can use the Live seam to preserve attacks.

Signalsmith Stretch is the leading reusable pitch/time candidate for the donor path. It is adopted
only after proving no process-time allocation at configured limits, correct reset/latency, bounded
work, automation behavior, and block adapter invariance.

## 8. Tide algorithm

Tide uses twelve fixed delay voices with per-voice delay, gain, pan, damping, and keyed drift. Base
time is 10 ms to 8 s. Synced voices use a musical anchor plus a declared multiplier table; free
voices derive related durations without repeating a short four-tap pattern.

Drift curves are constructed to equal zero at reconvergence anchors. Between anchors, keyed spline
lobes move each voice by a bounded amount, so the field audibly wanders and returns. Delay changes
select between smooth Doppler movement, two-head crossfade, or stride interpolation according to
the requested rate and musical intent; the transition policy is tested for pitch smear and combing.

Feedback uses an orthogonal mixing stage, DC block, per-voice high/low damping, and energy-aware
gain. Regen maps to a stable decay time rather than a raw coefficient. Feral can introduce short
energy-growth gestures, but the controller brings total loop energy back to its declared envelope.

## 9. Bloom velvet-network FDN

Bloom uses a 16-line feedback delay network with a normalized Hadamard transform. Delay lengths are
selected at prepare time from validated mutually coprime/prime candidates distributed across the
requested time span; “nearest odd” is explicitly insufficient.

For delay `Di` samples and target band RT60 `T60(f)`, the target loop magnitude is:

`gi(f) = 10^(-3 * Di / (T60(f) * fs))`.

Low/mid/high decay targets derive stable per-line damping filters. Size changes transition delay
states rather than continuously sweeping every line. Small bounded modulation prevents static
metallic modes without creating obvious chorus.

Sparse velvet-noise diffusers increase early and late echo density. Pulse positions/signs are fixed
for a seed during prepare/state change, never regenerated per block. Density follows published
perceptual research and is confirmed by echo-density and listening tests. Left/right input and
output vectors are energy-normalized and decorrelated; a protected mid component preserves mono.

Freeze estimates tank energy and holds a slowly damped target instead of assigning feedback 1.0.
Input during freeze is off or attenuated by an explicit Spill control. Release returns decay over
250-1000 ms without a gain step.

Bloom tests measure RT60 error per octave band, echo-density growth, modal coloration, energy
boundedness, modulation sidebands, stereo correlation, mono sum, freeze drift, CPU, and tail report.

## 10. Mono-safe stereo

Input converts to mid/side. Mono input begins with zero side. Organism voices create side through
equal-power spatial placement and two decorrelated sparse diffusion paths. The direct/identity
component remains in mid. Width scales side only after a correlation guard; negative correlation
or excessive mono loss reduces width smoothly.

Required measurements:

- a mono source summed from stereo output retains the wet mid within 0.5 dB when Width is nominal;
- no polarity inversion or channel imbalance on a centered impulse;
- interchannel correlation decreases with Width without a >0.5 dB broad spectral tilt;
- bypass and Mix=0 reproduce dry input within numeric tolerance and declared latency alignment.

## 11. Feedback and output safety

Every recirculating path contains:

1. high-pass/DC blocking;
2. frequency-shaped loss derived from a decay-time target;
3. smoothed energy estimate and maximum growth envelope;
4. differentiable saturation or gain control at a documented threshold;
5. finite-value replacement and a latched diagnostic counter.

The output guard is a last resort, not a loudness effect. Candidate designs compare a 2×/4×
oversampled smooth saturator with compatible ADAA approaches. The selected design must keep normal
material below threshold sample-identical, limit pathological output, and meet aliasing/CPU tests.
No “true peak” claim is made without oversampled measurement and a defined ceiling.

## 12. Global tone, mix, and ducking

- Tone is a tilt/shelving pair plus optional resonant low-pass in the inspector; all filters use
  stable topology-preserving or well-tested biquad coefficient transitions.
- Mix starts with equal-power gains. A slow correlation estimate may reduce correlated center gain
  by up to 3 dB; normalization is bounded and bypassed at fully dry/wet endpoints.
- Optional ducking keys from conditioned dry input with separate attack/release and a maximum
  attenuation of 18 dB. It is a visible advanced control, not hidden preset compensation.

## 13. Root looper

Capacity choices are 60, 120, or 300 seconds and are allocated/armed on a non-audio thread before
record. The audio callback receives a fixed prepared storage view. At 192 kHz stereo float, UI shows
the actual memory implication before changing capacity.

Record/play/overdub transitions are sample-timestamped. Loop seams use a short circular crossfade
that preserves loop length. Reverse and rate changes use dual-head transitions. Undo stores the
last overdub delta in a separately prepared buffer. When unarmed, Record cannot allocate or block.

## 14. Trace gesture recorder

Trace stores fixed-rate parameter points in a fixed buffer, not audio. It records normalized values
and sample timestamps for declared performance parameters. Playback interpolates monotonically
where appropriate and applies a visible bipolar/unipolar offset after host automation but before
DSP smoothing. Host transport jumps reset the Trace cursor deterministically. Discrete controls are
excluded from interpolation and emit explicit events.

## 15. Test and listening evidence

### Objective layers

- analytic unit tests for filters, windows, interpolation, ratios, matrices, and decay laws;
- randomized property tests for finite/bounded output, capacity, wrap, causality, and reset;
- metamorphic tests for block partition, channel swap, gain scaling in linear regions, seed, and
  real-time/offline equivalence;
- spectral tests for aliasing, pitch accuracy, coloration, decay, and modulation sidebands;
- transient residual tests around every discontinuous operation;
- allocation/lock guards and worst-case event/voice/CPU benchmarks;
- parameter/state/transport fuzz and long feedback/automation soak.

### Listening layers

- Level-match revisions to within 0.1 dB integrated loudness over the comparison region.
- Use multiple stimuli: real Lyra, voice, percussion, guitar, noise, impulse, and silence.
- Blind pairwise comparisons answer one question at a time: seam quality, density, pitch identity,
  spatial stability, feedback playability, or preference.
- Store render revision, parameters, source license/consent, listener notes, and decision.
- A self-generated golden only proves that code did not change unexpectedly.

## 16. Primary sources

- Jot & Chaigne, [Digital Delay Networks for Designing Artificial Reverberators](https://aes2.org/publications/elibrary-page/?id=5663).
- Duxbury et al., [Complex Domain Onset Detection for Musical Signals](https://www.dafx.de/paper-archive/2003/pdfs/dafx81.pdf).
- Alary et al., [Velvet Noise Decorrelator](https://dafx.de/paper-archive/2017/papers/DAFx17_paper_96.pdf).
- Schlecht et al., [Optimized Velvet-Noise Decorrelator](https://dafx.de/paper-archive/2018/papers/DAFx2018_paper_23.pdf).
- Fagerström et al., [Velvet-Noise Feedback Delay Network](https://dafx.de/paper-archive/2020/proceedings/papers/DAFx2020_paper_23.pdf).
- Signalsmith Audio, [The Design of Signalsmith Stretch](https://signalsmith-audio.co.uk/writing/2023/stretch-design/).
- Signalsmith Audio, [Stride-Interpolated Delay](https://signalsmith-audio.co.uk/writing/2021/stride-interpolated-delay/).
- Mutable Instruments, [Clouds open-source firmware and license](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/open_source/).
- SOMA Laboratory, [Lyra-8 manual](https://somasynths.com/wp-content/uploads/2020/11/LYRA-8_manual_Eng_V2_1.pdf).
