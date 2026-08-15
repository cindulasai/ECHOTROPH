# ECHOTROPH macOS Package Specification

**Deliverables:** `ECHOTROPH-<version>-macOS.pkg`, corresponding-source archive, checksums, SBOM,
notices, manual, validation/evidence summary, and a recoverable unsigned development zip.

## Support contract

- 64-bit universal2 (`arm64` + `x86_64`) where the pinned JUCE/toolchain supports both;
- VST3 bundle installed in `/Library/Audio/Plug-Ins/VST3/`;
- AUv2 component installed in `/Library/Audio/Plug-Ins/Components/`;
- factory scenes/manual/notices in `/Library/Application Support/ECHOTROPH/`;
- user scenes and explicit Root assets in `~/Library/Application Support/ECHOTROPH/`;
- minimum macOS version is declared from the oldest CI/host session that passes, not guessed.

## Build and identity

Release configuration uses a pinned Xcode/macOS SDK image and CMake preset. Product name, bundle ID,
manufacturer code, subtype code, semantic version, state schema, and source revision are generated
from one release metadata file. Plug-in binaries contain no signing secret, telemetry endpoint,
activation code, or absolute build-machine path. VST3 and AUv2 wrap the same engine revision.

## Signing, notarization, and installer

The release workflow:

1. clean universal builds and architecture inspection;
2. unit/property/integration/sanitizer tests on unsigned artifacts;
3. sign nested bundle contents and bundles with hardened runtime settings compatible with JUCE;
4. create a component package with exact payload ownership/permissions and no postinstall mutation;
5. sign the distribution package, submit to Apple's notary service, staple the accepted ticket;
6. verify signatures, Gatekeeper assessment, stapling, package payload, and uninstall instructions;
7. install on a clean supported machine and run plug-in/host/accessibility smoke sessions.

Credentials live only in the release environment. The public build remains possible without them and
produces functionally equivalent unsigned artifacts.

## Mandatory validation

- `ctest` release suite and allocation/soak subset;
- pluginval strictness 10 for VST3 and AU where supported;
- `auval` for the published manufacturer/subtype;
- `codesign` deep verification, `pkgutil` payload inspection, `spctl` installer/bundle assessment;
- Logic Pro and one additional AU host; Ableton Live and Reaper VST3 sessions;
- mono-in/stereo-out, automation, save/reload, offline bounce, sample-rate/block changes, GUI reopen,
  VoiceOver keyboard tasks, Reduced Motion, and clean uninstall/reinstall;
- SHA-256 checksum verification for package and source archive.

## Open-source distribution

Every binary release page places the exact corresponding-source archive, build instructions,
dependency lock/revisions, patches, `LICENSE`, `THIRD_PARTY_NOTICES.md`, SBOM, and checksums beside
the package. The installer exposes the license and notice path. No dependency may be fetched at
runtime.

## Failure policy

Any signature/notary, validator, host-state, accessibility, crash, non-finite, provenance, or
corresponding-source failure blocks the release. An unavailable certificate permits only an
explicitly labeled development artifact, never a misleading “release” package.

