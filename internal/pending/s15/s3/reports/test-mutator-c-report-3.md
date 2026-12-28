# test-mutator-c, report 3 (2026-12-27, 18:17Z): Part A's row kinds. Table: S/rows-a.md. Time box reached; partial.
**Found: a `program_start` share raised from `write / 2` to `write` is noticed by no test in the tree** (value and flag, all S shapes; lint refuses it).
Six drafts close it: `test-mutator-c/mut/drafts/const_arr_store_main_{cells,rows,struct,nested,array_member,member}.c`. Each fails `permission` as it
should on the a1 build, and each VERIFIES under the mutant [R mut/round3.log]. Not in tests/; say if I add them with their positives' `twin:` lines.
Matrix [R mut/results.jsonl]: 468 (shape, position, kind, edit); 203 run: 144 fail a named test, 59 none; **265 not run** (mostly `ens`, `inv`, the asserts
at a return and before a call, and `flag` drops at `ps`/`req`). Targeted runs [R mut/round2.log]:
- bounds rows dropped: `bounds_{static,local,member}` fail. Value AND flag raised at a holder's `requires`: `store_{scalars,rows,struct,member}` fail.
- freeze call with `N - 1`: the four clause `_store` twins fail. `N - 1` AND the exit's share row dropped: all four VERIFY, so that row is what stands there.
- liveness raised at `requires`: `keep_live` verifies, so it fails.
Lint only (run: it refuses each mutant and passes each base, with W's lint_viper.py of 18:12Z, its owner still at work) [R mut/lint.log]:
the exit's share row dropped alone; the `internal` rows before the freeze call; value or flag share raised alone; `program_start` share raised.
None in the tree at all: the own-amount terms `? (write / 2) : none` at a lend and a loop snapshot (no Part A test emits one). Draft
`mut/drafts/const_arr_lend_member_beside.c` verifies; with its 15 terms removed it fails (`internal`) [R mut/round3.log].
Open: a few value rows at `ps`/`req` (last listed, zero rest) that the tests tried do not claim; not settled.
Every dropped `fz_*` `requires`, `ensures` or `old()` row fails a named test, for every leaf class; so does the dropped loop amount of a frozen local (`local_loop`).
No existing file changed. Cleanup: a `timeout` left two Silicon runs of mine; both are gone, `pgrep` shows 0. Counsel calls: none.
