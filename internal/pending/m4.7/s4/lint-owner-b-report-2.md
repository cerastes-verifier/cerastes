# lint-owner-b report 2 (M4.7 s4): the two false refusals of test-mutator-b

**Outcome: both fixed in `$W/scripts` and in `side722/scripts`. NOT applied to `sidestr`: one hunk touches lint-owner-c's lines.** [R] The new W lint is clean on the refused Viper (554 files: `test-mutator-b/vpr1`, `vpr6`, `mirror/build/vpr`)
and on `c2/vpr` + `c2/st` (18937 files, 0 problems). No Silicon; no process of mine left.

## The rules (`lint_viper.py`)
- **(a)** `fnptr_compared` [R]: a variable is also accepted where it is one whole side of a `==`/`!=` that stands alone in its own parentheses and the other side is a value (name, literal, cell, `?:` arms, `old`): `n + ((f == 0) ? 1 : 0)`.
  The group is a `Bool`, so what is outside it is no use of `f`. `n + (v) == 0`, `(n + v == 0)`, `(v == n + 1)` beside arithmetic, a `v` arm: refused as before. The number compared is still judged.
- **(b)** [R] The methods of a type WITHOUT a branch may also hold a `requires` that names a global when it is, canonically, one of the trusted `program_start`'s `ensures` that states layout alone (`fnptr_global_layout`: `len == N`, the
  `lvloc` tie, places apart, and the quantified lengths of an array of structures or a matrix; never an `acc` or a value). Sound: facts of the `Block` domain's functions, the same in every state, already assumed from the trusted start, and a
  `requires` is checked at each call. The case arises when the entry is the only function with a body, so no `requires` of a C function can be the witness. The quantified form was refused too (probe `lint-owner-b/r2/probe/main_only_layout.c`,
  3 lines under the old lint), though no test has it.

## Tests [R]
- New: `FnptrComparedTests`, `FnptrGlobalLayoutTests` (passing and failing per rule), one method in `CellClassTests`, five units `testdata/q76_cells/main_*` (the lowering's text; the layout one from `frozen/c2` through the no-Silicon hook).
- W: the function-pointer classes of `test_lint_viper` 105 OK; `CellClassTests` + `FnptrClassTests` 14 OK. side722: 82 and 14 OK. A scratch copy of sidestr with the patch: 112 and 15 OK. Whole suites: not run (yours).
- Mutants: `lint_mutate` new against the old lint over `testdata/q76_fnptr` + `q76_cells`, the function-pointer and cell classes, at most 12 per file and class: 0 regressions. The clean ones are `fnptr-branch-dropped` (15, the class's stated limit) and
  one `static-atom-bodiless` (clean under the old lint too). Two of the 15 are on `main_compare`, which the old lint refused as a whole for (a): its only complaints on those mutants are (a)'s.

## For sidestr
- `s4/lint-owner-b/r2/b722-on-sidestr.diff` (3 files), made against sidestr's files as of 04:45Z; `patch --dry-run -p1 -d $S/sidestr` passed then. The one conflict was the signature and docstring of `lint_fnptr_contract` (lint-owner-c added its
  string paragraph there); the resolved version keeps both. Also copy `$W/scripts/testdata/q76_cells/main_*` (10 files).
- A `lint_mutate` run from `sidestr/scripts` (not mine) was live at 04:56Z, so apply it when lint-owner-c is done.
