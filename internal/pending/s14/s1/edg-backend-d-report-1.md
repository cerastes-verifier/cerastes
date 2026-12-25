# edg-backend-d report 1 (S14 session 1): Audit CB's items for Commit 2b

Outcome: all three done in side tree `S/edg-backend-d-wt` (cb f1f912fe). Patch over cb: `S/edg-backend-d/cb-fix.patch` (`src/backend/encode.cpp`, one line of `internal/encoding.md`). W untouched. [R] = run or read by me.

## Changes [R]
1. `cerastes_strlen(p)` in either condition: `unsupported_annotation`, "an expression that reads memory in `CERASTES_KEEPS` (record 0077 item 11: M8)" (also under a cast, in a ghost part, beside a getter). Note: `vir.h` says StrLen "reads no memory"; the text follows your wording.
2. `Formal` and `Old` removed from `keeps_part_problem`: they now fall to "a part ... that it does not take". By reading, the only way a `Formal` got there was as StrLen's operand (now refused without recursing); `Old` needs a contract or `ensures`.
3. `cerastes_old_value` refusals inside the clause now say "in `CERASTES_KEEPS`" (argument not a bare parameter; no instance in `requires`; assigned parameter; the `cerastes_unfolding` form). Invariant texts unchanged. Small: `clause_place()`, one flag in `Ctx::OldParam`.

## Other accepted kinds (looked for others of the strlen kind)
Left: `Const` (literal, enumerator, `sizeof`), `Local` not address-taken (ghosts too), `Unary`, `Binary`, `Cond`, `Convert` (casts), `ToBool`, `BoolToInt`, `ReportAt`, `Null`, the `Seq*` operations. All inside item 11's words; none reads memory. A `pure` call that is no getter (item 11 does not name it) and `forall` were already refused (R9). Still accepted, for Part F (audit note 7): pointer comparisons and uninitialized locals need the ordinary rows.

## keeps-forms.md: rows that change (for the test-mutator)
- R1: drop "`cerastes_old(x)` or". `cerastes_old(x)` in the clause is refused earlier (`unsupported_expression`, "a conversion to or from a pointer type"), as in a plain `CERASTES_INVARIANT` today (older than this commit, fail closed; the message is poor).
- R8: add `cerastes_strlen(t)`.
- Note under "not the clause reader's texts": `cerastes_old_value` over a local says "in `CERASTES_KEEPS`" (the `// Pins:` comment of `pred_keeps_reject_old_getter.c` that quotes "loop invariant", if any, changes with it).

## Proof [R]
- Build (`cerastes`, `cerastes-fe`, `cerastes-vir-selftest`) clean; `format.sh --check`: 164 files conform.
- KEEPS drafts: 41 files (not 32), c23 and c++20, 82 runs, 0 bad against headers (no-Silicon hook).
- 334 Audit CB probes before/after: the only differences are the six `l_strlen*` outputs. My 41 probes: only strlen (x3) and old_value text.
- `test_run_contracts.py`: 71 OK.
- Not run: `run_tests.py`, self-tests, lint, rejection corpus, Silicon.

Counsel calls: none. Processes: none left. The worktree `edg-backend-d-wt` is left for you to remove.
