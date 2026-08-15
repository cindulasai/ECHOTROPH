# Research 01 — Lyra-8, Pedal Workflow, and Category Requirements

**Verified:** 2026-08-15  
**Role:** Product-behavior evidence, not an implementation source

## 1. Primary instrument: SOMA Lyra-8

The [official Lyra-8 manual](https://somasynths.com/wp-content/uploads/2020/11/LYRA-8_manual_Eng_V2_1.pdf)
describes eight nonlinear, organ-like voices arranged in interacting groups. Touch, envelope,
waveform, pitch, and cross-modulation influence each other; noise, bleed, distortion, and feedback
are part of the intended instrument rather than defects to remove. This invalidates three common
effect assumptions: that input is clean, notes have stable equal-tempered pitch, and interesting
events always begin with sharp transients.

The [official specifications](https://somasynths.com/lyra8_specs/) state a mono TS or balanced TRS
output, 2 V zero-to-peak maximum output, and 100-ohm output resistance. ECHOTROPH therefore needs
clear input metering/trim, mono-in/stereo-out operation, robust DC/low-frequency behavior, and a
stereo process whose mono sum remains strong.

### Binding Lyra test material

- one-voice low drone with slow touch-level change;
- all-eight-voice dense chord with tuning drift;
- cross-modulated FM loops with minimal note attacks;
- delay self-oscillation and Total Feedback gestures;
- low-output near-noise floor and abrupt full-output changes;
- silence, cable insertion/removal surrogate, DC offset, and clipped interface input.

Synthetic signals supplement these recordings but cannot certify Lyra compatibility.

## 2. Hardware-pedal jobs to cover

The [official Microcosm product page](https://www.hologramelectronics.com/pages/microcosm) and
[official support page](https://www.hologramelectronics.com/pages/support) establish the category's
musical jobs: immediate micro-loop/granular transformation, tempo-aware repetition, hold/freeze,
stereo ambience, phrase looping, MIDI/expression control, and a compact macro-first surface. The
published device currently processes 48 kHz/24-bit audio and can create stereo output from mono.

ECHOTROPH targets these jobs, not the proprietary implementations, names, preset topology, panel,
or exact sound. Public manuals may define compatibility scenarios; they are not source code.

### Replacement outcomes

1. A performer can turn a continuous Lyra drone into evolving texture without retriggering notes.
2. A phrase can be captured before the effect and transformed while it loops.
3. A processed phrase can be captured after the effect and layered.
4. Hold sustains an intentional memory without runaway level or a release click.
5. Tempo sync, free time, expression/MIDI, automation, project recall, and deterministic bounce
   cover both pedal-style performance and DAW-native work.
6. The default interaction remains useful without browsing dozens of modes.

## 3. Known category weaknesses ECHOTROPH addresses

- Transient-dependent capture can underperform on sustained drones. ECHOTROPH combines change,
  salience, and continuity scheduling.
- Fixed variations often impose octaves, fifths, or scales. ECHOTROPH follows the source by default.
- Opaque lights do not explain which memory is active. ECHOTROPH shows actual selectable memories.
- Hardware randomness and manual movement are difficult to reproduce. ECHOTROPH keys variation to
  seed/timeline and records gestures with Trace.
- Static delay patterns become recognizable. Tide uses anchored drift and periodic reconvergence.
- Stereo widening can disappear or comb when summed. ECHOTROPH keeps a protected mid path and tests
  correlation/mono sum.

## 4. Adjacent inspiration without copying

The [SOMA Cosmos manual/specification page](https://somasynths.com/cosmos_specs-manual/) describes a
44.7-second memory instrument oriented around drifting, non-loop-like repetition. Its lesson is
that recurrence can remain playable without a short obvious loop. ECHOTROPH reaches a different
design through keyed memory salience, phase relationships, descriptor-driven selection, and host
integration; it does not reproduce Cosmos firmware or control behavior.

Mutable Instruments' [Clouds manual](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/manual/)
demonstrates why live rolling-buffer granulation and freeze are powerful. ECHOTROPH differs by
using a longer descriptor-indexed memory, clustered grains, shared organisms, and Lyra-specific
continuity capture.

## 5. Product language

Marketing may accurately say “living-memory granular and temporal effect,” “designed for sustained
synths including Lyra-8,” and “covers granular-pedal performance workflows.” It must not say or
imply official Hologram, Strymon, SOMA, or Mutable Instruments affiliation. The Lyra-8 name is used
descriptively in documentation and compatibility testing; ECHOTROPH remains a separate project.
