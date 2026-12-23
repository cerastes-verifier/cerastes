# edg-backend-e report 2 (M4.7 s3): Commit 3b on the box, object 63c1c6ef355fdf79a2ecfb7e18a2d22d3d4015a4

**Outcome: the refusal-only claim holds (nothing existing changed); ONE new test fails on its own expect line.** [R]
`tests/memory/negative/static_local_ext_tagless_one_tag_checked.c` [c23] says `// expect: error check @ L31`; the run gives
exactly one error, `:32: error: check: this `check` may not hold`. Line 32 is the `CERASTES_CHECK(q->v == 0);  // <- here`;
line 31 is `a->v = 1;`. So the header is one line off [I: probably the `// c-only:` header line added after the number].
I changed nothing; with `L32` it should pass [I: not rerun].

Lane `~/cerastes-m4.7/base`, container `m4.7-s3-edg`, 24 jobs, 16:26Z to 16:36Z. Driver `$S/c3b/step-3b.sh`,
`compare-3b.py`, `timed.py` (times each `cerastes verify` inside `run_tests.py`); logs in `$S/c3b/box/`.
Lane at 63c1c6ef (detached), pin 0fb5ec0f, `git status` clean; `bootstrap.sh --build-only` 76 s; `build/cerastes`,
`cerastes-fe`, `cerastes-vir-selftest` all rewritten by it. `edg_tree.py check` exit 0 in the container, same text as
report 1 (`NOT YET PUSHED to origin/cerastes`); `describe --verify-build` exit 0.

1. **Against `build/m47s3/base-*`** [R]
   - `vprdiff.py`: 13398 entries (13376 in both): 13376 identical, 0 differences. Byte compare: 0 gone, 0 differ but
     `MANIFEST` (run-id and the new entries); new exactly 22 `.vpr` + 22 `.map`, all of the 12 verify tests among the 21
     (the 9 reject files give none).
   - `rejections.py --base` (exit 1, as it must): 4923 runs, 7065 lines; 15 "added" runs, one line each
     (`cerastes-unsupported_declaration`), all of the 9 `static_local_ext_reject_tagless_*` files; nothing removed or
     changed.
   - `rejtexts.py`: 4923 files; 4908 byte-identical, 15 new (the same runs), 0 gone, 0 differ.
2. **The 21 new files, `run_tests.py -v -j 12`** [R]: 62 passed, 1 failed (above), 0 skipped, native-ok clang 11, GCC 11.
   Every other result matches its expect line. 37 `cerastes verify` runs (22 Silicon, 15 rejections); slowest 11.4 s
   (`static_local_ext_tagless_other_count_checked.c` c++20; c23 10.4 s), under other users' load on the box.
3. **VIR self-test** [R]: `4867 lowering cases written ..., 1492 rejection cases checked, 0 problems`.
   `lint_viper.py` on its output: `4867 files clean`; on the 22 new regenerated `.vpr`: `22 files clean`.
   **Not run:** the self-test's 4867 cases through Silicon (check.sh's `run_tests.py build/vir-selftest`); you did not ask.

The lane is left at 63c1c6ef, built; the baseline `build/m47s3/base-*` is kept (the run's outputs are `c3b-*`,
`part-e2/`). Container stopped, not removed; no zombie; nothing pushed; nothing changed in `$W`'s tree.
