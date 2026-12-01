# What the re-plan of M4 (2026-12-01) leaves beside the tree

The re-planning session had three read-only surveys made of the tree at `840576e6` (its `src/`, `tests/`
and `scripts/` are those of `8bcf06d7`). Their findings are the appendices of
`.claude/plans/m4-replan-order-and-homes.md`; they are repeated here as files so that the plannings that
need them find them without that plan. M4.5a's port inventory was lost for want of this.

Nothing here is read by a tool. `plan.md` holds the decisions; these are their sources.

- `a-session-ledger.md`: hours, lines, audit reads and questions per session of M4.5e1; the growth of
  `lower.cpp`, `encode.cpp` and the lint per session; which of M4's acceptance items have tests today.
- `b-per-shape-code.md`: **for M4.5e4's planning.** The types that name an array shape, the 49 per-shape
  sites of `lower.cpp` by role with their lines, the rejection sites a new shape lifts, the lint's mirror,
  and the obstacles to a behaviour-neutral refactor.
- `c-m4-5e2-inventory.md`: **for M4.5e2's planning.** Where pointer arithmetic is rejected today, the pins
  and `src/` lines per theme of `plan.md`'s table of homes, the nine facts of the current model that
  pointer arithmetic invalidates or must re-argue, and the fixtures and probes already in the tree.
- `d-port-sources.md`: where the sources of the owed VeriFast ports are, per session, and what a search of
  them found.

**How far to trust them.** The planner checked against the tree or the sources: record 0028 items 2 and 3;
that Part F of `.claude/plans/m4-5e1e2f-arrays-of-structures.md` names no Part G or Part M machinery; the
port sources; that the names M4.5e3, M4.5e4 and M4.5e5 were unused. Everything else is a survey's reading
and was not re-checked; "inferred" marks what a survey did not read directly. Line numbers move with every
session that touches the file: a planning re-surveys before it relies on one.
