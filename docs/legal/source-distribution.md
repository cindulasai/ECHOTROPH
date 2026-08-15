# Corresponding Source Distribution Policy

Every ECHOTROPH binary release must place beside the binary:

- the exact ECHOTROPH source revision and unmodified generated build definitions;
- pinned dependency URLs, tags and resolved commits, checksums where practical, and local patches;
- the complete license texts and `THIRD_PARTY_NOTICES.md`;
- build/test instructions and the supported toolchain manifest;
- an SPDX SBOM and SHA-256 checksums for source and binary artifacts;
- interface definition files and scripts needed to regenerate the shipped plug-in;
- the release evidence summary and known limitations.

The source archive must build the corresponding unsigned functional artifact without proprietary
DSP code, online activation, or a commercial JUCE license. Signing/notarization credentials are not
corresponding source and remain outside the archive. If a platform SDK cannot be redistributed, the
instructions identify the official prerequisite and version.

Release CI compares the built artifact revision/metadata to the source manifest. Missing source,
license, patch, notice, or reproducibility evidence blocks a labeled release.

