# ECHOTROPH Product Design

**Status:** Approved direction; specification baseline  
**Date:** 2026-08-15  
**Product:** ECHOTROPH  
**License:** AGPL-3.0-or-later  
**Primary instrument:** SOMA Lyra-8 through an audio interface

## 1. Product promise

ECHOTROPH is a living-memory audio effect. It listens for change inside sustained sound,
remembers musically distinctive moments, and grows them into micro-loops, grain swarms,
spliced hybrids, drifting delay structures, and diffuse spaces. It is intended to cover the
performance jobs of a granular looper pedal while remaining an original instrument rather than
a software copy of any hardware.

The default experience is designed for a Lyra-8: connect the synth to an interface, insert the
plug-in, select an organism, and move one central surface from recent/stable to deep/feral. A
useful transformation must be reachable in under sixty seconds.

## 2. Experience principles

1. **Sustained sound is first-class.** Capture never depends solely on note attacks.
2. **The source keeps its identity.** Default pitch motion is relative, not Western-quantized.
3. **Few controls, deep response.** Performance macros expose musical intent; advanced traits
   remain available without dominating the first view.
4. **The picture tells the truth.** Every memory node, arc, and bloom represents real DSP state.
5. **Wildness is recallable.** Living variation is deterministic for a seed and timeline.
6. **Feedback is playable, not frightening.** Growth can approach instability while output and
   internal energy remain bounded.
7. **Open source is part of quality.** Algorithms, tests, build instructions, modifications, and
   provenance remain inspectable.

## 3. Product boundaries

### In version 1

- VST3 on macOS and Windows; AUv2 on macOS.
- Mono-in/stereo-out and stereo-in/stereo-out processing.
- Five original effect organisms sharing one flow-aware memory.
- Root phrase looper, Hold, deterministic variation, and gesture recording.
- Original factory scenes, A/B snapshots, morphing, MIDI learn, and host automation.
- A resizable, keyboard-operable, screen-reader-described native interface.
- Offline render and analysis tools that exercise the same DSP as the plug-in.

### Not in version 1

- Microcosm, Strymon, or other factory preset reproduction.
- A copy of another product's algorithm count, modes, control labels, or visual layout.
- AAX, VST2, mobile, cloud accounts, telemetry, or online activation.
- A promise of sample-identical behavior to proprietary hardware.
- Automatic mastering or a limiter that hides unsafe preset design.

## 4. The living-memory model

ECHOTROPH maintains a sample-causal rolling memory and a lower-rate descriptor timeline. Every
descriptor frame records recent level, multi-band energy, change, brightness, and age. A salience
score favors moments that are new relative to the recent flow, but a periodic continuity rule
also records slowly evolving drones when novelty is low.

Organisms ask the memory for material by intent rather than raw offset:

- **Near:** favor the most recent sound.
- **Deep:** favor older, salient memories.
- **Kin:** favor material similar to the current spectrum and energy.
- **Contrast:** favor material unlike the current flow.
- **Pinned:** use the performer's chosen memory node until released.

The audio thread pushes and renders one sample timeline in causal order. A host block is only a
container; it cannot expose later samples to earlier output. This makes output independent of
fixed, single-sample, or irregular host block partitioning.

## 5. Effect organisms

Organisms are continuous instruments, not banks of four hidden presets. All use the common
performance controls, while an optional inspector exposes three organism-specific traits.

### 5.1 Weave — phase-coupled memory braid

Weave forms two to eight windowed playback strands from salient regions. Strand lengths are
related but not identical; their phases attract and repel so recognizable loops periodically
align, separate, and recombine. Playback ratios remain source-relative by default. Stable settings
favor adjacent memory and rational phase relationships; feral settings widen memory selection,
reverse strands, and introduce bounded ratio drift.

Specific traits: **Strands**, **Knot** (phase coupling), **Spread** (ratio/time divergence).

### 5.2 Murmur — migrating grain society

Murmur emits grains in related clusters rather than as independent random points. Each cluster
inherits a parent memory, then descendants migrate through memory time, duration, pan, and pitch.
Kinship keeps a cloud coherent; mutation introduces contrast memories and reversals. Sustained
input produces activity through the continuity scheduler even when no onset occurs.

Specific traits: **Family** (cluster cohesion), **Grain**, **Migration**.

### 5.3 Graft — live/past hybridization

Graft joins the envelope and timing of current audio with remembered fragments. In Live mode it
uses click-free time-domain segment grafts. In Deep mode a bounded-latency spectral path can
interpolate magnitudes while maintaining phase continuity, creating a sound that is neither a
simple splice nor a generic freeze. Temper determines whether the graft is recognizable or
radically hybridized.

Specific traits: **Donor** (kin/contrast), **Seam**, **Tissue** (time/spectral blend).

### 5.4 Tide — returning polymetric delay field

Tide places delay voices on a musical anchor while giving each a slightly different recurrence
cycle. Voices drift away and periodically reconverge instead of repeating a short static pattern.
Delay changes use artifact-aware transitions, feedback is frequency-shaped, and stereo movement
preserves a strong mono mid signal.

Specific traits: **Current** (drift), **Return** (reconvergence), **Depth** (feedback color).

### 5.5 Bloom — velvet-network spatial growth

Bloom begins as audible reflections and grows into a high-density space using an orthogonal
feedback delay network augmented by sparse velvet-noise diffusion. Its memory send can emphasize
live sound, selected memories, or organism output. Freeze preserves energy with damping instead of
blindly setting feedback to unity. Bloom is both a selectable organism and the shared Space stage;
the two roles use separate state to avoid accidental feedback coupling.

Specific traits: **Chamber** (time scale), **Canopy** (diffusion), **Air** (decay tilt).

## 6. Performance controls

### Always visible

| Control | Meaning |
|---|---|
| Memory | Recent/live at 0; older salient material at 100 |
| Temper | Stable/recognizable at 0; feral/transformative at 100 |
| Activity | Event/voice population and probability |
| Form | Articulation: discrete/edged to continuous/diffuse |
| Time | Free milliseconds or host-synchronized musical period |
| Regen | Persistence and safe internal recirculation |
| Space | Send to the independent Bloom spatial stage |
| Mix | Constant-power dry/effect balance with compensated center |

### Output strip

Input trim, low/high tone tilt, stereo width, output trim, bypass with trails, and a visible safety
indicator. The safety indicator reports actual gain management; it is never a decorative meter.

### Pitch relationship

Default **Follow** uses unison plus cents-scale movement around the source. **Ratio** adds just
ratios without forcing an absolute key. Optional **Scale** and **Free** modes are explicit advanced
choices. Pitch modes never assume Lyra-8 is tuned to A=440 or twelve-tone equal temperament.

## 7. Root looper and Trace gestures

**Root** records a stereo phrase before or after the effects. It supports record/play/overdub,
one-level undo, reverse, half/double speed, free or bar-quantized length, and a configurable
60/120/300-second maximum selected before allocation. Default capacity is 120 seconds at the
current sample rate. Loop audio is not silently embedded in DAW state; export and missing-audio
status are explicit.

**Trace** records up to sixty seconds of control movement, especially the Memory/Temper surface.
It can play once, loop, or follow host bars. Host automation remains the base value; Trace applies
a visible bounded modulation offset. Clear, overdub, and depth controls prevent hidden movement.

## 8. Interface design

The interface is compelling through direct cause and effect, not manipulative reward loops.

```text
┌──────────────────────────────────────────────────────────────────────────┐
│ ECHOTROPH  Scene ▾  ‹ ›  A  MORPH  B  Undo  Seed  CPU  Settings        │
├──────────────┬─────────────────────────────────────┬─────────────────────┤
│ ORGANISMS    │ LIVING MEMORY                       │ GROWTH              │
│              │                                     │                     │
│ ● Weave      │  recent ─────────────────── deep    │ Activity   Form     │
│ ○ Murmur     │  salient memories • • ● •           │ Time       Regen    │
│ ○ Graft      │  active read arcs  ╲│╱              │ Space      Mix      │
│ ○ Tide       │                                     │                     │
│ ○ Bloom      │  Stable                          Feral│ Tone / Width / Out  │
│              │  [two-axis performance surface]     │ Traits ▸            │
├──────────────┴─────────────────────────────────────┴─────────────────────┤
│ ROOT  ● Record  Play  Undo  Reverse  Length   TRACE ●  Loop  Depth     │
└──────────────────────────────────────────────────────────────────────────┘
```

### Living Memory visualization

- The horizontal energy ribbon is a decimated view of captured time.
- Memory nodes represent descriptor frames available for selection; size is salience, shape is
  source type, and position is age.
- Curves show actual organism reads and fade when voices end.
- Clicking a node pins it. Arrow keys move among nodes; Enter pins; Escape releases.
- The performance surface controls Memory on X and Temper on Y. Separate numeric labels and
  keyboard editing make both axes accessible.

### Visual system

- Near-black charcoal foundation, warm bone text, cyan memory, amber activity, orchid feral, and
  moss secondary accents. State also changes shape/line pattern, never color alone.
- Vector geometry and shaped text; no baked text images and no skeuomorphic pedal enclosure.
- Motion targets 60 fps when active and drops to 30/15 fps under load. Reduced Motion replaces
  travel/oscillation with opacity and a static heatmap at 5 fps.
- Text contrast is at least 4.5:1, non-text state contrast at least 3:1, and minimum interactive
  bounds are 36×36 logical pixels.

### Progressive disclosure

The performance page contains everything needed on stage. The Traits inspector exposes expert
parameters for the selected organism. Settings contains quality, motion, MIDI, paths, diagnostics,
and licenses. No essential sound control is buried in Settings.

## 9. Signal flow

```text
Input -> conditioning -> sample-causal living memory -> selected organism
   |                                                -> organism wet
   +-----------------------------------------------> dry alignment

organism wet -> tone -> shared Bloom space -> width/mono guard -> safe regen return
dry + wet -> constant-power mix -> output trim/safety -> output

Root pre mode:  record/play between conditioning and memory
Root post mode: record after mix and add before output trim
Trace:          modulates declared controls; never writes audio
```

## 10. Safety and failure behavior

- Invalid/NaN input or state is sanitized locally and increments a non-real-time diagnostic.
- Regeneration uses DC blocking, frequency-dependent damping, energy tracking, and a smooth
  saturating guard; no raw feedback coefficient above unity is exposed.
- Abrupt memory, organism, quality, speed, or direction changes crossfade with an operation-specific
  duration verified by transient tests.
- If optional Deep processing cannot prepare, Live processing remains available and the UI explains
  the fallback.
- If Root memory cannot be allocated, effects remain available and recording is disabled visibly.
- Visual FIFO overflow drops visual events only; audio never waits for the interface.

## 11. Quality gates

1. A real Lyra-8 corpus includes drones, touch attacks, low-output passages, distorted feedback,
   noise, tuning drift, silence, and abrupt volume changes.
2. Each organism passes causal/block-partition, finite-output, bounded-energy, silence, DC, click,
   mono-sum, sample-rate, parameter-fuzz, reset, and deterministic-seed tests.
3. Gain-matched listening sessions compare algorithm revisions and open-source benchmarks without
   attempting to recreate protected factory presets.
4. First-use tests require at least 8 of 10 new users to create and save a useful Lyra texture in
   under three minutes, with the first audible transformation in under sixty seconds.
5. Accessibility checks cover full keyboard operation, VoiceOver/Narrator labels, high contrast,
   color-blind state distinction, 75-200% scaling, and Reduced Motion.
6. Release candidates pass sanitizers, the audio-thread allocation guard, pluginval level 10,
   auval, host save/restore/automation sessions, and a minimum two-hour feedback/automation soak.

## 12. Delivery slices

1. **Foundation:** build, sample-causal memory, descriptor flow, offline renderer, safety tests.
2. **Vertical instrument:** Weave, essential performance UI, VST3/AU wrapper, one Lyra scene.
3. **Memory society:** Murmur and Graft plus higher-quality pitch/spectral infrastructure.
4. **Time and space:** Tide and Bloom with mono-safe stereo and objective decay/echo-density tests.
5. **Performance memory:** Root, Trace, Hold, A/B morph, presets, MIDI, accessibility completion.
6. **Release:** platform packaging, host matrix, real Lyra evaluation, manuals, notices, and source.

Each slice must leave a demonstrable, testable instrument. Later breadth cannot waive an earlier
quality gate.
