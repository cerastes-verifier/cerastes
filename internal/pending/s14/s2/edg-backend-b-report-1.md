# edg-backend-b report 1 (S14 session 2): points 1, 2 and 4 of briefing edg-backend-2 (14:22Z to 14:31Z)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14, S = W/build/s14/s2.

## Outcome
All three done. One two-errors-for-one-fault case was found and mended. The K2 comparison has no unexplained difference. Point 3 (the proofs) waits for your word.

## Point 4: one error a fault
- [R] Before the mend, two probes gave two errors for one fault (`S/edg-backend-b/probes`, `gen.py`): `static_node_call.c` (a callee with a `static` node-pointer local: the clause's `call` text at the clause AND the keyword refusal of record 0070 item 11) and `static_node_store.c` (`node_store` text and the keyword refusal).
- [R] Mend in `src/backend/encode.cpp`, `settle_predicate_loops`: a loop refused at its keyword (a `requires` atom, a global in the entry function, an `owning` global) is erased from `keeps_loops_`, so its clause is not judged. After it each single fault gives one error; two independent faults (e.g. `entry_global_bad.c`, `owning_global_bad.c`, plus a `free(NULL)`) still give two. Built under the lock (exit 0).
- [R] The other two paths already gave one: `predicate_loop_ok` refuses (the loop is never noted), `settle_predicate_loops_of` refuses (the body had a report: `cell_bad.c`, `cell_call.c`).
- [R] The 40 committed `pred_keeps_reject_*` tests, 80 runs through the hook (`S/edg-backend-b/keeps_rej.py`): 76 give the expected (tag, line); the other 4 print EDG's numbers 3605 and 1835 at the expected lines, where the `expect:` lines name those tags.

## Point 2: `S/tools/cmpspike.py`
- [R] New `--k2` (b1_count, b2_push_all; `--enc DIR` or `--cerastes BIN`), against the planning's `vpr/b*.kw.vpr` and `S/il-analyst-l/target/*.kw.vpr`, on `S/part-f-rows/` and on a fresh emission of the 14:26Z build: **0 unexplained**; against the T-O targets **0 differences** at all.
- What it takes out, each counted: `? 1 : 0` comparisons, the range conjunct (item 11, T-O), the ghost rows, the resets, `w_r` (1417), the link row (1416), the `else` test (item 5), `pgw_`'s empty `decreases`. Against kw2 it labels: the walk's rows placed last (item 6) and the `w_r ==>` / `:: false` end rows. It reports a missing link row, end row, wrapper row, `package` or `apply` (tried: a removed `w_r` row and removed link rows show as UNEXPLAINED).
- The K1 side was stale since question 1417 (`w_r`: 60 unexplained before my edit); now 11 programs, 0 unexplained.
- It accepts differences only of these named shapes; anything else is UNEXPLAINED.

## Point 1: `internal/encoding.md`
New section "Walks over a user's predicate with `CERASTES_KEEPS`" after the Part C section; the old "reader behind a refusal" section at the end is gone. Written from the code as it stood at 14:28Z; il-analyst-l and lint-owner were still editing, so it needs one re-read against their final text (the lint sentences come from record item 13 and the lint's own header comment).

## Where the code differs from record 0077 (for "As built"; recommendation: record them, change no code)
1. Item 3: each ghost's own obligations stand as invariants before `w_g<k> == e` (well-definedness).
2. Item 12's table quotes `<when>` in the give-back's WHEN row; as built the message says "the first condition of its `CERASTES_KEEPS`" ([R] `part-f-rows.md` map L188; the VIR condition carries no written text). The fix would need a source-text renderer in the reader. test-mutator's outputs show the built text.
3. A negated ghost in a conjunct's guard is written as a disjunct (`guarded_conjunct`, il-analyst-l's 14:40Z note).
4. `pgw_` functions carry the emitter's empty `decreases` line (the lint's exact body must include it).

## Not run
Point 3; `run_tests.py`; `check.sh`; `cerastes --selftest`; no Silicon run. No counsel call. No process of mine is left.

## Files changed
`src/backend/encode.cpp` (the mend; clang-format clean), `internal/encoding.md`, `S/tools/cmpspike.py`. `format.sh --check` at 14:29Z lists three files that are not mine: `src/vir/lower.cpp`, `src/viper/selftest_cases101.inc`, `selftest_cases103.inc`. Nothing staged or committed.
