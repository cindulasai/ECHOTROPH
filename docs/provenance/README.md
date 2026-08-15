# DSP and Dependency Provenance

Every external technique and source file receives a reviewed record before product use. A source
being public is insufficient: the license must be OSI-approved and AGPL-distribution-compatible, and
the implementation must satisfy originality, real-time, causality, state, and measured quality gates.

Records use `record-template.yml`. `status: adopted` requires two reviewers for release-critical DSP.
Study-only sources remain research references and are not incorporated into `src/`.
