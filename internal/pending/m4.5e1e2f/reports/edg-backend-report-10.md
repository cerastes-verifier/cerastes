# edg-backend report 10: Task 10, proofs 3 to 5 of question 429 on refs/tmp/e1e2f-j3q = b8c7c82cfc21bde9d2db4191bf7a21553008432f

2026-12-01 23:52 to 23:56 UTC (box clock 00:52 to 00:56), window table, lane work, 32 jobs, nothing else of this session running in work (no cerastes verify / run_tests / regen / lint / ninja process in work before the run).
Trees: j3q's parent is refs/tmp/e1e2f-j3 (c7b40662); `git diff --stat j3 j3q`: src/backend/encode.cpp (98 +-) and src/vir/check.cpp (28 +-), 2 files, 63 insertions, 63 deletions. `git diff j2 j3 -- src tests` is empty (so j2's regen and VIR output in lane work are the baseline). `git diff edg01 j3q -- src/backend/encode.cpp` is empty: j3q's encode.cpp is edg01's blob. `git diff 8ae0d0f2 j3 -- src/backend/encode.cpp src/vir/check.cpp` is empty: both files' parent text is the base's.

## 1. Ship and build
Shipped refs/tmp/e1e2f-j3q to lane work: HEAD b8c7c82cf, `git status --short` empty before and after; `scripts/box_lane.sh build work` rc 0, 17 s (load 2.5).

## 2. Run: regen (`python3 scripts/regen_vpr.py --out build/e1e2f-j3q/regen -j 32`, 26 s; uptime 00:53:44 load 2.3 / 10.9 / 12.9)
7643 files expected, 7643 written, 0 missing. **`vprdiff.py build/e1e2f-j2/regen build/e1e2f-j3q/regen`: "compared 7643 entries (7643 in both): 7643 identical, 0 differences"; 0 allowed, 0 unexpected: no .vpr and no .map differs.**

## 3. Run: the VIR self-test (`build/cerastes-vir-selftest build/e1e2f-j3q/vir`; same run as 4 below, 64 s in all)
**3644 lowering cases written, 586 rejection cases checked, 0 problems.** `vprdiff.py build/e1e2f-j2/vir build/e1e2f-j3q/vir`: "compared 3644 entries (3644 in both): 3644 identical, 0 differences".

## 4. Run: `python3 scripts/rejections.py build/e1e2f-j3q/rejected.txt --base build/m4.5e1e2f/s0/rejected-base.txt -j 32` (13.9 s; uptime 00:54:49 load 7.4 / 10.8 / 12.8)
2720 runs, 4114 lines, **"identical to build/m4.5e1e2f/s0/rejected-base.txt"**. (Lane work's `git status --short` empty at the end.)

## 5. Proofs 1 and 2, by reading the two blobs of j3q (git show; scripts build/m4.5e1e2f/prove_repoint.py, re-pointed at j3q, and the same token check for check.cpp)
- **encode.cpp** (against 8ae0d0f2): 49 changed lines, each equal to its base line after swapping the new token back, token inside a string literal, none a comment ("changed lines 49 all token-only in a literal: True"); `M4.5e2` remains on exactly 49 lines, equal to the expected set: "remaining 49 expected 49 equal: True" (23 stays, 7 two-homes, 6 no-row, 13 comments, the sets of build/m4.5e1e2f/repoint-table.md "encode.cpp" as the orchestrator checked it). Carried over unchanged from edg01 (the blob is the same).
- **check.cpp** (against j3): 14 changed lines, token-only inside a string literal, none a comment ("check.cpp changed lines 14 token-only in a literal: True"), all to M8: 1847, 2026, 2511, 2851, 2881, 2889, 3046, 3107, 3118, 4392, 4425, 5900, 5905, 5959 = exactly the table's check.cpp swap set. `M4.5e2` remains on 10 lines: 2039, 2845, 2868, 2874, 2875, 4281, 4285, 4704, 4710, 5998 = the table's stays (4285, 4710), two homes (2039, 2874, 2875, 5998), no-row (2845, 2868) and the two comments (4281, 4704); nothing else. The self-test files are untouched (j3q differs from j3 in two files only).
Lane work is left built at j3q (HEAD b8c7c82cf, clean).
