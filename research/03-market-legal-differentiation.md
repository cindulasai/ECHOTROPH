# Research 03 — Originality, Open-Source Policy, and Differentiation

**Verified:** 2026-08-15  
**Status:** Design policy; not a substitute for legal advice

## 1. Original product position

ECHOTROPH is not “Microcosm in software.” It is an open-source living-memory instrument for
sustained and unstable sound sources. It covers the category workflow with five continuous
organisms, descriptor-indexed memory, source-relative pitch, a truthful memory interface, and a
gesture recorder. The design deliberately avoids the reference product's family/algorithm/variant
counts, control layout, factory content, branding, and visual language.

Current commercial competitors already cover many isolated ideas:

- [Arturia Efx FRAGMENTS](https://www.arturia.com/products/software-effects/efx-fragments/overview)
  has transient/grid triggers, granular modes, pitch scales, spatialization, and modulation.
- [Output Portal](https://shop.output.com/products/portal) has an XY macro surface and granular
  pitch/delay behavior.
- [Sugar Bytes Graindad](https://sugar-bytes.de/en/graindad) combines high grain counts,
  clock/transient/MIDI triggering, sequenced modulation, and randomization.
- [Audio Damage Enso](https://www.audiodamage.com/products/ad049-enso) demonstrates a deep
  software phrase-looper workflow.

Therefore, a generic grain cloud, XY pad, random button, looper, or A/B morph is not sufficient
differentiation. The integrated living-memory model and Lyra-first behavior are the product.

## 2. Clean-room boundary

- Never obtain or inspect proprietary firmware, decompiled code, factory preset data, captured
  proprietary impulse responses, protected graphics, or confidential service information.
- Public product pages and manuals may define user-observable jobs and test scenarios.
- Research papers and compatibly licensed repositories may supply algorithms or code with exact
  provenance and attribution.
- No hardware preset is matched by name or ear. Listening comparisons evaluate general qualities
  such as continuity, click behavior, density, decay, stereo stability, and playability.
- Original names, parameter topology, default values, preset content, icons, colors, and layout are
  mandatory.

## 3. Open-source policy

ECHOTROPH is AGPL-3.0-or-later to align with JUCE 8's open-source path. JUCE states that its modules
are dual-licensed under AGPLv3 and its commercial license in the
[official license](https://github.com/juce-framework/JUCE/blob/master/LICENSE.md).

Binary distributions must publish:

- the exact ECHOTROPH source revision;
- dependency revisions and acquisition method;
- local patches and generated-source instructions;
- complete build and packaging instructions;
- all required license and attribution notices;
- corresponding source for incorporated GPL/AGPL components.

“Open repository” is not enough; releases must be reproducible without proprietary DSP libraries.

## 4. Name decision

**ECHOTROPH** is the working product name: a coined organism that feeds on echoes. A preliminary
web screen found no obvious audio plug-in conflict, but this is not trademark clearance. Formal
word-mark, software-class, domain, package-name, and social-handle checks remain a public-release
gate.

Rejected names:

- **Mycelia:** already used by music organizations and marks.
- **Lyracosm:** directly combines two reference-product identities and is already the title of a
  2024 electronic EP ([Apple Music](https://music.apple.com/tw/album/lyracosm-ep/1725924358)).
- Names derived from published Microcosm algorithms or trade dress.

## 5. Durable differentiators

1. Flow-aware memory that captures continuity as well as attacks.
2. Queryable memory intent: near, deep, kin, contrast, and pinned.
3. Five organisms that exchange one memory substrate instead of isolated preset banks.
4. Source-relative pitch behavior suitable for drifting microtonal input.
5. Stable-to-feral control that changes selection, mutation, and recurrence coherently.
6. Deterministic keyed variation that is independent of host block size.
7. Trace gesture recording with visible bounded modulation.
8. Velvet-network spatial growth with measured mono compatibility and echo density.
9. A central interface where visible memories can be selected and heard.
10. Complete open source, research provenance, offline rendering, and objective quality gates.

## 6. Release-language gate

No public release may claim “100%,” “best,” “zero latency,” “Lyra-validated,” or “replacement”
without archived acceptance evidence. Safer truthful language is “designed to cover granular-pedal
performance workflows” and “validated with the documented Lyra-8 corpus” after that session occurs.
