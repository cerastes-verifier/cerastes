# Test-mutator report 13 (instance 7): audit round H5, finding 1

Outcome: done. The tie is restored by exactly the one line the auditor tested; six refusing twins on the real one-row fixture fail with j6's lint and pass with this one; nothing else moves (set differences empty over all corpora). Nothing committed.

## The one-line diff (`git diff refs/tmp/e1e2e-j6 -- scripts/lint_viper.py`)

```
--- a/scripts/lint_viper.py
+++ b/scripts/lint_viper.py
@@ -6284,6 +6284,7 @@ def lint_index_length_facts(src: Source, decls: list[Decl], add: Callable[[int,
                     # the matrix's own row count R, ... `int a[][1][3]`)
                     lens.setdefault(key, {}).setdefault(_block_key(ir, 0, nkey[0]), set()).add(nr)
+                    tied.setdefault(key, set()).add(_block_key(ir, 0, nkey[0]))
             if len(ir.binders) >= 2 or (shape is not None and shape[0] == "lens"):
```

No other line of scripts/lint_viper.py changed (no amount, guard or kept-flag function touched).

## Comparison with the auditor's copy

The auditor's scratch copy `~/cerastes-e1e2/audit/build/audit-H5/fix/scripts/lint_viper.py` (box host side) and the worktree's scripts/lint_viper.py have the same sha256, `f8659209fdbdea2759d9b39d9c7bf1b96909e78006c4e649699f9c57e6e79024`. Identical.

## The new tests (scripts/test_lint_viper.py, class `AuditC4OneRowTests`; +38 lines)

Mechanism: the two-binder row `forall k, j :: { loc(member(loc(block_of(p_a__0), k), 0), j) } (<range of k> && 0 <= j && j < 1) ==> <tail>` is inserted as a NEW line before the clause's `acc(lvloc(block_of(p_a__0)).lv, amt_0)` line of `scripts/testdata/lint_step/real_rowparam_one_row.vpr`, the position map renumbered (`PartEGlobalMatrixTests.insert_line`, the repo's own helper), and the test asserts that the problems at the INSERTED line (`t.vpr:<n>:`) are non-empty and all say "the row over the array member 0 ... allocation's own array member". So a refusal comes from the row's own line, not from a map mismatch.

Twins, all six subtests of `test_a_two_binder_row_over_the_matrix_members_rows_block_is_refused`:

| clause | row tail | j6's lint | this lint |
|---|---|---|---|
| requires | `acc(<loc>.v_int)` | FAIL (clean) | ok |
| requires | `acc(<loc>.d_int)` | FAIL | ok |
| requires | `<loc>.d_int` (flag row) | FAIL | ok |
| ensures | `acc(<loc>.v_int)` | FAIL | ok |
| ensures | `acc(<loc>.d_int)` | FAIL | ok |
| ensures | `<loc>.d_int` (flag row) | FAIL | ok |

Before/after run (final snapshot refs/tmp/e1e2e-tm-h7): j6's lint_viper.py plus the new test file in a scratch copy (lane il, build/e1e2e-h6/old/scripts, internal/ and testdata linked): `Ran 6 tests ... FAILED (failures=6)`, the six subtests above; with this lint: `Ran 6 tests ... OK` (about 0.7 s). The fixture stays clean: the existing `test_the_real_text_of_the_one_row_parameter_is_clean` passes before and after (unchanged).

One control, NOT a twin: `test_the_two_binder_rows_without_the_added_line_stay_clean` inserts a harmless `requires p_a__0 != null` line with the same renumbering and expects no problems. It passes with both lints (pass/pass); it shows the renumbering alone refuses nothing. Keep or drop it at the orchestrator's choice.

A first attempt (snapshot refs/tmp/e1e2e-tm-h6) is superseded: it inserted rows without renumbering the map and its old-lint baseline lacked the `internal/` link, so its failures were for other reasons. Only h7's before/after counts.

Not added (not asked): twins for finding 1 (b) and (c), and finding 2 to 5 notes.

## The proof (lane il, HEAD refs/tmp/e1e2e-tm-h7 = j6 + scripts/lint_viper.py + scripts/test_lint_viper.py; `git status --short` empty; `git diff --stat refs/tmp/e1e2e-j6 HEAD -- src` empty)

1. `python3 -m py_compile scripts/lint_viper.py scripts/test_lint_viper.py`: compiled (also on the Mac before shipping).
2. `python3 scripts/test_lint_viper.py`: `Ran 1448 tests in 227.389s OK` (1,446 + my 2 new test methods; the six twins are subtests of one).
3. scripts/lint_viper.py (this lint), 0 problem lines over:
   - `build/e1e2e-j5/regen`: 7,577 files (the regeneration with the session's tests; the briefing's "build/e1e2e-g4/regen" holds only 54 files, the new tests, and is also 0 over its 54);
   - `build/e1e2e-g4/vir`: 3,631 files.
   j6's lint gives the same: 0 and 0 and 0.
   The final joined proof should repeat this on j6's own regeneration (the j5 regeneration is the j5 build's text, whose src is the final one per the briefing).
4. Set difference of problem lines, j6's lint against this one (sorted, `comm`): old-only 0 and new-only 0 over g4/regen (54 files), g4/vir (3,631), j5/regen (7,577) and `scripts/testdata` (176 `.vpr` files, 65 problem lines on both sides, the same 65). Empty, not even the twins show (they are in-memory mutants).

Tools: build/m4.5e1e2e/h6-proof.sh (copy in the lane's build/e1e2e-h6/), outputs build/e1e2e-h6/out/{old,new}.* in lane il.

Not run: scripts/test_run_tests.py and `run_tests.py --check-headers` (not on the briefing's list; nothing they cover changed).

## Limit (the auditor's, unchanged)

The refusal rests on `_SCALAR_ARRAY_FIELDS` having no field for member 0 in the unit, so the message reads "... allocation's own array member `None`". A unit whose type-keyed table has a field at member 0 is the known residue.

## Snapshot

Final scripts/ and tests/: `refs/tmp/e1e2e-tm-h7` (base refs/tmp/e1e2e-j6; differs from j6 in scripts/lint_viper.py (+1) and scripts/test_lint_viper.py (+38) only). The worktree's files equal it.
