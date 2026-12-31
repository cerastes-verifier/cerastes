# il-analyst-C3, report 2: question 2230's change (S19 session 1)

**Outcome: built; the text is final for the audit. Self-test 6230 cases, 0 problems, `selftest_cases74.inc` untouched; `between.py` and `unname.py` 0 problems on the self-test output and on `S/c4-regen`.**

- `capped` (`lower.cpp`, a `Sub` at the top gets no step): `mn__1 := ((perm(..) - (..)) < amt_0) ? (perm(..) - (..)) : amt_0`; further caps name `mn__1`; every other amount keeps its step.
- `between.py`: `c4-regen` 16,687 names, 0 problems; self-test output 2,965 names, 0.
- `unname.py` (extended: a first cap's operand may be a liveness amount less shares; two cases added to `--test`, which passes; copy before: `tools/unname.py.before-c4`): regeneration 19,893: identical 15,106, restored 4,787,
  failed 0; self-test: identical 5,237, restored 979, failed 0 (14 only new, 0 only base).
- **Files with the new line: 66 `.vpr` of 33 programs (78 lines)**; exactly these differ from `c3-regen`.
- **Time** (C23, this machine under load, two reps each, seconds, c3 binary then new): `negative/fnptr_join_returned_cell_wrong_more.c` (largest) 12.9, 13.6 then 13.6, 13.5 (same four errors at lines 40, 41, 59, 60);
  `static_local_ext_consume_two_locals.c` 3.4, 3.2 then 4.2, 3.1 (verified both). No difference beyond noise.
- Classification (`c4-classify.py`, C2's script taught the new step): 4,787 files differ from the base, 0 unexplained; items 1: 4,075; 2: 354; 3: 1,513; 4: 48; 5: 98. (C2's script as it was calls the 66 unexplained.)
- **`S/c4-capped.txt`: 1,561 `.vpr` of 793 programs**, the same list as `c3-capped.txt`.
- Lint (lint-owner's working copy) on 51 files with the shape: clean. `format.sh --check` clean. `part-a-shapes.md` and the state file are up to date.
- Not run: the lane (binary `il-c3` there is older than this change); Silicon on the capped programs; `tests/`; mutants. No counsel call.
