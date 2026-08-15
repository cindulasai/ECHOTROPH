# Research 05 — Open-Source DSP Evaluation and Provenance Register

**Verified:** 2026-08-15  
**Policy:** Evaluation does not authorize automatic copying; adopted code needs an exact revision

## 1. Shortlist

| Project | Strength | License | ECHOTROPH decision |
|---|---|---|---|
| [Mutable Instruments Clouds](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/open_source/) | Real-time rolling-buffer granulation and freeze under embedded constraints | MIT | Study and benchmark. Do not port the full engine or use its name/presets; ECHOTROPH memory/cluster model remains original. |
| [Signalsmith Stretch](https://github.com/Signalsmith-Audio/signalsmith-stretch) | Modern polyphonic pitch/time processing, phase relationships, formant options | MIT | Candidate pinned dependency for Graft Deep mode after allocation, latency, automation, reset, and block-invariance audit. |
| [CloudSeedCore](https://github.com/GhostNoteAudio/CloudSeedCore) | Lush modulated algorithmic reverb, reusable core | MIT | Benchmark density/decay/modulation. Bloom remains a velvet-network design; no need to ship a second generic reverb initially. |
| [Dragonfly Reverb](https://github.com/michaelwillis/dragonfly-reverb) / Freeverb3 | Mature open reverb suite and useful test references | GPL-3.0 | Benchmark only for v1; importing the full suite would add breadth without product coherence. |
| [ChowDSP utilities](https://github.com/Chowdhury-DSP/chowdsp_utils) | Tested delay, pitch, FDN/Dattorro, filters, ADAA waveshaping, presets, real-time data structures | Per-module BSD/GPL-3.0 | Reuse narrowly where a module beats an original implementation in audit. Record each module separately; never depend on the umbrella license label. |
| [Surge XT / Surge Effects Bank](https://github.com/surge-synthesizer/surge) | Production-scale delay, reverb, modulation, conditioning and host patterns | GPL-3.0 | Architecture and benchmark reference. Wholesale integration is rejected as too coupled and unfocused. |
| [Vital](https://github.com/mtytel/vital) | SIMD DSP, modulation, reverb and production plug-in practices | GPL-3.0 | Reference only. Presets, services, names, and trademark are explicitly excluded by its repository terms. |
| [Airwindows](https://github.com/airwindows/airwindows) | Large MIT collection of coloration, ambience, dynamics and dither ideas | MIT | Candidate for isolated coloration experiments only after tests and style adaptation; not a bulk dependency. |
| [DaisySP](https://github.com/electro-smith/DaisySP) | Compact MIT primitives proven in embedded real-time use | MIT (with separate LGPL submodule) | Reference for bounded primitives; verify each file header and exclude the LGPL submodule unless intentionally adopted. |
| [Signalsmith Basics](https://github.com/Signalsmith-Audio/basics) | Small reusable chorus, limiter, frequency shifter and reverb classes | MIT | Candidate benchmark and safety-stage comparison with explicit measured latency/tail. |

## 2. Research foundations

- Jot and Chaigne's [Digital Delay Networks for Designing Artificial Reverberators](https://aes2.org/publications/elibrary-page/?id=5663)
  formalizes unitary feedback matrices and decay control.
- Duxbury, Bello, Davies, and Sandler's
  [complex-domain onset detector](https://www.dafx.de/paper-archive/2003/pdfs/dafx81.pdf)
  shows why energy and phase change outperform simple amplitude triggers on varied material.
- Alary, Politis, and Välimäki's
  [Velvet Noise Decorrelator](https://www.dafx.de/paper-archive/details/QFIYNG5NjGx5Nsrw_3s-GA)
  provides sparse, latency-free decorrelation with lower cost.
- Schlecht et al.'s
  [Optimized Velvet-Noise Decorrelator](https://www.dafx.de/paper-archive/details/Gq1H4zn8YR-qA_dSQ2lmNA)
  reports better spectral preservation with substantially fewer operations than dense white-noise
  decorrelation.
- Fagerström et al.'s
  [Velvet-Noise Feedback Delay Network](https://dafx.de/paper-archive/2020/proceedings/papers/DAFx2020_paper_23.pdf)
  motivates increasing echo density inside an FDN while reducing delay-line count/cost.
- Signalsmith's [pitch/time design article](https://signalsmith-audio.co.uk/writing/2023/stretch-design/)
  documents its phase-coherent time-frequency approach.
- Signalsmith's [stride-interpolated delay](https://signalsmith-audio.co.uk/writing/2021/stride-interpolated-delay/)
  compares delay transition artifacts and informs Tide automation behavior.

## 3. Adoption gate

Before code from a candidate is vendored or linked, add a row containing:

| Field | Required value |
|---|---|
| Repository and author | Canonical upstream URL and credited authors |
| Revision | Immutable tag and commit hash |
| License | SPDX identifier plus copied license text |
| Files used | Exact paths, not “library” |
| Modifications | Patch list and reason |
| Runtime audit | Allocation, locks, globals, exceptions, latency, tail, reset, maximum work |
| Quality evidence | Tests/listening in which it beats or de-risks the alternative |
| Distribution | Corresponding source, notices, relinking or other obligations |

Until this row is complete, the project is inspiration/benchmark only.

## 4. Current architectural choices

- Write the sample-causal memory, flow descriptors, keyed variation, Weave, Murmur, Tide, and
  velvet-network Bloom as original ECHOTROPH code from published techniques.
- Evaluate Signalsmith Stretch for Graft Deep mode; retain an original low-latency Live path.
- Evaluate a ChowDSP ADAA/safety primitive only if its aliasing and CPU measurements beat the
  simpler oversampled saturating guard.
- Use JUCE host/UI layers but keep DSP framework-independent.
- Do not import a full open-source effect bank merely to advertise quantity.
