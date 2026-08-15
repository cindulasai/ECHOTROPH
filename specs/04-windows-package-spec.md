# ECHOTROPH Windows Package Specification

**Deliverables:** `ECHOTROPH-<version>-Windows-Setup.exe`, portable VST3 development zip,
corresponding-source archive, checksums, SBOM, notices, manual, and validation/evidence summary.

## Support contract

- 64-bit VST3 for supported x64 Windows versions proven by CI/host sessions;
- VST3 bundle installed in `%COMMONPROGRAMFILES%\VST3\`;
- factory scenes/manual/notices in `%PROGRAMDATA%\ECHOTROPH\`;
- user scenes and explicit Root assets in `%APPDATA%\ECHOTROPH\`;
- no registry requirement for audio processing; installer metadata/uninstall entries may use the
  standard registry locations;
- no AAX, 32-bit binary, activation service, driver, or network helper.

## Build and identity

Release configuration uses a pinned Visual Studio Build Tools and Windows SDK image with a CMake
preset. Product/version/state schema/source revision come from the shared release metadata file.
Compiler runtime choice and redistributable policy are explicit; no debug runtime or build-machine
path ships. The installer preserves the VST3 bundle directory rather than copying only its DLL.

## Installer and signing

The deterministic installer definition lives in `packaging/windows/`. It supports per-machine
installation with elevation, repair/upgrade, and complete uninstall of installed product files while
never deleting user scenes or Root assets. Payload paths are fixed and verified before installation.

Authenticode signing occurs only in the protected release environment; timestamping is recorded.
Unsigned builds remain available as clearly labeled development artifacts. Signing credentials and
tokens never enter source, logs, artifacts, or plug-in state.

## Mandatory validation

- release `ctest`, allocation guards, sanitizer-equivalent Windows checks, and soak subset;
- pluginval strictness 10 on the installed VST3;
- Ableton Live, Reaper, and one additional VST3 host session;
- mono-in/stereo-out, automation, save/reload, offline render, sample-rate/block changes, editor
  lifecycle, Narrator keyboard tasks, 75–200% Windows scaling, Reduced Motion, sleep/resume;
- clean install, upgrade from the previous supported release, repair, uninstall, and rescan;
- signature inspection, malware scanning in the release service, and SHA-256 verification;
- no writes outside documented install/user paths and no network access during plug-in use.

## Open-source distribution

Every installer release includes adjacent exact corresponding source, dependency lock/revisions,
patches, build instructions, `LICENSE`, `THIRD_PARTY_NOTICES.md`, SBOM, and checksums. The installer
links to locally installed notices. All VST3 SDK/JUCE obligations are documented.

## Failure policy

Any validator, host-state, accessibility, crash, non-finite, installer-upgrade, provenance, or
corresponding-source failure blocks release. Missing signing authority permits only a labeled
unsigned development artifact.

