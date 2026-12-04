# edg-backend report 7 (Task 8) — M4.5e2 session 3, instance 6, box DOWN, everything "local"

Edited nothing under src/ or tests/. New: build/m4.5e2/edg/proof-local.sh (shellcheck: only info/style notes). Not committed. No background job left.
Lane: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local (detached; per run `git checkout -q -f --detach <ref>`, `cmake --build build/cmake -j 8`, `git status --short` empty). All heavy runs under `flock <session>/build/m4.5e2/local-run.lock`, -j 8, TMPDIR=<session>/build/m4.5e2/tmp.

## (a) THE LOCAL BASELINE (lane at aeffe16c, built: build log build/m4.5e2/logs/e7-base-build.log, 67 s)
LOCAL BASELINE READY (also in the state file):
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/regen: `python3 scripts/regen_vpr.py --out build/e2s3-base/regen -j 8` -> "files expected 7832, written 7832, missing 0 (53 s at -j 8)", run id 20261204T004033Z-15de031b (the box's baseline had the same suffix).
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir: `build/cerastes-vir-selftest build/e2s3-base/vir` -> "3738 lowering cases written, 641 rejection cases checked, 0 problems" (7476 files).
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-rejected-base.txt: `python3 scripts/rejections.py build/e2s3-rejected-base.txt -j 8` -> 2758 runs, 4221 lines (scalar 1030/1070, memory 1391/2795, vlibc 76/79, frontend-error 261/277). md5 ad12d1cc77a662edb876f228bf22f819: IDENTICAL to the box's record (no line-by-line difference to report).
Logs: build/m4.5e2/logs/e7-base-{regen,vir,rej}.{log,uptime}.

## (b) e2-edg49 (28065939, closed; e2-il58 tree + encode.cpp blob a25401c1) against the baseline
Command: `bash build/m4.5e2/edg/proof-local.sh e2-edg49 e49`; summary build/m4.5e2/logs/e49-proof.done; outputs /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-e49/{vir,rej.txt,regen}. tests/ of e2-edg49 equals aeffe16c's (git diff --stat empty), so both regens hold the same 7832 files.
1. VIR self-test: "3811 lowering cases written, 683 rejection cases checked, 0 problems" (73 new lowering cases, 42 new rejection cases). Older cases: 7476 base files, 0 missing, 0 differ (byte-identical, .vpr and .map); 146 new files (73 new .vpr).
2. rejections.py --base: 2758 runs, 4221 lines, "identical to build/e2s3-rejected-base.txt".
3. regen_vpr.py into build/e2s3-e49/regen: 7832 written, 0 missing (51 s at -j 8); `vprdiff.py build/e2s3-base/regen build/e2s3-e49/regen`: "compared 7832 entries (7832 in both): 7832 identical, 0 differences".
Result: no finding. The il-analyst's C0 to B1 and the element read, and the encoder's changes, are neutral for every existing program with both constants false. Lane status clean; `grep` in the lane's encode.cpp: kPointerArithmeticAnnotations {false} and kOffsetAtomsLowered {false} each present once.

## (c) The lane
LOCAL LANE FREE at e2-edg49: HEAD 28065939 detached, built (cerastes, cerastes-fe, cerastes-vir-selftest at 19:43; `cmake --build` says no work to do), git status empty.
build/m4.5e2/edg/proof-local.sh <ref> <tag> does the whole proof: checkout, build under the session's build.lock, VIR self-test with the old-case byte comparison and new-case count, rejections --base, regen + vprdiff, status and constants check; writes build/m4.5e2/logs/<tag>-proof.done ("finished" last). It refuses without a baseline. It does not know about intended differences: after the gate opens, vprdiff will list differing tests and the caller reads them.

## (d) Measurements (local times, load from other agents' builds; uptime at the start of each)
| run | wall | uptime at start |
|---|---|---|
| regen 7832 files, baseline (-j 8) | 53 s in the tool, 69 s with start-up | 19:40:17 load 22.35, 10.99, 9.07 |
| regen, e2-edg49 | 51 s in the tool, 66 s wall | 19:44:29 load 13.25, 13.36, 10.58 |
| VIR self-test (writes the .vpr/.map; it does not run Silicon) | 13 s (both runs) | 19:41:30 load 15.31; 19:43:51 load 14.89 |
| rejections.py (2758 runs) | 51 s (baseline), 25 s (e49) | 19:41:47 load 14.48; 19:44:04 load 13.44 |
| build of the lane after a checkout (-j 8) | 67 s (aeffe16c), 50 s (e2-edg49) | |
The whole proof for one composition is therefore about 3 to 4 minutes. (Test runs through Silicon were not made: none was listed.)

## Every run ("local")
`git -C <lane> checkout -q -f --detach aeffe16c`; `cmake --build build/cmake -j 8`; regen_vpr.py (baseline); cerastes-vir-selftest (baseline); rejections.py (baseline); `proof-local.sh e2-edg49 e49` (checkout, build, selftest, rejections --base, regen, vprdiff).
State file: build/m4.5e2/edg-backend-state.md.
