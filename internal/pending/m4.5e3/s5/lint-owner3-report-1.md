# lint-owner3 report 1 (M4.5e3 session 5): Audit CL's holes

W = the worktree m4.5e3; S = W/build/m4.5e3/s5. Landed in W/scripts, no commit. `counsel` calls: 0. Verifier (Silicon) runs: 0. No permission denied.

## Built
- **B1** (`_between_problem`): between a `check`'s binding and the last row that uses it stand only blank lines, assertions, `t__M := perm(lvloc(..).lv)`, and a later argument's binding, the temporary of either of the two named on no earlier line of the method and not in the bound value.
- **B2** (`_unrowed_read`): the argument's rows are asked among the assertions directly before the binding; the run ends at the first statement that is no assertion and at a user quantifier's row.
- **B3** (`_flag_line_reads`): a loop's flag line is a line the map calls `uninitialized` whose conclusion is `L.d_<t>` or a chain of one `L` ending in `false`. A place row (`internal`) does not count.
- **S1** (`_tests_location`): every arm of a chain has an equality with a side `L` or `block_of(L)`, or (no equality) the permission variable named after `L`. Flag chains (`L.d_T`) are judged too. A side, not the left side: a legal file prints the read on the right.
- **S2**: a loop's framing row counts for `L` only where `L` is the left side of one of its tests (`L==`, `block_of(L)==`; for a global array `GB_g()==`).
- **S5**: a binding that no row names has its rows asked too. A fact row that reads `L` in place of an unused local is not refused (same state, no verdict changes): listed.
- **mutator-tests3's loop** (count `x.top` of a local structure): admitted in loop rows where the method holds `v_x__N := alloc_struct_..()` (`_local_structures`).
- **S3** (`lint_mutate.py`): the binding and its rows moved above an assignment; permission and flag rows dropped from the run directly before the binding only, for each read of a compound value; a later arm behind `null == null`; a loop's own framing rows alone. No new class name (65).
- Tests: `QuantifierArgumentRowTests` (the audit's plants as twins, one listed limit); `ARG_FILES` has 13 fixtures; 8 new fixtures `testdata/fq/arg_*` (the audit's programs, byte-equal to what W's build writes but for paths).

## Seen (before the suites)
- Quantifier files of S/asm (vpr, st: 1,994 of 25,576) and of S15's joiner proof (1,888 of 25,468): 0 with a message, on the code as landed.
- The `fq-arg-*` mutants over the 13 fixtures: 0 lint clean.
- `QuantifierArgumentRowTests` + `QuantifierArgumentReadTests`: 27 OK. The ARG mutant test and the class-count test: OK.

## Suites
On the landed files: `test_lint_viper` 3,590 of 3,590 OK (8 shards), `test_lint_mutate` 234 of 234 OK (8 shards), `test_viper_tokens` 126 OK (1 skipped). The viper shards ran on my copy of the scripts, which differs from the landed `lint_viper.py` by one docstring edited after they started; the mutate shards and the token tests ran on W/scripts. Not run: check.sh's lint stage (edg-backend-3 lints S/asm).

Hashes (LINT FINAL, 23:19Z; unchanged at 23:55Z): see S/lint-owner3/hashes.txt.

## Not built
- **S4** (not now, orchestrator). Line for m4.8.md: "`lint_viper.py` (check.sh only) refuses a legal loop whose invariant quantifies over a member array (`p->items`, `gs.items`) with a global scalar as its count (`forall(nonneg, p->items, gcnt)`): the framing row's test `slot == loc(GB_g(), 0)` is no place the lint lists (`loop_member_places` takes a member slot or a name). Older than A1 (refused with a literal count too). Fail-closed. Fix: list that cell row as a `slot` place."
- The older false refusal of lint-owner2's report (a scalar global declared before a structure global): untouched.

## For record 0082 item 11 (replaces lint-owner2's two sentences)
"(6, Part A1) A count read from memory: a `check` binds it to a local assigned once, by reads whose permission and flag rows stand directly before it under no condition the value does not imply; between the binding and its last row stand only the lines the lowering writes there; no antecedent reads the location again. A loop's quantified clause that reads a location no binder names has its own `uninitialized` flag line since the clause before it and, where the read stands behind a test of its own place, a `permission` row of that location in each framing run; every arm of a read chain tests the location it reads. Not seen: that the argument is the right read or of the right state (the `f__wf` ghost; contract, call, return and a `check`'s rows, two arguments sharing one local included), that the place side of a test is the right place, that the argument's overflow row is there, a local named array's `a[j]` without rows, the flag line and framing rows of a binder-free read in a plain clause, and a `check`'s row that reads the location where an ignored argument's local stood."
