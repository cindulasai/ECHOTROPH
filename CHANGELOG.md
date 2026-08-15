# Changelog

## 0.1.0 — development build — 2026-08-15

- Added an original sample-causal living-memory engine with a 32-second rolling stereo tape.
- Added Weave, Murmur, Graft, Tide, and Bloom organisms with bounded static voice/delay pools.
- Added Lyra-oriented input conditioning, protected-mid stereo shaping, equal-power mixing, smooth
  bypass, output trim, and safety gain control.
- Added stable host parameters, 20 ms continuous-control smoothing, useful-selection Hold, state
  restoration, mono/stereo layouts, and an original scalable VST3 interface.
- Added deterministic offline fixture/render tools, 49 release tests, 42 UBSan tests, pure-engine and
  plug-in-wrapper allocation guards, bundle-seal verification, and pluginval strictness-10 proof.
- Added prepared Hold pinning, schema/size-checked state restoration, conservative tail reporting,
  full 192 kHz memory-budget accounting, and a reproducible VST3 packaging target.
- Verified that every primary macro changes every organism and replaced decorative memory points
  with a truthful capture-count display.
- Produced a macOS arm64 ad-hoc-signed VST3 development artifact.

Known limitations and unrun release gates are recorded in
`docs/evidence/v0.1.0-development-validation.md`.
