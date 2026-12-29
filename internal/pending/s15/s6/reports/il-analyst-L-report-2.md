# il-analyst-L report 2: Part E's lowering

Outcome: the forms lower as table T-R's texts and verify or fail as T-R says. One gap is left, in the lint (not my file): a loop over a mutable GLOBAL
array of such structures lowers and verifies, but lint_viper.py refuses the text.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15, S = W/build/s15/s6, b = S/il-analyst-L/b.

## Lint gap (for lint-owner)
- `b/g1.c` (static `struct item g[2]` with `const int id`, loop writes `g[i].count` in main) and `b/l2.c` (same with `owns(g)` in a callee):
  "a quantified loop `invariant` that is not one of decision 0059 item 8's four conjuncts" / "`forall` outside the shapes". The non-const twins lint clean.
- Cause: `_const_body` types a half row's place, but the array's base is `ga_g__0 := loc(GB_g__0(), 0)` and `temps` holds only `t__N`/`fz__N`.
- Fix tried on a scratch copy (`S/il-analyst-L/lintfix/lint_viper.py`): in `_const_body`'s loop, also record
  `^(?P<t>ga_[\w$']+) := (?P<e>loc\(GB_[\w$']+\(\), 0\))$` in `temps`. l2, g1 and c1-c7 then lint clean (8 files). Default deny is kept: the
  root is typed by `cerastes:struct-types` of the global and the suffix must still be in the word.
- No such loop is among T-R's hand texts, and I put no such case in 117 (the self-test's lint stage would fail until the lint takes it).

## Run, with result
- Build of cerastes, cerastes-fe, cerastes-vir-selftest: rc 0, no warning.
- `cerastes-vir-selftest`: 6214 lowering cases, 2012 rejection cases, 0 problems. Against `S/base/st` the only differences are the 13 `const_arr_*`
  files: every existing case's Viper is byte for byte the same.
- The 13 `const_arr_*` cases: `run_tests.py` 13 passed; `lint_viper.py` 13 files clean.
- C probes `b/c{1,2,3,5,6,7}.c`, c23 and c++20: c1, c2, c3, c7 verified; c5 fails `check` at line 41; c6 (all leaves const) fails `permission` at 28. As T-R.
- Asked forms: a mutable global structure holding such an array (`b/p2.c`) and a by-value parameter's copy (`b/p1.c`) verify in c23 and c++20, lint clean;
  with `check(0)` added each fails at that line only.
- `b/l1.c`, `l3a`, `l3b`, `l3d`, `l3e`, `l3f`, `l2`: const statics, const locals, ranges, uninitialized array, by-value result: the only failures
  are values the caller lent the half of and no `ensures` said (the base does the same for a scalar `const` member, `b/s1.c`).
- clang-format of my files (lower.cpp, selftest_cases117.inc, selftest.cpp): clean.

## Differences from the hand texts (`S/hand-r/`)
- r1: none (apart from where `fz_carr_` stands). r2: a `fz__0` temporary and two `assert` rows before the member-array freeze (the lint asks them).
  r3: those rows and the value-kept row of the range in `fill`. r5: those rows. The exit row prints `== (write / 2)`, the existing text.

## To know
- The kept-value row of an element's `const` leaf is left out where any call of the loop takes the half, also one whose `ensures` restates the value
  (`unsaid_const_fields` has no restating test for element leaves): a false alarm, never a pass.
- Two array atoms over a structure all of whose leaves are `const`: "the amounts fit" asks it of every leaf.
- `m1.c`, `ma.c`, `mb.c` (a structure in a structure holding such an array, several forms in one program) do not finish in 90 s; the non-const twin
  `mb_nc.c` does not finish on the frozen base either, so the shape is slow before this change. The one-form programs take 4 to 40 s.
- selftest_cases114.inc carries il-analyst-V's approved patch; 117 is registered in selftest.cpp.

## Not run
check.sh, run_selftests.py, the whole test corpus and doc examples, the lint over the corpus. No counsel call.
