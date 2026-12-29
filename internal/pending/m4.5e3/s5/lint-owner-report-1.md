# lint-owner report 1 (M4.5e3 session 5, phase A, 21:03Z to 21:23Z)

Full design, with tables: `build/m4.5e3/s5/lint-owner/rules.md`. No edit of `scripts/`, `src/`, `tests/`. No prover run by me; `counsel` calls 0; no permission denied; no process left.

## Seen (today's lint; hand text and a substituted probe, not the lowering's text)
- Refused today, legal: a member count without the leaf head word (the lowering's note, already in il-analyst-l's table); a global scalar or global struct member in `requires`/`ensures`/`invariant` (lint to admit);
  a count through a loaded pointer (`*s->np`, `s->tp->top`; scope, Q1); **an older false refusal on HEAD's own emitted text** (member-array `f__wf` framing row listing a global scalar's cell; `mutator-ts/em/other.vpr`).
- Passes with no rule looking, and Silicon verifies the wrong program (mutator-ts's `x_*` runs): the check's local from another read or stale; the check's flag row dropped; a loop's framing rows or flag line dropped;
  the `f__wf` framing row dropped; the ghost of another structure or state; the count read in the entry state.
- Honest `check` and loop text lint clean.
- Corpus: of 1,288 quantifier files of `m3-v0` (18,896), one has an `Int` temporary on a user-quantifier line (a call row), so the `check`-local rule changes no old verdict.

## Rules proposed
R1 receivers (global scalar and struct member); R2 the global-scalar framing disjunct; R3 the `check`'s local (assigned once by one framed read, directly before the group, after its permission and flag rows, unread by the
rows); R4 per-clause framing rows and flag line in loops; R5 one chain reads one location. Limits L1 to L5 (the `f__wf` framing row, ghost and state; the state in contract rows; the same wrong count everywhere), each with a
carrier asked of the test-mutators. Battery `fq-arg-*`. About 200 lines in the lint, 100 in the mutator, 250 of tests; phase B about 3 h plus 30 to 50 min of suites.

## For the orchestrator
- Q1: `il-analyst-v`'s gate admits any `Deref` chain, so a count through a loaded pointer would be accepted and then fail the lint stage. No §2 consumer. I would refuse it in the encoder and `check.cpp` (pin, M8).
- Q2: I fix the older false refusal (R2) in phase B unless told otherwise.
- Carriers L1 to L5 (rules.md section 3) go to mutator-tests. R4 also narrows a limit of record 0082 item 11 (binder-free `p->m` rows in loops): the record text is yours.
