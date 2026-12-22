# edg-backend report 1 (S11 session 1, phase 1): steps 1 to 6 done

Outcome: all done, no STOP, nothing failed, no decision needed. S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1. [R] unless marked.

## 1. Submodules, bootstrap
- [R] pins checked out: EDG f6ef17b29e, Silicon 6b540aa45e (silver f02e70106), vlibc 3e4d20f8; --reference the main checkout's module stores; no fork-local fetch needed (S/edg-backend/submodules.log).
- [R] scripts/bootstrap.sh under build/s11/build.lock with CERASTES_BUILD_JOBS=6: rc 0, 22:20:20Z to 22:23:00Z (S/edg-backend/bootstrap.log). One warning: node v22.22.1 where doc/.node-version asks 26.

## 2. Frozen base
- [R] /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1/base-wt: detached at ae534ff6, third_party/* and build/{edg,tools} symlinks, own build/cmake; ninja -j 6 (65 s).
- [R] /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1/frozen/base/ {cerastes, cerastes-fe, cerastes-vir-selftest, SHA256SUMS, README}, README written 22:24:58Z; smoke verify of tests/memory/heap_loop_member_param.c: verified.
- Keep base-wt until the close (its include/ is compiled in): git -C $W worktree remove --force /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1/base-wt.

## 3. Tools (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1/tools/)
- [R] cut.sh cut2.sh land.sh wrap_run_tests.py wrap_selftest.py copied with W=s11, build/s11/s1, refs/tmp/s11-s1-, refs/heads/s11; grep 'm4\.6' empty; shellcheck clean on the .sh; cut*.sh and land.sh not run. internal/pending/m4.5f5/s4/tools/rejtexts.py needs no path change (it uses the cwd): use it from the checkout.
- New: cut_lists.py (step 5), va_times.py (step 6; for the back-to-back comparison: run from a checkout as va_times.py <frozen dir> <list> <out> <vpr dir>).

## 4. Base outputs (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1/base/, DONE written)
- [R] st/: 4802 lowering cases, 1418 rejection cases, 0 problems; lint 4802 clean.
- [R] vpr/: 12696 expected and written, 0 missing; corpus lint 12696 clean.
- [R] rejections.txt: 4731 runs, 6873 lines, 0 MISMATCH; rej-out/: 4731 files, all exit 2. Texts quote base-wt paths.

## 5. Lists (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1/lists/)
- [R] va-list.txt: 38 programs, identical to internal/pending/s11/planning/va-list.txt. va-selftest.txt: 30 cases.
- [R] vb-prediction.txt: 47 programs, all inside vb-prediction-rough.txt (134).
  Rule (tools/cut_lists.py): a program one of whose base files has a token place (a kt_ ghost) and a
  '(block_of(X) != block_of(Y))' that (a) stands on a line of a loop's place (starts invariant / if / assert forperm)
  which names a .tok slot or quantifies over loc(block_of(..), k); (b) is not already the right side of
  '(<O> != null) ==> '; (c) has Y compared with null somewhere in the file (else Y is an array or a global's own
  address: T-B 'unchanged').
  [R] (c) drops exactly 2: tests/memory/heap_char_loop_local_array.c and its _wrong twin (other root a local array).
  [R] the written sites' rows are excluded by (a). [I] The rule is read off the text, not off T-B's table (not yet
  seen): T-B may move it; V-B allows changed files outside the list that meet V-B's line rule.

## 6. V-A base times (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1/base/va-times.txt: test, mode, seconds, exit, load1)
- [R] 76 runs (38 programs x 2 modes), one at a time, frozen base, 23:05:41Z to 23:20:41Z; every exit status matches the header (0 verified, 1 error).
- [R] 34 short programs: 421 s in all, slowest 9.8 s. 4 long tests: c23 75 to 95 s, c++20 27 to 40 s. Load 4 to 8 (other sessions live).

## Notes
- [R] No watchdog of ours started: another session's runs (pid 547514, build/m4.6/s10/watchdog).
- [R] Nothing of mine is running. At 23:21Z z3/java processes of this worktree exist that are not mine (a test_lint_viper.py run and a direct Silicon run of another agent).
- [R] I edited nothing outside build/s11/ (the worktree's other modifications are other agents' and the orchestrator's); base-wt is a registered worktree.
- Phase 2 waits for your resume (classify_va.py from T-A, internal/encoding.md, proofs, box lane, full check).
