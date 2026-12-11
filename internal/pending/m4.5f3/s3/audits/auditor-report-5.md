# Auditor report 5: Audit GL2 (M4.5f3 session 3, re-read of the lint's Part G fixes)

Snapshot `2d82139c` (`refs/tmp/f3-s3-snap-gl2`) in `m4.5f3-audit-gl`, diffed against `640a3eee` (`refs/tmp/f3-s3-snap-gl`). Oracle: the base lint at `6cbd327f`; `lint-owner/base/scripts/lint_viper.py` is byte-identical to it [R, `cmp`]. Probes and outputs are in `build/m4.5f3/s3/audit-gl2/`:
- generators `mkprobes.py` and `mkprobes2.py` (edits of the three new fixtures in `scripts/testdata/part_g/`, with the map rows shifted)
- probes in `probes/` and `probes2/`
- outputs `new.out`, `new2.out`, `base.out`, `base2.out`, and `rerun_probes{,2,3}.out` (the round-3 probes under the new lint)

No Silicon was run. Lint runs were sequential (one JVM at a time), and no process of mine is still running.

## Verdict

- **Blocking: none.**
- **Should fix (1).** The cell-read rows are compared after `norm_viper`, which drops every grouping parenthesis. So a `d_<t>` row over another cell passes as "this very text" (finding 1).
- **Notes (5).**
- **Round-3 findings are closed** [R]:
  - The blocking finding (a getter unit under `old`) is closed: `g01` and `g22` are now refused, with twins for `old`, `forperm`, `unfolding`, `acc` and `wildcard`.
  - The should-fix (G2 keyed on spacing) is closed: `s05a`, `b`, `d`, `e`, `f`, `s12`, `s13`, `s16` and the new `probes2/s04` are refused.

Answers to the briefing's question:
- **The pf widening (item 1)** admits no hand-made shape that hides a failure. Every edited row is refused: missing, weaker, after the statement, over other arguments, `|| true`, or separated by a label (c01 to c06, c17) [R].
  - Also refused [R]: a callee whose `requires` reads memory (c07), a `pf_` method (c08), and a bodyless callee with `ensures false` (c09, by the older rule).
  - A precedence-regrouped row passes (c19) [R]. That fails closed, because Silicon checks the application's precondition itself (note 1).
- **The cell-read widening (item 2)** refuses the following [R]:
  - no rows (l05)
  - a missing perm row (l02) or d row (l01)
  - a d row over another index (l06) or after the statement (l07)
  - a nested `loc` (l09)
  - a `.d_int` read (l10) or a `.lv` read (l11)

  It admits a d row over another cell by regrouping (finding 1), and reads without the null, lifetime and bounds rows (note 2).
- **Real locals and checks.** The older rules decide as before.
  - A cell read in a real `Int` local's assignment or in a `check`'s `assert` is policed by no row rule, in the base or now (`probes2/l17` and `l16`) [R].
  - A `pf_` application outside an exact `v_x__k := value` line is refused by the older rule: bare call (c15), two targets (c16), `while` condition (c14), `inhale` (c13), trailing statement (c10, c11) [R].
- **The new skip in `lint_pf_applications`** covers only `GHOST_ASSIGN_RE` lines of body methods that are not `__wf`, whose whole right side passed the grammar and the rows [R, code `:17376`, `:17455-17463`]. Because real and ghost `Int` locals share the `v_<name>__<k>` names, that set includes a real `Int` local's assignment (note 3).

## Findings

1. **Should fix: a cell-read row "with this very text" is matched modulo grouping.**
   - Location: `scripts/lint_viper.py`, `ghost_cell_reads` (`:17225-17227`), which uses `_assert_run_norms` (`:17189`) and `norm_viper` (`:1281`). `norm_viper` drops every parenthesis that does not follow a name.
   - Probe `audit-gl2/probes/l08d_d_row_grouping_only.vpr` is **clean** [R]. It reads `loc(block_of(v_a__0), offset_of(v_a__0) + v_i__2 * 0).v_int`, which is `a[0]`. The perm row is exact, but the d row is `assert loc(block_of(v_a__0), (offset_of(v_a__0) + v_i__2) * 0).d_int`, which is cell 0 of the block: another cell.
   - `l08_rows_grouping_other_cell.vpr` (both rows regrouped) is clean too [R]. The legitimate regrouping `l08c` is clean, as it should be.
   - Why it matters [I]:
     - Silicon checks the read's permission by itself. A wrong perm row then fails as `insufficient.permission` on the statement, which `src/driver/report.cpp:151-155` and `:183-197` turn into a tool failure.
     - Silicon never checks `d_<t>` by itself. So the d row is the one row this rule exists for, and it can sit over another cell, hiding an uninitialized read.
   - Severity is should fix, not blocking, for two reasons:
     - The encoder prints the read and its rows from one cell [I]. The fixture's rows at `ghost_loop_prefix.vpr:132-133` are textually identical to the read at `:134` [R].
     - The base admits a real `Int` local's read `v_n__1 := loc(...).v_int` with no rows at all (`probes2/l17_real_local_read_no_rows.vpr`: clean under the new lint; the base refuses only the `Seq[Int]` declaration at line 99) [R]. So no class beyond the base opens.
   - The lint-owner's battery flagged the same blindness for the pf rows as an "equivalent" mutant: the `(a)` parentheses of the substitution, which `norm_viper` drops.
   - Fix: compare the row's cell text with whitespace removed only (`_squash`), not with `norm_viper`, and add a must-fail twin in the shape of `l08d`.

## Notes

1. **The pf rows are grouping-blind too, and fail closed.** `probes2/c19_int_param_row_regrouped.vpr` is clean [R].
   - The callee is `requires p_k__1 * 0 == 1`, applied to `1 + 5`. The correct row is `(1 + 5) * 0 == 1`, which is false; the probe's row is `1 + 5 * 0 == 1`, which is true.
   - Silicon checks a function's precondition at every application in a method body [I, Viper semantics]. The statement line has no map row, so `report.cpp:151-155` reports "the position map does not explain". A hand-made map row there with any id fails `reason_ok` (`:183-197`).
   - The same `_squash` fix as finding 1 would make the row match exact.
2. **A ghost cell read needs only the perm and d rows.** The encoder writes five: null (`:129`), lifetime (`:130`), bounds (`:131`), perm and d.
   - `l03_bounds_row_missing` and `l04_null_life_bounds_missing` are clean [R].
   - This is the documented design (the lint-owner's report, item 2), and it matches the base's treatment of a real local's read (l17, no rows at all).
   - Not determined: whether a held cell permission implies in-bounds and live in the memory model, which would make those three rows redundant. The memory-model record (who grants `acc(loc(b, k).v_t)` only for `0 <= k < len(b)`, and whether freeing exhales the cells) would settle it.
3. **The pf widening reaches real `Int` locals.** `GHOST_ASSIGN_RE` matches every `v_<name>__<k>` (`:16956`).
   - So `v_x__k := pf_f(args)` with the rows is now admitted for a real local too. The base refused every `pf_` application in an assignment (`base.out` c00).
   - Nothing is hidden [I]: a `pf_` callee is a Viper function with a body (c09: bodyless refused), its `requires` are memory-free (c07), and Silicon re-checks them at the application.
   - The same name-sharing limit as Audit GL note 4. A ghost-only prefix would let the lint confine it.
4. **The residue words are matched only when followed by `(` or a space** (`:17449`). `wildcard)` or `wildcard,` on a G4-owned `assert` line escape the new check.
   - Harmless [I]: `acc(`, `perm(`, `old[` and the rest are refused by the pattern itself or by older rules (`g19`). A bare `wildcard` term asserts nothing false.
   - Not probed.
5. **Housekeeping.**
   - My first lint run wrote git-ignored bytecode caches in the snapshot worktree, at 11:35: `m4.5f3-audit-gl/scripts/__pycache__/run_tests.cpython-314.pyc` and `scripts/viper_tokens/__pycache__/token_check.cpython-314.pyc`. Later runs used `PYTHONDONTWRITEBYTECODE=1`. I left them, since they are outside my directory.
   - The base runs had no `CERASTES_JAVA`/`SILICON_JAR`, so the base's token-level check did not run. Every base comparison above is per-file rule output, unaffected by that.
   - Both runs print the directory-level "no MANIFEST" line for the probe directories, as in round 3.

## Round-3 probes re-run under `2d82139c` [R]

The outputs are `audit-gl2/rerun_probes.out`, `rerun_probes2.out` and `rerun_probes3.out`.

- **Problem counts unchanged** for every probe I had judged refused (g02 to g10, g12, g13, g15, g16, g19, g21, l03 to l05, s03, s04, s05c, s07, s09, s10, s14, m25), and for every one I had judged clean and harmless:
  - g11, g14, g18
  - l01, l02 (Audit GL note 3, unchanged)
  - s01, s02, s06, s08, s11, s15
  - the controls
- **Newly refused**, with the new messages:
  - g01 and g22 (residue `old`)
  - g17 and g20 (one more message)
  - s05a, b, d, e, f, s12, s13 and s16 (exact statement)

## Reproduced [R] and not reproduced

**Reproduced:**
- the base copy is identical to `6cbd327f`
- the diff (`scripts/lint_viper.py`, +175/-28)
- the 47 new probes (41 + 6), under both lints
- the round-3 re-run
- the twins for item 3 exist in `test_lint_viper.py`: `test_old_and_state_words_stand_on_no_line_that_a_getter_owns`, nine words and spellings
- the twins for items 1, 2 and 4 exist: `test_a_pure_application_is_the_older_rules_in_every_other_context` and `test_one_sequence_locals_invariant_in_two_loops_is_clean`. I found them by `grep`, but did not run them.
- the driver's fail-closed handling of unexplained or wrong-reason Silicon errors (by reading `report.cpp`)

**Not reproduced** (time box):
- the 2212-test run of `test_lint_viper.py`
- the lint over `g1/run2/selftest` (4410 clean) and `g1/run2/vpr` (4 MANIFEST problems)
- the differential (0 newly refused, 126 gone lines all in `ghost*` files)
- the 47-mutant battery
- `test_lint_mutate.py` and `test_viper_tokens.py`
- Silicon's behaviour on c19 and l08d. A `build/cerastes verify` of a C file cannot produce them; running Silicon on the probe files with their maps would settle it.
