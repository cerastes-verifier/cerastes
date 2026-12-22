# edg-backend report 8 (S16 session 1; agent edg-backend-4): lane A's no-Silicon proofs on frozen/a2

Outcome: all of steps 1 to 4 and 6 pass; no stop of plan section 7. Step 5: the encoding.md sentence is in; VIR_CASES_MIN
is left for the landing (4848 + 19 = 4867). No Silicon run.
S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1, D = S/edg-backend-4. Binary S/frozen/a2
(SHA256SUMS OK), tree S/lane-a. [R] = output/code of this session, [I] = inferred.

## 1. Regeneration [R]
- lane-a's scripts and tests, a2, -j 2: 12910 expected and written, 0 missing (789 s); D/vpr-a2.
- Against S/base/vpr: 12820 identical, 10 differ (vpr only, no map), 80 new (40 tests), 0 only in the base.
- classify_va.py --list va-list: the 5 listed programs (10 files), 0 outside, 0 unchanged, 182 lines, all `carried`.
- New tests, base binary (D/vpr-a2-newbase, 80 of 80) against a2, --new-tests: 80 files meet the rule, 664 lines
  (carried 276, uncarried 340, leak 26, routing 22), maps equal; 2 identical (the `char **` control).
- Against il-analyst-a2's first build (a1) and report 5's vpr-a: 12882 shared, 12882 identical. Against
  il-analyst-a3's own regeneration: 12910 of 12910 identical.

## The tool and the table (both mine, not audited) [R]
- S/lists/va-kinds.txt: 14 entries added, kinds read from the contracts before the classifier ran on them, none adjusted
  after a run: 6 `none` (cover_read_*), 7 `uncarried` (route* 5, body_param_caller* 2), 1 `mixed`
  (mixed_body_caller_leak, C = `res == loc(member(p_s__0, 0), 0)`). The 11 routing entries have a 4th column, the cell
  term(s): `p_p__0 == res`, or `loc(GB_make__g__1(), 0) == res` (the Viper name of the static `g`).
- S/tools/classify_va.py, kind `routing`, --new-tests only: in the base text, a routed read
  `(COND ? <leaf chain> : res.<field>)` gets COND minus the named cell disjuncts; what is left must be leaf equalities
  `res == loc(member(X, i), j)` only; then V-A's rules apply to that text. A program with a 4th column must have such a
  read. Old copies: D/classify_va.before.py, D/va-kinds.before.txt.
- test_classify_va.py 41 OK. Must-refuse: without --new-tests, without the column, another cell named, an unchanged
  file, a leaf dropped instead, one of two reads left, the cell dropped from the `!(cov)` antecedent, no routed read in
  the base. Also run: the 22 real a1/a2 files.

## 2. Rejections [R]
rejections.py --base: 6873 lines, identical. rejtexts.py: 4731 runs, all exit 2, 0 differ from base after replacing the
two worktree paths (308 before).

## 3. Self-test [R]
4857 lowering cases, 1418 rejection cases, 0 problems. Against S/base/st: exactly the 3 cases of va-selftest changed
(13, 13, 26 lines, all `carried`), 19 new s16a_*, no map changed.

## 4. Headers, format, docs [R]
--check-headers: 11044 of 11044, 0 orphan goldens. format.sh --check: 142 files conform. check_doc_examples.py: 30 pages,
578 blocks, 0 problems. build_docs.sh: exit 0 (lane-a has no doc/node_modules: W's was linked for the run and the link
removed). The first try failed on that alone. check_doc_examples.py was not run with --html.

## 5. In the lane [R]
internal/encoding.md (the leaf-cover paragraph): "... under the leaf terms' condition only (record 0055 item 3): where a
cell covers beside the leaves, the read is `*res` itself." VIR_CASES_MIN not touched.

## 6. Lint [R]
W/scripts/lint_viper.py (lint-owner's working tree, sha256 0be336422500..., unchanged across my runs), CERASTES_JOBS=1,
0 refused: lane A's 90 changed and new suite files and 22 self-test files; lane B's 295 (234 suite, 61 self-test, b1's
outputs of report 4). lint-owner-2's test_lint_mutate.py was still running at 20:13Z, so a later lint change would need
these again [I].

## Box (20:29Z) [R]
Load 92 93 83; up: m4.6-s11-check (4 h), m4.7-s3-check (2 h), cir-lib-a2-run547443 (21 min). Nothing of ours started.

## Not run
Silicon (lane A's tests are test-mutator-a2's), check.sh, lint_mutate, viper_mutate. No process of mine is running.
