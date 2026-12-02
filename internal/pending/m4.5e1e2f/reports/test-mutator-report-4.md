# test-mutator report 4 (Task 4) -- written in stages; this part BEFORE the run

## Withdrawn
negative/lint_two_types_atoms_call.c: withdrawn, undecided (> 139 s, report 3). Moved (not edited) to
build/m4.5e1e2f/withdrawn/lint_two_types_atoms_call.c. Its registered row was `error precondition @ L49`.

## New file, registered before any run
tests/memory/negative/lint_two_types_atoms_one_call.c, `// expect: error precondition @ L46`, both modes (c23, c++20),
`twin: tests/memory/lint_two_types_atoms.c`. One edit from that positive (verified with diff: one added statement and
the `// <- here` marker): main writes `gq[0].a[1] = 9;` before `int p = peek_q();` (L46, the call). The reason:
peek_q's requires is `cerastes_reads(gq) && gq[0].a[1] == 3`, the cell is 9. DEVIATION from the ruling's wording
"the callee owns ONE of the arrays": peek_q holds ONE atom, but it is `reads`, not `owns`. I used it because it
exists in the positive (so the twin stays one edit from a program that verified, 42 s); an `owns`-one-array callee
would have needed a change to the positive, and so a second run of it and a ship over the j1 build. The unit still
holds gq (2 elements of struct Q) and gr (3 of struct R).

## The run (after the registration above; nothing edited since)
- Snapshot for the run: refs/tmp/e1e2f-tm02 = dd64ebc8a, a commit on j1 (5946262b) whose tree differs from j1 by the
  swap of the withdrawn atoms_call for atoms_one_call (`git diff --stat j1 tm02`: one file renamed, 5+/5-). Shipped to
  lane work (no rebuild: src unchanged; the lane's j1 binaries run), `git status --short` empty before and after.
- Window table (21:18 UTC, `quota`: 32 for work). One run, 21:19:02 UTC:
  `. build/m4.5e1e2f/box.env && scripts/box_lane.sh run work python3 scripts/run_tests.py -v tests/memory/negative/lint_two_types_atoms_one_call.c`
- Outcome: PASS c23, PASS c++20 (`error precondition @ L46` as registered; no other error). Time 43 s (whole process,
  both modes). Box load average at the end 5.16 / 16.76 / 42.10 (1/5/15 min; others were running). No expect line or program was changed.
  Output: build/m4.5e1e2f/w3/lint_two_types_atoms_one_call.out.
- The one-call twin is 43 s against atoms_call's > 139 s: the cost was the callee with two quantified atoms at the failing call.

## The snapshot of the tests for Commit 1
refs/tmp/e1e2f-tm01 = 63ea090078cfdbc88b9a3f93f44d000eb59ffbea, a commit on 8ae0d0f2 built with a temporary index
(not the worktree index). `git diff --stat 8ae0d0f2 refs/tmp/e1e2f-tm01`:
```
 tests/memory/lint_two_types_atoms.c                | 51 +++++++++++++++++++++
 tests/memory/lint_two_types_main.c                 | 34 ++++++++++++++
 .../negative/lint_two_types_atoms_one_call.c       | 52 ++++++++++++++++++++++
 tests/memory/negative/lint_two_types_atoms_post.c  | 51 +++++++++++++++++++++
 tests/memory/negative/lint_two_types_main_check.c  | 34 ++++++++++++++
 tests/memory/negative/lint_two_types_main_index.c  | 34 ++++++++++++++
 6 files changed, 256 insertions(+)
```
The six blobs equal the worktree files (cmp). The five that ran in j1 (md5 equal to the lane's, report 3) plus the new
one (ran in tm02): all six PASS. The withdrawn file is not in the ref. `--check-headers` was not run.
