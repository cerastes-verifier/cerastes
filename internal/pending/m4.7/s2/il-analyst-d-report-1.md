# il-analyst-d report 1 (M4.7 s2, Part X second round, the VIR's half)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s2. [R] = read in code or output produced this session; [I] = inferred.

## Outcome
[R] Points 1 to 6 are done, the tree builds (with edg-backend-c's encode.cpp), `format.sh --check` conforms, the VIR self-test has 0 problems (4849 lowering cases, 1474 rejections); against
`$S/base/st` only `fnptr_*` files are new. Silicon on the 9 `fnptr_*` cases that differ from il-analyst-c's: all match their header lines. Not run: `run_tests.py`, corpus regeneration, `vprdiff`.
[R] Two things need you: the lint refuses one shape that now verifies (below), and audit probe e03 still fails, for a reason that is older than this row.

## Built
- vir.h / vir.cpp: `atom_pointee`; `Cover` / `implicit_cover` / `cover_leaf` (cov_of's test; cov_of and leaf_cover_read call them); `static_of_implicit`; `static_handed_out(program, s)` (returns the handing
  function); `static_refused_on(f, s)` -> `None|Block|HidesBlock|Unclear`; `static_can_hide_block` re-based; `static_unclear_output(f, s)` (edg-backend-c asked for the atom).
  `static_can_cover` and `static_covers_output` are removed.
- lower.cpp: `may_cover`: on a function without a body a `static` local's atom covers only when handed out. Twice row: its own message when one of the two atoms is a `static` local's (category and
  position unchanged). Facts under `!cov` when two `static` locals or more cover.
- check.cpp: `bodiless_statics` recomputes "handed out" and (A), (B), (C) by the same functions.
- selftest_cases75.inc: handed out by owns / reads / live / a parameter, not handed out, listed leaves, the message, two covering locals; rejections for (A) (also by `live`), (B), (C: load, array
  element, struct sub-object, member under `live`, array local). Changed cases of this session: `fnptr_decl_covered_output`, `fnptr_rej_decl_cover_{hides,brings}_block` now need a handing function.

## Readings of the rule I took (check them)
1. The restriction on a method without a body applies to `static` locals' atoms only; the borrow of an `owning` parameter covers as before (restricting it would move existing programs; il-analyst-c's
   `p2.c` missed leak is therefore unchanged).
2. (C) under `live`: only the whole local counts as covered (a member has its own liveness cell); a range output is never "listed".
3. "Handed out" follows cov_of exactly, so an output on a global place (partnerless `owns(g)`) would count too, not only the result or a parameter (conservative) [I: whether such an output is accepted at all].

## Needs you
1. **Lint** (lint-owner's file): two `static` locals covering a bodied function's output (`w02.c`, `f01`) now verify (before: `cerastes bug`, exit 3), and `scripts/lint_viper.py` refuses the
   output-amount line (`perm(lvloc(block_of(res)).lv) - ((none + X) + Y)`: "the method holds no group"). My self-test case `fnptr_decl_two_statics_cover` fails the lint for that reason (2 problems in
   47 `fnptr_*` files; the other 45 to 46 are clean). Either the lint learns the form, or drop the case and the `statics` counter in `cov_of` (4 lines).
   [R] No `.vpr` under `$S/base/vpr` has a cover of two locals (scan `il-analyst-d/twocov.py`; it finds f01's).
2. **e03 cannot be a must-verify as written.** New build: `e03_correct_rejected.c:21: permission: returns without owning the static local n`. The same shape with a file-scope `int n` in the `requires`
   of `put` and `use` (`il-analyst-d/e03g.c`, no static, no cover) fails the same way on the BASE binary (`frozen/base`): an older incompleteness when a declared-only function consumes the object.
   With `put` handing the object back (`e03v.c`) it verifies. Pin that form, and e03 as a known limit [I: liveness-cell aliasing in the lend; cause not established].

## Audit X probes on the new build (single runs) [R]
e02, e12: `unsupported_declaration` (C). e14, e05, e11: verified. e10: the new message. h01: error in `where` ("returns `*r` without holding it"). f01, f02: verified (were exit 3). g02 (the other
unit's side): verified. Wrapper case (two `static int` beside a wrapper of a declared-only `int*`, `w01.c`): verified (lint: item 1).

## Small
My Silicon runs used il-analyst-c's `silicon.sh`, so their logs are in `$S/il-analyst-c/logs/` (same-named ones of the fnptr_decl cases overwritten). No process of mine is left.
