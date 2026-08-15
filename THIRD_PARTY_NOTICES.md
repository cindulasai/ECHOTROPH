# ECHOTROPH Third-Party Notices

ECHOTROPH is licensed under AGPL-3.0-or-later. The following pinned projects are used by the build.
This file records source provenance; platform SDK notices are added when release artifacts include
their redistributable components.

## JUCE

- Project: JUCE
- Upstream: https://github.com/juce-framework/JUCE
- Pin: tag `8.0.13`, commit `7c9d3783b127263d72bb65fe0a7e2dc8a02a7ac2`
- Copyright: Raw Material Software Limited and JUCE contributors
- License path: upstream `LICENSE.md`; JUCE modules used by this project are distributed through
  their AGPLv3-compatible open-source terms
- Use: VST3/AUv2 host adaptation, native UI/accessibility, audio file adapters
- Modifications: none planned; any patch must be stored in `cmake/patches/` and recorded here
- Distribution: source pin, exact resolved revision, local patches, license, and corresponding
  ECHOTROPH source accompany binaries

## Catch2

- Project: Catch2
- Upstream: https://github.com/catchorg/Catch2
- Pin: annotated tag `v3.8.1`, resolved commit `2b60af89e23d28eefc081bc930831ee9d45ea58b`
- Copyright: Catch2 authors and contributors
- License: Boost Software License 1.0, upstream `LICENSE.txt`
- Use: tests only; not linked into release plug-in binaries
- Modifications: none

## Toolchain-only projects

CMake, Ninja, Apple Clang/Xcode command-line tools, platform validators, and host applications build
or validate the project but are not incorporated into ECHOTROPH binaries. Their versions are stored
in evidence reports.
