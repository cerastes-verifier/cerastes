# il-analyst report 1 (M4.7 s4): merge step

**Outcome: my files are resolved, all targets build, the self-test passes with 0 problems, and nothing is lost in either direction. Ready for you to commit the merge.**

For the merge commit, `git add src/viper/selftest.cpp src/viper/selftest_cases75.inc src/viper/selftest_cases80.inc`
(the first two still show `UU`/`AA` in the index; 80 has only my `git add -N`). `src/vir/lower.cpp` is already staged.

## Conflicts
- [R] `selftest_cases75.inc` = `main`'s (S11), `selftest_cases80.inc` = `HEAD`'s (ours); both `cmp`-identical to `git show <rev>:...`.
- [R] `selftest.cpp`: the include list is 75, 76, 80. The calls (`define_s11a_cases`, `define_s11b_cases`, `define_fnptr_cases`) had merged already.
- [R] Nothing to rename in 80: no name clash (it compiles), and no comment in it names a number. `grep -rn cases75 src CMakeLists.txt scripts tests` finds only
  the include and a comment in `main`'s 76 that means `main`'s 75.

## `lower.cpp`
[R] The merged file is byte-identical to `git merge-file HEAD base main`. A per-function comparison (scratch `il-analyst/merged.py`) finds ONE function changed by both sides:
- `loop`: `main` (S11 19a/19b) changes the heap-array-part guards and the case splits; ours changes one test in the automatic range invariant (skips a function-pointer local).
  The result is right: separate hunks, each side's body intact, and no pre-existing output moved (below).

Changed by `main` only, taken as is: `Place` (`bool whole`), `apart_unless_null` (new), `loop_places`, `flag_follows`. The other 27 functions we changed, `main` did not.

## Build and self-test
- [R] `flock build.lock nice -n 5 cmake --build build/cmake -j 12`: exit 0, no warning or error line (`il-analyst/build-merged.log`).
- [R] `build/cerastes-vir-selftest il-analyst/st-merged`: **4905 lowering cases, 1493 rejection cases, 0 problems**, exit 0.
- [R] Against `main` (its `src/vir` + `src/viper` from `git archive main`, built in `il-analyst/main-st/`, clang++-21 -O0): **4838 cases, 1418 rejections, 0 problems**.
  `diff -rq` main vs merged: **0 files differ**, 0 only in `main`, 134 only in merged, all `fnptr_*`, all `cmp`-identical to `base0/st` (ours before the merge).
  So 4905 = 4838 + 67 and 1493 = 1418 + 75. Against `base0/st` the 73 differing files and 72 new ones (36 `s11a_`/`s11b_` cases) are therefore exactly `main`'s.
- [R] `scripts/format.sh --check`: 147 files conform. No conflict marker left under `src/`, `include/`.
- Not run: Silicon, `run_tests.py`, the lints (none asked for).

## One refused command
The built-in safety check refused my first scratch-build command (it began `rm -rf $M` on a not-yet-existing scratch directory of mine). Nothing in it ran. I did not reissue the
removal; the build was done into a fresh directory with no removal and no `sh -c`. Nothing is owed.
