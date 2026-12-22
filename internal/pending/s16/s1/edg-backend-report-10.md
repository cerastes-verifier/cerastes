# edg-backend report 10 (S16 session 1; agent edg-backend-4): the assembled proof for Commit 1 (lanes A + B)

Outcome: the merged tree's outputs are, file for file, the base's, b1's or a2's by list; nothing else. All steps pass
except the lint over the joined tree, which waits for lint-owner-3 (not run). No Silicon run.
S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1, D = S/edg-backend-4/ab1. Binary
S/frozen/ab1 (SHA256SUMS OK), tree S/lane-a (c65745e3 plus scripts/check.sh). [R] = output of this session.

## 1. Regeneration [R]
- lane-a's scripts and tests, ab1, -j 2: 12944 expected and written, 0 missing; D/vpr.
- S/edg-backend-4/assemble.py over .vpr and .map (25888 files): 25232 equal S/base/vpr, 468 equal b1's audited
  regeneration (edg-backend-3/vpr-b), 188 equal a2's (mine of report 8, plus the two new tests regenerated with a2);
  0 differ from their reference, 0 expected but missing.
- The lists: lane A 47 programs (va-list 5 + 42 new tests), lane B 122 (vb-final 106 + 16 new), none in both. One
  retired by B (heap_loop_null_root_receiver_false_alarm.c). Every listed V-B program that remains differs from base.
- va-kinds.txt: 2 entries for owning_cover_body_static_carried{,_freed}.c, `carried`, C = `res == loc(GB_make__s__0(), 0)`,
  from the contracts. Base binary against ab1, classify_va.py --new-tests: 4 files, 104 lines, all `carried`.

## 2. Self-test [R]
4867 lowering cases, 1418 rejection cases, 0 problems. By the same rule (9734 .vpr and .map files): 9568 base's, 122
b1's (61 cases), 44 a2's (22 cases); no case in both lists, 0 differ, 0 missing.

## 3. Rejections [R]
rejections.py --base: 6873 lines, identical. rejtexts.py: 4731 runs, all exit 2, 0 differ after the two worktree paths.

## 4. Floor, headers, format, docs [R]
- lane-a/scripts/check.sh: VIR_CASES_MIN 4848 -> 4867, that line only; shellcheck ok. Uncommitted.
- --check-headers 11061 of 11061, 0 orphan goldens. format.sh --check: 143 files conform (report 2 of il-analyst-a3 said
  145: its run was during the unmerged index, where `git ls-files` lists selftest.cpp once per stage [I]).
- build_docs.sh exit 0 (W's doc/node_modules linked for the run, removed); check_doc_examples.py --html build/doc: 31
  html files, 578 blocks, 0 problems.

## Box (21:15Z) [R]
Load 130 122 123; m4.6-s11-check (5 h), m4.7-s3-check (3 h), cir-lib, cir-config and many drone containers up. Nothing of
ours started.

## Not run
Lint over the joined tree (waiting for lint-owner-3), Silicon, check.sh. No process of mine is running.
