# ECHOTROPH

Free, open-source hobby project. No affiliation. Made with ❤️ for the love of music.

ECHOTROPH is an original, fully open-source living-memory audio effect designed first for the
sustained, noisy, microtonal output of SOMA Lyra-8. The current tested artifact is a macOS arm64
VST3 development build; Windows VST3 and macOS AUv2 remain planned release targets.

The instrument listens for meaningful change inside continuous sound, keeps a bounded rolling
memory, and grows selected moments through five distinct processes:

- **Weave** — drifting multi-tap memory braids;
- **Murmur** — a bounded 48-voice grain cloud;
- **Graft** — click-managed live/past time-domain joins;
- **Tide** — a twelve-voice drifting delay field;
- **Bloom** — a sixteen-line Hadamard feedback-network space.

Inspired by the expressive immediacy of hardware effects pedals, ECHOTROPH brings tactile,
performance-focused sound design into modern DAWs with automation, project recall, deterministic
rendering, and an original visual and musical identity.

## Project state

Version 0.1.0 is a playable, test-first development instrument with all five initial organisms,
Lyra-safe input conditioning, 32-second causal living memory, click-resistant automation, Hold,
safe stereo output, a scalable interface, an offline renderer, and a host-loadable VST3.

It is not yet the complete release described by the specification. Root/Trace performance capture,
scenes and A/B morphing, Deep spectral Graft, full pitch/tempo modes, AUv2/Windows packaging,
screen-reader certification, real Lyra-8 hardware sessions, and listening-panel proof remain open.
See [`docs/evidence/v0.1.0-development-validation.md`](docs/evidence/v0.1.0-development-validation.md)
for the exact validated surface and limitations.

Targets are not release claims. A feature is called validated only after its evidence is archived.

## Try the development VST3

The locally built bundle is at
`build/release/src/ECHOTROPH_artefacts/Release/VST3/ECHOTROPH.vst3`. A zipped arm64 development
package is emitted at `build/release/dist/ECHOTROPH-0.1.0-macOS-arm64-VST3.zip`.

Build, installation, Lyra-8 routing, and validation commands are in
[`docs/manual/building.md`](docs/manual/building.md).

## Product controls

The default surface keeps eight meanings stable across every organism:

| Control | Meaning |
|---|---|
| Memory | Which part of remembered sound is preferred: recent to deep |
| Temper | How stable or feral selection and transformation become |
| Activity | How often the organism acts and how densely it speaks |
| Form | The organism's structural shape |
| Time | Duration, spacing, or scale of audible events |
| Regen | How strongly processed sound returns |
| Space | Depth and mono-compatible stereo extent |
| Mix | Equal-power dry/wet balance |

The central **Living Memory** surface combines Memory and Temper. Planned **Root** and **Trace**
modes will add audio and performance-gesture capture in a later version. Source-relative pitch is
the design default; the advanced pitch and scale modes are not active in this development build.

## Source of truth

Read in this order:

1. [`docs/design/2026-08-15-echotroph-product-design.md`](docs/design/2026-08-15-echotroph-product-design.md)
   — approved musical and interaction design.
2. [`.specify/memory/constitution.md`](.specify/memory/constitution.md) — non-negotiable originality,
   safety, testing, accessibility, and release rules.
3. [`specs/001-echotroph-product/spec.md`](specs/001-echotroph-product/spec.md) — canonical user stories,
   requirements, and measurable success criteria.
4. [`specs/01-functional-spec.md`](specs/01-functional-spec.md) — binding control and behavior contract.
5. [`specs/02-technical-spec.md`](specs/02-technical-spec.md) — binding engineering contract.
6. [`specs/001-echotroph-product/plan.md`](specs/001-echotroph-product/plan.md) and
   [`specs/001-echotroph-product/tasks.md`](specs/001-echotroph-product/tasks.md) — implementation order.

The numbered legacy-format specifications are maintained as focused views of the canonical Spec Kit
feature. If wording conflicts, the constitution and `specs/001-echotroph-product/` take precedence.

## Engineering baseline

- C++20 and CMake 3.25+
- pinned JUCE 8 stable release for plug-in/host integration only
- framework-independent DSP, organisms, memory, state model, and offline renderer
- mono, stereo, and mono-in/stereo-out at 44.1–192 kHz
- host blocks from 1–8192 samples, including changing and zero-length blocks
- deterministic, sample-causal processing with bounded memory and work
- VST3 on macOS and Windows; AUv2 on macOS
- no telemetry, activation, account, cloud, or runtime network access

## Quality gates

Production code follows red–green–refactor. The release gate includes analytic and property tests,
block-partition equivalence, causal-future tests, state fuzzing, allocation/lock guards, sanitizers,
feedback soaks, plug-in validators, host sessions, accessibility checks, gain-matched listening, and
documented real Lyra-8 sessions. Generated golden files are regression tools, not proof of quality.

## Open-source policy

ECHOTROPH is licensed **AGPL-3.0-or-later**. Binary distributions must provide corresponding source,
build instructions, pinned dependency revisions, local modifications, and third-party notices.
External code enters the product only after license, provenance, real-time, determinism, and measured
quality review. See [`research/05-open-source-dsp-provenance.md`](research/05-open-source-dsp-provenance.md).

`ECHOTROPH` is a working product name pending formal trademark clearance before broad public release.
