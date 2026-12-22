# edg-backend report 9 (S16 session 1; agent edg-backend-4): lane C's no-Silicon proofs, independent of il-analyst-c3

Outcome: all six steps pass; V-C is empty. No stop of plan section 7. No Silicon run.
S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1, D = S/edg-backend-4/c. Binary S/frozen/c2
(SHA256SUMS OK), tree S/lane-c (src equal to snapshot refs/tmp/s16-s1-c1; only memory.adoc and the tests differ), base
S/base. [R] = output/code of this session, [I] = inferred.

## 1. Regeneration [R]
- lane-c's scripts and tests, c2, -j 2: 12882 expected and written, 0 missing (743 s); D/vpr.
- Against S/base/vpr, .vpr and .map: 25660 shared files, 0 differ, 0 only in the base, 104 new = the 26 new tests (52 vpr,
  52 maps), exactly lane-c's untracked set.
- Kept for the assembled proof: D/new-vpr (104 files); the tests' sha256 at D/c-new-tests.sha256 (unchanged at 21:01Z).
  A test edited after that must be run again.

## 2. Rejections [R]
rejections.py --base: 6873 lines, identical. rejtexts.py: 4731 runs, all exit 2, 0 differ after the two worktree paths.

## 3. Self-test [R]
4861 lowering cases, 1418 rejection cases, 0 problems. Against S/base/st: only the 23 new s16c_* cases (46 files); no
existing file differs.

## 4. Headers, format, docs [R]
--check-headers 11030 of 11030, 0 orphan goldens. format.sh --check: 142 files conform. build_docs.sh exit 0 (W's
doc/node_modules linked for the run, link removed). check_doc_examples.py --html build/doc: 31 html files, 578 blocks,
0 problems. Also in lane-a (owed from report 8): build_docs 0, --html 31 files, 578 blocks, 0 problems.

## 5. encoding.md [R]
lane-c/internal/encoding.md: a new paragraph "A lend beside a held group" after the loop-snapshot paragraph (there was
none for the lend: question 668's own amount was not described either). Uncommitted.

## 6. The diff against record 0075 item 9, "Amended in S16" and "As built" [R]
lower.cpp matches it: the promise (gives_back_reads), (T) (calls_run_last: every Stmt kind named; the only Expr children
are a, b, c, args, and calls_in walks all four), (H) (holds_blocks), bare argument with no structure pointee, C2 (then-branch
only, `==` or an `&&` conjunct, no label, group_rooted), C1 (declared predicate, group field, no owns/owns_range).
Both texts are sound, so a misidentification there changes a category only [I].
One note for the doc, not a defect: the sentence added to memory.adoc names "the last thing the function does" and "a
predicate or `if (p == q)`", but not the two other conditions of the record: the function's own ensures gives the read
cell back, and the callee reads no literal or array of its own. The orchestrator's text to decide.

## Deviation
My regeneration and rejections held S/edg.slot (flock) from 20:41Z to 21:01Z; test-mutator-c's sweep was using that slot
for its second worker, so that worker waited.
