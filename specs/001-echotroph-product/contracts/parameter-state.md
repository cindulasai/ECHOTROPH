# Parameter and State Contract

## Published parameters

The IDs in `specs/01-functional-spec.md` §3 are stable and append-only after first publication.
One descriptor table defines domain conversion, display, automation, state, accessibility, and
smoothing. Removing/reusing an ID or changing its musical meaning requires a new product/state major
and an explicit migration; ordinary versions only append.

Continuous host events retain sample offsets. Discrete transitions occur at their event sample and
use click-free prepared transition policy. Dense duplicate values for the same parameter/sample may
coalesce to the last value; distinct samples cannot coalesce across time.

## State envelope

Magic `ECTR`, schema major/minor, payload length limits, and CRC32C precede UTF-8 JSON metadata and
optional binary sections. Parsers reject impossible sizes before allocation and validate all numeric
values, identifiers, enum ranges, event ordering, and asset paths/hashes. Parsing and migration are
off-audio-thread. Unknown optional fields survive where practical; an unsupported mandatory major
leaves current state unchanged.

## Root media

Default project state stores capacity/configuration, content hash, explicit presence status, and an
external asset reference when exported. Loop audio is embedded only through an explicit bounded
policy. Missing media restores silence plus a visible recoverable status, never stale unrelated data.

## Scene portability

Scenes contain no machine-absolute path except an optional separately identified Root reference.
Factory scenes are original and include author/license/provenance. Import cannot execute code or
read outside the selected file and declared media reference.

