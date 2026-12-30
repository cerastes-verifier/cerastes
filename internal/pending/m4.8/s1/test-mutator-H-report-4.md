# test-mutator-H, instance 4, report 4 (M4.8 session 1)

**Verdict: done, no soundness finding. All three items and the added keeps message are done. One NEW pair is uncommitted and wants a commit: `tests/memory/ptr_order_member_equal.c` with `negative/ptr_order_member_equal_wrong.c` (mutation found no twin for the off-by-one of C's one-block order).**

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8`; verifier runs on `frozen/p1`.

## Item 1
`ptr_order_member_contract.c` L48: "with the number of such calls in it" (line count unchanged, no `expect:` line). `--check-headers` ok. I have no SendMessage tool here, so "main" got no one-line notice; this report is it.

## Item 2 (in Commit 1L, `3ec5331046`)
- `ptr_order_member_dead.c` / `negative/..._dead_wrong.c`: `lifetime` @ L24 (after free) and @ L37 (scope ended); question 2344 in the comment.
- `ptr_order_member_param_static.c` / `negative/..._param_static_wrong.c`: `check` @ L14; question 2345. The base binary verifies the negative file (c23): the change 2345 describes, confirmed.
- After the first run the negative got `int *q = ga; (void)!q;` below the check: EDG warned `#550-D "ga" was set but never used` when the array's only use was in the annotation (a warning on a user's correct file; not checked on the base; not chased). L14 and the expect line unchanged.
- All four pass, both modes, native-ok (clang, GCC) on the twins.

## Item 3: mutation (table and reading: S/mut-pn/table.md)
- 69 tests of the list, all ran, 1 job, about 80 minutes; then the new pair. Covering classes only (`--classes assert-,exhale-,clause-,conjunct-dropped,bound-widened,measure-dropped`); strengthening classes not run. No invalid mutant.
- 637 valid mutants, 174 groups; 108 covering groups unkilled: 92 old (shape in `base/vpr`), **16 new, each with a reason** in the table (6 dead one-block arm, 2 false block conjunct, 3 older reads rows, 4 older guarded return rows, 1 older bounds row). The reasons are by reading; for the 4 guarded rows, a kill elsewhere in the suite is NOT measured.
- **The one hole, closed:** `bound-widened` on C's one-block comparison survived 9 times with no kill in the set (`p < p` would have verified unseen). `ptr_order_member_equal*.c` kills it for `<` and `<=` in a check, and today's meaning's `<` (requires) and `<=` (invariant): `check` L24, L34, `precondition` L42, `invariant-entry` L52. Pass both modes, native-ok; lint clean. The call and loop functions were added after the first run of the two checks (header says "each function before its first run"); I edited that comment line after the last run (`--check-headers` ok, not rerun).

## Added message (keeps pair)
(1) plain `mv` to `internal/pending/m4.8/s1/keeps-held/`; (2) the pin's comment names the held pair and S9; (3) `mine.py partp` globs, so it no longer prints them (no edit); (4) headers ok. All of it is in `3ec5331046`. Full `lint_viper.py` over the kept Viper of my files: dead and param_static pairs 8 files clean (the then-uncommitted 1L lint), equal pair 4 files clean.

## Not run
The new pairs on the base (but the one above); `run_contracts.py` over the new twins (none has a `main`); check.sh. No counsel call, no commit, no process left.
