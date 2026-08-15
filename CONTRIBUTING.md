# Contributing to ECHOTROPH

ECHOTROPH accepts original, reviewable work developed from public research and compatibly licensed
sources with recorded provenance. Contributions must be independently explainable and compatible
with AGPL-3.0-or-later.

Before opening a change:

1. read `.specify/memory/constitution.md` and the relevant canonical specification;
2. add a failing test that expresses the intended behavior;
3. make the smallest implementation change that passes it;
4. run the affected filter, the full release suite, and the sanitizer suite;
5. update provenance and evidence records for external code, measurements, or public claims;
6. format C++ with `clang-format -i` using the repository `.clang-format` file.

Use the templates in `docs/provenance/` before incorporating external DSP code. Research references
may inform principles, but implementation must remain original and independently explainable.
