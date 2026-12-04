[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md (REWRITTEN at
00:40 UTC after the owner's word: the plan's test runs now run on this workstation; it replaces every "on the
box" of common.md and of this briefing).]

Your role is edg-backend (instance 6). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the lanes (the local lane), the baseline, every composed
snapshot, end-to-end probe, joined proof and flip proof (scripts/regen_vpr.py, scripts/vprdiff.py),
internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*,
scripts/testdata/, src/vir, src/viper (the il-analyst is editing them in the session worktree).

You continue from build/m4.5e2/edg-backend-state.md; read it first, then build/m4.5e2/edg-backend-report-6.md
(the last instance: refs/tmp/e2-edg49 is the closed composition on the il-analyst's proved e2-il58;
build/m4.5e2/edg/proof45.sh is the proof script written for the box's lane).

Task 8, THE LOCAL BASELINE AND THE PROOFS THAT DID NOT RUN (the box is down; the owner said to test locally):
(a) In the local lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local: check out
    the session's base aeffe16c detached, build (`cmake --build build/cmake -j 8`; `git status --short` empty),
    and take the baseline there, under the local-run lock, at 8 jobs:
    - `scripts/regen_vpr.py --out build/e2s3-base/regen -j 8` (expect 7,832 written, 0 missing);
    - the VIR self-test's output into build/e2s3-base/vir (expect 3,738 lowering cases, 641 rejection cases, 0
      problems);
    - `scripts/rejections.py build/e2s3-rejected-base.txt -j 8` (expect 2,758 runs, 4,221 lines; say its md5:
      the box's record was ad12d1cc77a662edb876f228bf22f819; a difference between the two hosts' records is
      reported line by line, it is not a failure by itself: glibc names and paths differ).
    Write "LOCAL BASELINE READY: <paths>" into your state file the moment it exists (the il-analyst's condition
    (d) and the lint-owner's lintcmp use it).
(b) The closed-gate neutrality of refs/tmp/e2-edg49 (e2-il58 + the closed encoder) against that baseline, in
    the same lane: build; the VIR self-test (0 problems; the older 3,738 cases' output identical to the
    baseline's vir; the new cases counted); `rejections.py --base build/e2s3-rejected-base.txt` identical;
    `regen_vpr.py` into build/e2s3-edg49/regen and `scripts/vprdiff.py build/e2s3-base/regen
    build/e2s3-edg49/regen`: no existing program's .vpr or .map differs. Any difference is a finding, reported
    with the file and the diff. This is the proof that the il-analyst's C0 to B1 and the element read, and the
    encoder's changes, are neutral for every existing program while both constants are false.
(c) Leave the lane at e2-edg49 (closed), built, clean, and write "LOCAL LANE FREE at e2-edg49" into your state
    file. Adapt build/m4.5e2/edg/proof45.sh into build/m4.5e2/edg/proof-local.sh <ref> <tag> (the same three
    comparisons in the local lane) so that the next composition is one command.
(d) One measurement the orchestrator needs for planning the session's full check: the wall time of (a)'s
    regeneration and of the self-test at 8 jobs, with `uptime` beside each (local times).
Report 7 (build/m4.5e2/edg-backend-report-7.md): (a)'s counts and paths and the md5; (b)'s three outputs; (c);
(d); every run with its command, as "local". Your state file ready for a fresh instance (next: after the
il-analyst's C3 B2, B3 and C4: the final composition, both constants gone or true, the gate open, the joined
proof against this baseline).
