# il-analyst-1 state (Part W; role il-analyst, files: src/vir/**, src/viper/**)

Started 2026-12-01 ~16:35 UTC. Base 8ae0d0f2. Lane il not yet usable (box.env absent at first check).

## Files held
src/vir/lowered.h, src/vir/lower.cpp, src/viper/emit.cpp, (W3:) src/viper/selftest.cpp, src/viper/selftest_cases39.inc (new)

## Done
- W1: LMethod::head_comment (lowered.h); emit.cpp method() appends " // <head_comment>" to the head line.
- W2: lower.cpp: witness_pointee, params_witness(f) (formals then result; param leaves of by-value structs included),
  globals_witness() (every global/static local whose innermost array element is a structure); set in function(),
  wf_method(), program_start_method(). Mac compile OK, format clean.
- LMethod constructions from a C function's parameters: function() (own method + bodiless branch, same `m`), wf_method()
  (`__wf`, covers pure functions too). program_start_method(). Other LMethods (alloc_*, zero_arr_*, copy_arr_*) have no C formals.

## State (after il02)
- il02 = refs/tmp/e1e2f-il02 (15ef3b0bc4): W1+W2+W3 complete and proved; lane il clean at il02 (mutant/probe refs il02m, il02p exist: never join).
- Keep copies: build/m4.5e1e2f/lower.keep.il02, cases39.keep.il02.
- Runner: `. build/m4.5e1e2f/box.env && build/m4.5e1e2f/il-run.sh <ilNN>`; then in lane: `bash build/il-cmp.sh build/e1e2f-<ilNN> build/e1e2f-base`. Base output: lane il build/e1e2f-base (3631/586).
- Next: report written (build/m4.5e1e2f/il-analyst-report-1.md); stand by for audit round LW's fixes. Do NOT start the check.cpp re-pointing (q429) until told.

## Snapshot table
| ref | what | (a) | (b) | (c) | (d) | (e) |
| il02 | W1 LMethod::head_comment + emit; W2 params_witness/globals_witness in function(), wf_method(), program_start_method(); W3 12 cases e1e2w_* (selftest_cases39.inc) | Mac compile + format clean | 3643 / 586, 0 problems (base 3631 / 586) | 12 passed (run_tests --expect-passed 12 over build/e1e2f-il02-new) | 6536 identical, 726 differ only by witness, 0 other, 0 missing; every .map identical | 2 mutants (entry from the first struct of the program, in params_witness and in globals_witness): 11 of the 12 new cases fail (5 program_start cases, 6 function-head cases); the no-entry case is unaffected |

## Task 3 (question 429), done
- il03 = refs/tmp/e1e2f-il03 (9724ec1bd1), parent il02; differs from il02 in src/vir/check.cpp only: 14 token swaps M4.5e2 -> M8 (1847, 2026, 2511, 2851, 2881, 2889, 3046, 3107, 3118, 4392, 4425, 5900, 5905, 5959). Lane il clean at il03. Keep copy build/m4.5e1e2f/check.keep.il03 (il02's: check.keep.il02).
- Proof: format clean, Mac compile ok, 14 changed lines each equal to il02's with the token swapped back, 10 lines left naming M4.5e2, self-test 3643/586/0 problems, 7286 files byte-identical to il02's.
- il-run.sh takes SNAP_BASE=refs/tmp/e1e2f-il02 for the parent. Worktree src/vir/check.cpp now holds the il03 text (14 lines changed vs HEAD).
- Next: stand by (advisor's answers to questions 1 to 4; audit round LW).

## Task 4 (question 431), done
- il04 = refs/tmp/e1e2f-il04 = f773713b70dbe810a700ae59ee39446133ee5aa8 (= il04e, the proved run; parent il02): selftest_cases39.inc +25 lines, case e1e2w_by_value_structure_pointer_leaf. il04, il04a-d earlier names were failed or racing runs (the ref il04 was re-pointed to il04e's commit). il03 untouched (check.cpp il03 text in check.keep.il03; worktree check.cpp is il02's).
- Lane il clean at il04. Use build/m4.5e1e2f/box_lane.il.sh (a private copy of scripts/box_lane.sh: edg-backend edits the shared one and it broke mid-run twice).
