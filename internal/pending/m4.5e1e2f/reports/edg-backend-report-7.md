# edg-backend report 7: Task 4b, the final joined proof of Part W on refs/tmp/e1e2f-j2 (1495303418a354b17ae6d5775725bdab744b4544)

2026-12-01 21:58 to 22:01 UTC (the box's own clock: 22:58 to 23:01). Window table, lane work, 32 jobs, one runner at a time; nothing else of this session ran in work (checked: no cerastes verify / run_tests / regen / lint / ninja process in work before the run).
`git diff --stat j1 j2 -- src tests`: selftest_cases39.inc (+25) and the twin swap (lint_two_types_atoms_call.c renamed to lint_two_types_atoms_one_call.c, 10 lines); `git diff base j2 -- src/backend` is empty (edg01 is not in j2).

## 1. Ship and build
`scripts/box_lane.sh ship work refs/tmp/e1e2f-j2`: HEAD 149530341, `git status --short` empty; `scripts/box_lane.sh build work` rc 0, 49 s; status empty again. uptime before: load 6.9 / 10.5 / 15.6.

## 2. Run: regen (`python3 scripts/regen_vpr.py --out build/e1e2f-j2/regen -j 32`, 27 s; uptime 22:59 load 6.7 / 10.4 / 15.5; after: 7.1 / 9.9 / 15.1)
**7643 files expected, 7643 written, 0 missing** (run id 20261201T215944Z-43fe65ca; the same count as j1: one test withdrawn, one new).
Stripped comparison against the baseline (lane base build/e1e2f-base/regen; build/m4.5e1e2f/stripcmp.py on the box host):
- missing from j2: 0; **`.map` differences: 0** (7631 compared byte for byte);
- `.vpr`: 6194 identical, **1437 differ only by the witness comment, 0 differ otherwise**, 0 comments off a head line;
- only in j2 (12 programs = 24 files): tests/memory/lint_two_types_atoms.c, lint_two_types_main.c and tests/memory/negative/lint_two_types_atoms_one_call.c, _atoms_post.c, _main_check.c, _main_index.c, each in c23 and c++20 (.vpr and .vpr.map).
- `vprdiff.py base/regen j2/regen`: 1437 entries "differs: vpr" (none "map"), "0 allowed, 1437 unexpected" (no allow file).
- Exact vprdiff j1 regen against j2 regen: 7641 entries identical; the only difference: the two entries of the withdrawn tests/memory/negative/lint_two_types_atoms_call.c (c23, c++20) are "only in base"; the two of lint_two_types_atoms_one_call.c are new. So the other five tests' Viper and maps are byte-identical to j1's: **the six tests were not run again**.
- Missing against the baseline: none (the withdrawn atoms_call was never in the base). Withdrawn relative to j1: atoms_call (2 entries).

## 3. Run: the VIR self-test (`build/cerastes-vir-selftest build/e1e2f-j2/vir`; included in the 51 s run above; uptime 22:59-23:00, load 6.7 to 7.1)
**3644 lowering cases written, 586 rejection cases checked, 0 problems.** Stripped comparison against the baseline's vir: missing 0, `.map` differences 0, `.vpr` 2905 identical, 726 witness-only, 0 otherwise, 0 comments off a head line; only in j2: 13 cases = j1's 12 `e1e2w_*` plus the new `e1e2w_by_value_structure_pointer_leaf` (.vpr and .map). Exact vprdiff j1 vir against j2 vir: 3643 entries identical, 0 differences, 1 only in new.

## 4. Run: `python3 scripts/rejections.py build/e1e2f-j2/rejected-j2.txt --base build/m4.5e1e2f/s0/rejected-base.txt -j 32` (14.6 s wall; uptime 23:00:46 load 6.1 / 9.5 / 14.8)
2720 runs, 4114 lines (scalar/negative 1030 runs; memory/negative 1353; vlibc/negative 76; annotations frontend-error 261); **"identical to build/m4.5e1e2f/s0/rejected-base.txt"**.

## 5. Lane lint
~/cerastes-e1e2/lint/build/e1e2f-j2-regen/ (7643 `.vpr` + 7643 `.map` + MANIFEST) and ~/cerastes-e1e2/lint/build/e1e2f-j2-vir/ (3644 `.vpr` + 3644 `.map`), copied host-side after the runs (uptime 23:01 load 7.3 / 9.6 / 14.7).
Lane work is built at j2 (HEAD 149530341), clean (`git status --short` empty at the end).

Not run: the lint (lint-owner-3's phase B), the six tests, run_tests.py. Standing by for the baseline retake at Commit 1.
