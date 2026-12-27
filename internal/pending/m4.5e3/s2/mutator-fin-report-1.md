# mutator-fin report 1: the last tests of Commit 2 (points 1 to 3)

W = the worktree m4.5e3; S = W/build/m4.5e3/s2; M = S/mutator-fin. Tests under W/tests/memory/.

## 1. keep_head (negative/forall_struct_facts_wrong.c)
The `ensures` of `keep_head` now has `cerastes_forall(x_pos, p + 1, n - 1)` before the clause over `q`
(the auditor's w1_keep_head_post.c). No line moved; `expect: ... @ L72` unchanged.
Plant on the emitted c23 Viper (M/plant/orig.vpr, plant.vpr), one line (653): fact (d) of `f_keep_head__4__wf`,
lower bound `offset_of(p) + 1` changed to `offset_of(p)`. Silicon: 5 errors before, 4 after; the lost one is
`keep_head`'s wf row (vpr line 668), the other four stay. So the test now pins the interval's lower bound.

## 2. New pair (both `git add -N`)
- forall_struct_sites.c (verified, native-ok): `global_whole` (reads(g), p == &g), `global_member`
  (reads(g.x), p == &g), `loaded` (reads(*s->h), p == s->h), `cell_of_other` (reads(*q), p == q);
  each `ensures r > 0` from the clause over p[0].x.
- negative/forall_struct_sites_wrong.c, one row a function:
  permission L33 `other_global` (p == &g2), L41 `other_member` (reads(g.y)), L49 `other_loaded` (p == s->o,
  only the pointer s->o held), L57 `other_formal` (p == o, nothing of o held);
  postcondition L69, L78, L87, L96: the four positives with `r > 1` (my addition beyond the briefing: without
  them the pair does not show the positives are not vacuous).
  The twins' bodies are `return 0;` with no `(void)p`, so no `lifetime` row joins the permission row.
- `ostar_*` not taken: the same site as `star_*` (the cell atom of another formal), with `owns` for `reads`.

## Runs
- Expect lines written before any run. Frozen base (S/frozen/base), both modes, no-prover hook: both new
  files rejected (`forall_function`, "x_pos" cannot be the function of a quantifier).
- W's build (ninja: no work to do), run_tests.py -j 3, the three files, both modes, native-ok: 14 passed,
  0 failed, first run, no expect line corrected. No must-fail verified.
- Each file alone, c23 / c++20, load about 38: sites 6.5 / 6.9 s; sites_wrong 7.1 / 7.4 s;
  facts_wrong 12.7 / 15.4 s. Every row and note printed and read (M/rows/): each is the row meant, only that.
- run_tests.py --check-headers (all): 14918 of 14918, 0 orphan goldens.
- No count pin of scripts/test_run_tests.py needed a change (file untouched).
- Not run: the lint on the new files, the self-test of the harness, the mutation lane (point 4).
- Counsel calls: none. No process of mine is left.
