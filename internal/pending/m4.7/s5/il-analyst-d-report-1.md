# il-analyst-d report 1 (M4.7 s5, Commit 6b): the read row for a lent table of function pointers (Audit K, S1)

## Outcome
S1 is repaired. All of its forms (n8, i12, n4, n2, n7) verify in C23 and C++20, and their wrong twins fail `check` at the marked line [R: il-analyst-d/out, run.sh]. One row, **in the callee's `ensures` only**
(found by patching the kept Viper: ensures alone repaired all forms; `requires` and the caller's rows need nothing) [R: il-analyst-d/pv/*.ensures.vpr].

The same loss existed for **K members of structure elements** (p7) and for **matrix-row ranges** (p12), both through parameters; the same row repairs both. A `const` table of structures does not exist (S15).
Single-cell `reads(*p)` does not lose values (p1, p10, p11), so nothing was added for it. [R]

## What changed (in `$S/q749-wt`, uncommitted)
- `src/vir/lower.cpp`: helper `is_fn_pointer` (used by `no_range`), and in `range_atom_value` the row `v == v` per leaf, under `site.in_ensures && !owns && !site_array(site) && is_fn_pointer(l.type)`, with a comment saying why.
- `src/viper/selftest_cases84.inc`: `fnptr_kc_two_lends` (verified) and `fnptr_kc_two_lends_wrong` (`check`). Without the row the first fails `use`'s postcondition in Silicon [R: pv/st_norow.vpr].
- Patch of these two files against ref q1: `$S/il-analyst-d/fix.patch`. The lower.cpp hunk applies to `$W` (`git apply --check`); cases84 exists only in q749-wt so far [R]. lower.cpp is identical at p1 and ed950f3c [R: diff --stat].
- **Lint owner:** `$S/il-analyst-d/row.md` (exact text, bounds, trigger, position). The current `$W/scripts/lint_viper.py` refuses the row (2 problems on the double-lend case) [R].

## Proof
- Self-test: 5121 lowering / 1529 rejection, 0 problems. 10 existing cases gain exactly one row each (fnptr_arr_{copy,quantified_call,range} and their wrong forms, fnptr_kc_{range,range_long,range_untested,holds}), nothing else.
  These 10 and the 2 new ones give their `expect:` results in Silicon. [R: rowdiff.py, sil.sh]
- Full regeneration of `c6-wt` (tests and doc examples) with q1 and new: 14866 runs expected, 14843 written; the same 23 are missing with both (2 `fnptr_tab_struct_array_init*`, which q749 lacks the later encoder change for and
  which lend no range, and 21 vlibc fixture tests tied to their own tree). **36 files (18 tests x 2 modes) change by exactly one row (+2 map entries); nothing else changes.** [R: regen/rowdiff.txt]
  Tests: fnptr_forall_{call,same}; fnptr_tab_{matrix_row_parameter,range_arithmetic,range_decay,range_reads,range_struct}; negative/fnptr_forall_{call_hole,call_without,same_partial};
  negative/fnptr_tab_{matrix_row_parameter_short,range_arithmetic_past,range_decay_part_long,range_reads_index,range_reads_short,range_reads_store,range_struct_index}; doc example `function_pointer_table.c`.
- These 18 run in Silicon with q1 and new (36 runs): exit codes identical, verdicts match their `expect:` lines. [R: c6-cmp.log, judge.py]
- q749 tests: Viper changes in 11 tests x 2 modes (26 rows), nothing else. 83 runs with q1 and new: only `fnptr_kconst_two_lends` (exit 3 -> 0) and `_wrong` (3 -> 1, now only L65) change [R: q749-cmp.log].
  The remaining judge.py mismatches, identical with both binaries, are diagnostic codes that my script does not map to the harness's names (rejection tests).
- Times: no program is slower by more than a third. Under load some runs looked up to 2x slower; rerun three times one at a time, q1 and new agree (e.g. forall_same_partial c23: 6.5/6.8/5.3 s against 6.0/5.6/5.3 s). [R]

## For you to decide
1. **Arrays held whole still lose the values** (excluded by my brief): `reads(gt)` on a mutable global table (p13) and `reads(p->tab)` on a member (p14), lent twice in one expression, give `error: check: this check may not hold`
   on a correct program. Fail closed. For p13 the same row in the callee's `ensures` repairs it [R: pv/p13_row.vpr] (that is dropping `!site_array(site)`); p14 takes the other path (`arr_quant`), not tried.
   I recommend a sentence in record 0076 item 10 and a pinned known limit, unless you want the wider form in 6b.
2. **Older, not K:** a `bool const *` read range lent twice loses its values too (t2, `check` on a correct program), on base0 (58d8bcb6) as well [R]; not tried on `main`. A handoff note, not this commit.

## Notes and not run
- `q749-wt/build/cerastes*` are now the new binaries (copies in `il-analyst-d/bin`); `frozen/q1` is untouched.
- `scripts/format.sh --check` in q749-wt flags `src/vir/check.cpp` and `selftest_cases83.inc`, which I did not edit; my two files pass. [R]
- Not run: `run_tests.py`, `check.sh`, `rejections.py`, `test_lint_viper.py`, mutants. No process of mine is left.
