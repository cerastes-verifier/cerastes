# edg-backend report 3 (M4.5f3 session 6, Task 2 widened to the lemma body: the owner's answer)

Written 2026-12-15 about 13:50 UTC. Nothing of mine is running. Nothing committed.

**Outcome: DONE as briefed.** `cx_.contract &&` is dropped from `seq_row_loc`'s condition (the lemma test `cx_.fn->lemma` stays); the comment above it says it covers a lemma's contract and body. `internal/encoding.md` gets one bullet. Every proof item came out as the orchestrator predicted; no STOP.

## Files changed [R] (`git diff --stat -- src internal/encoding.md`: 2 files, +73 -3; the full diff is in `build/m4.5f3/s6/edg-backend/final.diff`)
- `src/backend/encode.cpp`: `Ctx::clause_at` (set in `encode_contract` to the `clause_at` the function already computes for a lemma, cleared per attribute); `written_position`, `written_anchor`, `seq_row_loc` (before `seq_at`); the `_at` row and the `_take`/`_drop` row use `seq_row_loc` (operands `s` and the index; the call's two operands). `seq_row_loc`: in a lemma (`cx_.fn != nullptr && cx_.fn->lemma`) and for a node whose own position is not a written one, the position of the first operand token the user wrote (depth first, depth cap 16), else the contract clause's expression (`cx_.clause_at`, none in a body), else the node's own. Elsewhere unchanged. The formatter (the pinned clang-format) laid out the new `Ctx` field as `a_source_position` / `clause_at {};` on two lines and re-aligned the `stmt_pos` comment: that is its output.
- `internal/encoding.md`: the bullet "Where a row is reported in a lemma" after the `_of` / `!=` / `Cond` line of the sequence reader's description (what the position is, in a lemma's contract and body, the literal-only listed limit).

## sha256 [R] (`build/m4.5f3/s6/frozen/q1w/SHA256`; `build/cerastes` and `build/cerastes-fe` are byte-identical to it, checked)
- cerastes `a73ea56e47d35d15cb41899e604fcd1ead4068132e4dec532f57bdbae7131620`
- cerastes-fe `0f768bd479d61e698fecf2e0b44670c497083a12c222d29110f356ccb7af5c0f`
- cerastes-vir-selftest `c69ccce5c9e2956710f5a307d1b71707d79f5b4dcf1da94fc17e2e98fda0766b` (unchanged)
- cerastes-fe.sh `8d3bf80464f6612196a560b004ab596f45f036899f8127aef6e965294bd7bad3`

## Proof against `build/m4.5f3/s6/base/` [R] (outputs in `build/m4.5f3/s6/q1w/`, logs `build/m4.5f3/s6/edg-backend/q1w-*`)
| Check | Result |
|---|---|
| `regen_vpr.py -j 6` | 10605 expected, 10605 written, 0 missing (112 s). 12 more than base's 10593: the tests the orchestrator committed since (e072cebf, 26c2991c and the CI/tests work), "12 entries only in new", not compared |
| `vprdiff.py base/vpr q1w/vpr` | 10605 entries, 10593 in both: 10557 identical, **36 differ, every one `vpr.map` only** (0 `.vpr` differs: `cmp` of every base `.vpr` against q1w's; 0 other kinds of difference) |
| the 36 | 18 tests x 2 modes: the 5 contract tests and the 13 body tests (list below) |
| every changed map row | 40 rows in the 36 files (checked by a script over all changed lines): same viper line, category `out-of-bounds`, same file, same text; only line and column differ; the old position is col 1 of a line that holds `CERASTES_LEMMA(`; the new line is not earlier. 0 bad |
| `cerastes-vir-selftest` | 4441 lowering cases, 1162 rejection cases, 0 problems; output directory identical to base's |
| `rejections.py --bin-dir q1w` | 3910 runs, 5988 lines, 0 MISMATCH; differs from base's only by the two lines of the new test `lemma_reject_call_malloc_bare.c` (c23, c++20: `cerastes-ghost` @ 14) |
| `rejtexts.py` | 3910 files; identical to base's apart from the first (command) line EXCEPT `lemma_reject_call_malloc.c` (c23, c++20: e072cebf) and the new `lemma_reject_call_malloc_bare.c` (26c2991c): exactly the expected set |
| `scripts/format.sh --check` | 124 files conform |
Not run: run_tests.py, Silicon, front-end sweep, attack.py, check.sh, the mutation lane.

## The 18 tests (each in c23 and c++20) [R]
Contract (5): `tests/annotations/lemma_seq_argument_drop.c`, `tests/annotations/negative/lemma_ensures_at_end.c`, `tests/annotations/negative/lemma_seq_argument_drop_precondition.c`, `tests/memory/lemma_loop_sum_dispose.c`, `tests/memory/negative/lemma_loop_sum_dispose_no_call.c`.
Body (13): `doc/modules/ROOT/examples/tutorial/sequences_sum_prefix.c`, `doc/modules/ROOT/examples/tutorial/sequences_sum_prefix_no_lemma_error.c`, `tests/annotations/lemma_call_each_iteration.c`, `tests/annotations/lemma_calls_earlier_lemma.c`, `tests/annotations/lemma_sum_cat_call.c`, `tests/annotations/negative/lemma_call_each_iteration_no_call.c`, `tests/annotations/negative/lemma_calls_earlier_no_second_call.c`, `tests/annotations/negative/lemma_sum_cat_no_call.c`, `tests/annotations/negative/lemma_sum_cat_no_recursive_call.c`, `tests/annotations/negative/lemma_sum_cat_precondition.c`, `tests/annotations/negative/lemma_sum_cat_wrong_ensures.c`, `tests/memory/lemma_sum_prefix_loop.c`, `tests/memory/negative/lemma_sum_prefix_no_call.c`.

## For the test-mutator / orchestrator
- The one `expect:` line that moves: `tests/annotations/negative/lemma_ensures_at_end.c`: `// expect: error out-of-bounds @ L11` -> `// expect: error out-of-bounds @ L13` (map row 13:38). Its header comments (lines 4 to 6) describe the old behaviour. No other existing test's `expect:` moves (the only other test expecting `out-of-bounds` with a lemma is `lemma_seq_argument_drop_past_end.c`, an ordinary function's ghost statement: unchanged, its map is identical).
- Two doc examples' maps move (the tutorial `sequences_sum_prefix*.c`), their `expect:` lines do not; `doc/` pages that say "reported at the lemma's first line" (grep found none in `error-messages.adoc`).
- Texts that still describe the limit (not mine): record 0074 item 16 "Listed limits" (lines about 470 to 474), `internal/handoff.md` (lines 60, 156 to 160), `internal/notes/m4.5f3.md` (line 90). The listed limit that remains (in `encoding.md`'s bullet): a lemma BODY row whose operands are all literals (`_at(cerastes_seq_empty(int), 0)`) stays at the lemma's first line (no written operand token, no clause). Not probed in a body; [I] from the contract probe (`probe/p3.c`), and no existing test has the shape.
- A new must-fail test for a `_take`/`_drop` row in a lemma's contract or body would pin the other two rows (none exists): the test-mutator's call (invariant 2).

## State
`build/m4.5f3/s6/edg-backend-state.md` is complete for a fresh instance that takes over Part X's reader (what is done, what is not started, the files, the probing recipe).
