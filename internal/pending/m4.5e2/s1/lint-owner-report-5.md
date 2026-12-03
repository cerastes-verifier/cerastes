# lint-owner report 5 (M4.5e2 session 1, Flips P / A5 on refs/tmp/e2-fp1), 2026-12-02

Lane lint at refs/tmp/e2-lint06 = e2-fp1 + my 3 testdata map edits (only those 3 paths differ from e2-fp1; `git status --short` empty). Copy chosen over regeneration:
`cp -a` of lane edg's `e2-fp1-regen` and `e2-fp1-vir` into lane lint `build/e2-fp1/` ("FP1 COPIED" in the state file; I removed my `build/e2-j2`). `lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 = the frozen base lint (unchanged).

## Results (ran, 6 jobs)
| check | result |
|---|---|
| lintcmp frozen base vs lane lint over `e2-fp1-regen` (7,708 files) | 0 problem lines in base and new; 0 newly refused; 0 newly clean |
| same over `e2-fp1-vir` (3,698 cases) | 0 / 0; 0 newly refused; 0 newly clean |
| total | 11,406 files, nothing newly refused |
| plain `lint_viper.py` over the regeneration (MANIFEST tie) | "7708 files clean (run 20261202T200858Z-bf8d51c4)" |
| plain `lint_viper.py` over `e2-fp1-vir/*.vpr` | "3698 files clean" |
| `test_lint_viper.py` at e2-lint06 | 1,490 tests OK (149.5 s) |
**Flips P changes no line the lint reads, and keys no rule on the message:** edg-backend-2's report 12 counts 7,031 changed `.map` lines in 2,849 regen maps and 1,016 in 562 VIR maps, 0 `.vpr` differences;
the lint, run over the same 11,406 files, finds exactly what it found on e2-j2 (0 lines) and its verdicts do not move. (Read earlier: the only map-keyed rules are the `not_invalidating` mark, the loop-leak row,
the `forperm` leak category, the `pure` functions' entries and the marked rows' reason, none the `permission` text.)

## The testdata map update (message text only; read-and-ran)
Method (tools in `build/m4.5e2/lint-owner/`: `fp1_maps.py`, `fp1_rule_check.py`): index every `permission` line of the fp1 regen maps by (file, line, column, message with the clause removed) -> the emitted message;
a testdata map line whose message is the old form and whose (file, line, column, message) is in the index is rewritten to the emitted text, only when the emitted text is unique. Nothing else in a map changes.
- **`scripts/testdata/lint_step/*.vpr.map`: ONE line changes**, `real_garr_calls.vpr.map:165`, `writes `*p` ...` (tests/memory/global_array_calls.c:29:6) takes ", or `p` may be one past the end of its object". It matched the fp1 map exactly.
  The other 39 old-form lines of lint_step (39 in 12 maps) are of sources that are not in the repository (`build/audit-*`, `p4.c`, `p7.c`, `p8.c`...), so I cannot match them; their places are `a[1]`, `gq[1].y`, `s.n`, `t.k`, `t.v[0].n`,
  `r.n`, `gh.v[1].n`, `q->a[3]`, `a[1][0][2]`: a named object or an element at the root of the chain, which take NO clause. I checked that rule against the whole fp1 regeneration (153,180 `permission` entries):
  named-root places (`s.n`, `gq[1].y`, `t.v[0].n`): **11,166 without the clause, 0 with**; `p->m...[i]` ending in an element (`q->a[3]`): **494 without, 0 with**; versus `*p` 3,397 with, `p->m` 2,549 with.
  So those 39 lines are already the emitted text. (The test-mutator's "six lines" in lint_step are not what this count finds: by the index only one lint_step line changes. Please compare with its list.)
- **`scripts/testdata/part_a/`** (mine, this session): `real_c_ptr_arith_sub.vpr.map` 1 line (`*s`, from the fp1 regen map, matched) and `e2a_a3_add_sub_walk.vpr.map` 1 line (`*q`, the fp1 VIR case map: I verified the `.vpr` is byte-identical, the map differs
  in that one line, and every changed line of the six `e2a_*` maps equals its old line plus the clause). Those 3 files are the whole change (`git diff e2-fp1 e2-lint06` = 3 files, 3 lines).
- **Not touched, for you to decide:** the other testdata directories still carry the old text: `part_d`, `part_e`, `part_w` (and lint_step's 39 lines, which need no change). By the same index: 18 more lines in `part_d` and `part_e` match fp1 exactly and WOULD change
  (`emitted_owner_beside` 10, `emitted_owner_member` 6, `real_matrix_member_nested` 2), and about 45 unmatched lines in those directories (sources `t.c`/audit files) have `p->n`, `*p` or "the object the pointer points to"
  places that by the rule take the clause. No lint rule reads any of them, so they cannot make a test fail; they are stale provenance only. I did not edit them: you asked for lint_step. Say the word and I apply the 18 verified matches
  (and report the unmatched ones as unverified).

## State
- Changed in the worktree (Mac): `scripts/testdata/lint_step/real_garr_calls.vpr.map`, `scripts/testdata/part_a/real_c_ptr_arith_sub.vpr.map`, `scripts/testdata/part_a/e2a_a3_add_sub_walk.vpr.map` (plus the earlier `scripts/test_lint_viper.py` and untracked `scripts/testdata/part_a/`).
- Pending: Part B's text (e2-jb1, when named); optional: the 18 verified matches in part_d/part_e, the optional `p - q` body-row rule.
