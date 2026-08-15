# ECHOTROPH Product Overview

**Status:** Binding scope summary  
**Canonical feature:** [`001-echotroph-product/spec.md`](001-echotroph-product/spec.md)  
**License:** AGPL-3.0-or-later  
**Primary path:** SOMA Lyra-8 → audio interface → host → ECHOTROPH

## 1. Promise

ECHOTROPH turns live sound into an explorable living memory. It recognizes attacks, gestures,
slow timbral change, and sustained continuity; remembers useful moments; and makes those moments
performable through a small surface. It is a software-native instrument with automation, recall,
offline rendering, accessible interaction, and reproducible open source.

It is an original member of the granular/micro-loop/delay/reverb category. It does not promise
bit-for-bit or behavioral identity with a proprietary pedal.

## 2. Intended users and jobs

### Lyra-8 performer

- obtain a deliberate evolving stereo texture from a mono sustained drone in under 60 seconds;
- retain the Lyra's unstable tuning rather than forcing a hidden musical scale;
- use Hold, Root, Trace, and organism changes as playable gestures;
- push regeneration without exposing ears or downstream equipment to runaway output.

### Sound designer

- find and pin distinctive moments in long, continuously changing material;
- move smoothly from recognizable recurrence to transformed texture;
- capture phrases and gestures inside one instrument;
- export repeatable results and reusable scenes.

### Audio engineer

- automate stable parameters and restore projects reliably;
- render the same intentional result offline and under different host block partitions;
- inspect latency, tail, level reduction, memory, and loop state;
- build and audit every shipped component from source.

## 3. Musical architecture

One 32-second rolling tape and descriptor timeline feed five organisms:

| Organism | Audible identity | Primary transformation |
|---|---|---|
| Weave | braided recurrence and phase alignment | coupled micro-loop strands |
| Murmur | clustered, migrating particulate sound | related grain families |
| Graft | seams between present and remembered material | time/spatial or spectral hybridization |
| Tide | echoes that wander and deliberately return | polymetric multi-delay field |
| Bloom | density growing into an inhabitable space | velvet-diffused 16-line FDN |

The default surface provides organism selection, Living Memory X/Y, eight shared macros, Hold,
Root, Trace, input/output/safety status, and scene access. Advanced traits reveal pitch relation,
organism-specific depth, routing, synchronization, quality, and accessibility settings.

## 4. Delivery slices

1. **Vertical instrument:** build system, DSP primitives, input safety, flow-aware memory, Weave,
   global chain, offline renderer, essential native-vector UI, VST3/AUv2 wrapper, validator smoke.
2. **Complete organisms:** Murmur, Graft, Tide, Bloom, transition manager, latency/tail contracts,
   controlled listening and performance budgets.
3. **Performance and production:** Root, Trace, scenes, A/B morph, MIDI mapping, state migration,
   full automation and accessibility.
4. **Release:** macOS/Windows packaging, notarization/signing paths, host matrix, real Lyra-8 corpus,
   long soaks, notices, corresponding source, manuals, and reproducibility evidence.

Each slice remains independently playable and testable. Breadth cannot bypass the vertical
instrument gate.

## 5. Success definition

The feature specification's `SC-001` through `SC-010` are binding. In plain language, success means:

- new users can make and save an intentional Lyra transformation quickly;
- five organisms are audibly distinguishable after gain matching;
- rendering is causal, deterministic, finite, click-free, and real-time safe;
- mono input expands without sacrificing the protected wet mid in mono;
- host validation, state migration, accessibility, stress, and clean-source builds pass;
- every quality and compatibility statement has archived evidence.

## 6. Explicit non-goals for version 1

- product architecture constrained by another device's algorithm grid, panel, names, content, or
  physical workflow;
- unverified claims of exact hardware equivalence;
- mandatory MIDI, tuning detection, online accounts, telemetry, cloud presets, or activation;
- unbounded convolution, neural inference, background downloading, or dynamic audio-thread work;
- mobile formats, AAX, CLAP, Linux release packaging, or a hardware enclosure;
- silent embedding of multi-minute Root audio into ordinary host state.

## 7. Release boundaries

- ECHOTROPH remains a working name until formal trademark clearance.
- Real Lyra-8 compatibility is a target until a documented hardware session passes.
- “Best,” “replacement,” “zero latency,” and similar claims remain prohibited without the specific
  supporting evidence defined by the constitution.
- A distributable binary is not complete without corresponding source and dependency notices.
