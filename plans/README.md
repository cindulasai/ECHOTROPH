# ECHOTROPH Plan Index

The former Mycelia plans were removed because they specified a non-causal block-prewrite engine and
a mode-heavy 11×4 topology inconsistent with the current design. The binding execution graph is now:

1. [`../specs/001-echotroph-product/plan.md`](../specs/001-echotroph-product/plan.md) — architecture,
   phases, budgets, and gates.
2. [`../specs/001-echotroph-product/tasks.md`](../specs/001-echotroph-product/tasks.md) — all 100
   dependency-ordered test-first tasks mapped to user stories and requirements.
3. [`../docs/superpowers/plans/2026-08-15-echotroph-foundation-weave.md`](../docs/superpowers/plans/2026-08-15-echotroph-foundation-weave.md)
   — executable foundation and vertical-instrument plan.
4. [`../docs/superpowers/plans/2026-08-15-echotroph-organisms.md`](../docs/superpowers/plans/2026-08-15-echotroph-organisms.md)
   — executable Murmur, Tide, Bloom, Graft, and transition plan.
5. [`../docs/superpowers/plans/2026-08-15-echotroph-performance-ui-release.md`](../docs/superpowers/plans/2026-08-15-echotroph-performance-ui-release.md)
   — Root, Trace, state, accessible UI, evidence, and packaging plan.

Execution rule: start with the smallest failing test named by a task; make it pass with the smallest
bounded production change; refactor while green; run the affected suite and phase gate before moving
forward. A checkbox is evidence-backed state, not an estimate.
