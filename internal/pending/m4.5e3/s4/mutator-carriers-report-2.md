# mutator-carriers report 2 (M4.5e3 session 4)

W = the worktree m4.5e3; S = W/build/m4.5e3/s4; X = S/f2-wt; O = S/mutator-carriers. `counsel` calls: 0. No permission denied. No commit.

## (1) Commit 5: CARRIERS F3 LANDED (in the state file)
- W/tests/memory/negative/: forall_global_contract_{chain,conv,formal,struct_past}_wrong.c (git add -N); rows L31, L31, L19, L22. No count pin of scripts/test_run_tests.py changes.
- forall_global_contract_reject.c: one row more, `rejected cerastes-unsupported_expression @ L156` (predicate `over_global` quantifying over `g`, record 0041 item 12). I removed one blank line above the code so that no older row moves.
- Harness on frozen f3, both modes: 8 passed (four carriers), their vpr lint clean; reject file 2 passed; `--check-headers` 15706 ok.
- Probed beside it (no prover): a predicate applying a `pure` function at `g` is refused too (0041 item 12, or a record 0070 rule about the predicate's shape).

## (2) Commit 6's tests in X (S/f2-wt)
- The four carriers and the new reject file copied to X (git add -N); run on frozen m1: the four carriers 8 passed (the reject file was not run in X; X's text equals W's).
- New pair: tests/memory/pure_range_beside_struct.c (verified, native-ok) and tests/memory/negative/pure_range_beside_struct_wrong.c (postcondition @ L23). On frozen m1: pass in both modes. On frozen base: both
  exit 3 `internal_inconsistency: a struct has no cell fields of its own`, both modes. (I added `(void)a;` to the positive after its first run failed native-ok on an unused parameter.)

## (3) Commit 6's carriers: S/carriers-f2.md
Every limit of rules.md (f) has a must-fail that turns red. The lint's verdict is OPEN in every row (F2's rules not there yet): re-lint O/f2/plant/*.vpr with lint-owner3's final lint.
**Two drafts to land** (O/f2/drafts/, headers written; both modes through the driver with frozen m1 give exactly their rows):
- forall_member_two_arrays_wrong.c: `check @ L22`, `invariant-entry @ L30` (one member array read as another in code; X's must-fails have one member array only)
- forall_member_loop_unwritten_wrong.c: `uninitialized @ L26` (a loop's flag row; no X test has one)

## Not run
`run_tests.py` over the two F2 drafts (the driver was run per file and mode); the lint on F2 plants; `viper_mutate.py`; c++20 plants.
