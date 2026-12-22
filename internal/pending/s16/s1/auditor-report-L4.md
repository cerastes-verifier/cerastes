# Audit L, follow-up on the Commit 1m patch (S16 session 1): PARTIAL, stopped at the coordinator's order

Auditor L3 (same instance), 2026-12-22, 22:17 to 22:27 UTC. Stopped before the end: the re-read goes to session 2. `S` = `build/s16/s1`,
`A` = `S/audit-l4`. [R] = output I produced or code I read; [I] = inferred. What is below is what was done, no more.

## Verdict: not passed as written. `commit1m-final.patch` has one blocking defect (a `NameError`); the rest is unfinished

**What was read.** `S/lint-owner-4/commit1m-final.patch` as it stood at 22:22 UTC (71,775 bytes, sha256 29ee4ebee3ed91f3; my copy:
`A/commit1m-final.patch.audited`). It was NOT applied in `S/lint4-wt` when I read (that still held snapshot l4, `lint_viper.py`
e3262fd05188), so I applied it to a scratch copy of the l3 scripts (`A/final/scripts`, `patch -p1`, exit 0, no reject; `lint_viper.py`
4be19cc18cd6). If the patch has changed since, this report is about the text named here.

## Findings

**1. BLOCKING for the patch as written. `routed_read_problems` uses `head` after the patch removed its definition** [R]. Patch line 138
removes `head = _split_conditional(then)`; patch line 144 (patched file line 16993) reads
`if not _route_leaf_cover(cover) and (head is None or _route_equality(_strip_wrap(head[0])) is None):`. Where the method's cover has no
leaf term (no cover, or cells only) every conditional with else-arm `res.v_F` raises `NameError: name 'head' is not defined`. Unit level on
the patched file [R]: the user's `c ? s->a : *r` and `c ? 1 : *r` (the text the patch means to admit), the emitted read and the collapsed
chain without a cover, the cell's read under a cells-only cover: all raise. With a leaf cover the `and` stops first and the rule works (the
cell's read refused, the emitted read clean). So the "elsewhere" branch of the new docstring never runs. It fails closed (an exception
admits nothing), and [I] no file of abc1 reaches it (under l3 every conditional with else-arm `res.v_F` there is a routed read that
agrees with a leaf cover: 0 problems, 50 of 50 marked); the sweep was not run on the patched text. One line restores it. Not determined:
whether the lint-owner's working copy has the line and only the patch lost it; the S16 test classes were not run on the patched text.

**2. Question 1, finding 1 closed: yes on snapshot l4 [R]; on the final text only weak evidence.** l4, full lint (`A/t1/`,
`A/t1.*.tsv`), `route_cell.vpr` line 56, then-arm replaced: refused are the parameter's cell, `(p_p__0).v_int`,
`loc(block_of(p_p__0), offset_of(p_p__0)).v_int`, another method's `v_c__0.v_int`, a static's cell, `old(p_p__0.v_int)`, a constant,
`(SB).v_int`, the leaf with a space dropped, a `let`, `(true) ? p.v : p.v`, `res.v_int` itself, the read inside `(true) ? .. : 0` and inside
`0 + ..`, the first build's condition (15 of 15; all clean under l3). Clean under l4: the then-arm a cell AND the else-arm respelled
(`(res).v_int`, `res.v_int + 0`, `res .v_int`): two edits, round 3's note 3. (`t11`, a `d_` flag read, is no valid Viper: discard.)
On the final text: unit level the cell's read under a leaf cover is refused [R]; my full-lint run of the 20 probes on the scratch copy
shows one problem more than the control for the same 15 and none for the same 5, but that copy stands outside a checkout and every file
carries 6 problems of my setup (`internal/decisions` missing), so read it as a difference only.

**3. Question 3, no new admission: established for l4, NOT for the final text.** l4 [R]: of 144 earlier probe files (round 2's 93, mine
with maps) none is refused under l3 and clean under l4 (`A/na.*.tsv`). Final text: my comparison is void (the scratch copy's 6 setup
problems make every file "refused"; a second copy with `head` restored did not import, `run_tests` missing: no data). By reading [I]: with
`head` restored the marking is (the cover has a leaf term) or (the then-arm is a conditional on `res`); l3's was (the then-arm reads a
leaf) or (a conditional on `res`). So a conditional with else-arm `res.v_F` whose then-arm reads a leaf, in a method whose cover has no
leaf term, is judged by l3 and would not be by the final text: e.g. the collapsed chain `((LEAF) ? SB.v_int : res.v_int)` under a cover
that lost its leaf term (two edits from emitted text). That is the price of admitting the user's `c ? s->a : *r`; session 2 should probe
it and say so in the notes.

**4. Note 6's ablations: not read.** Read only: `_carrier_clause_problems(blocks, terms)` is Commit 1's covering-places check moved into a
function, body unchanged, and `_carried_under_more` is the old condition as a function [R]; note 5's rule is gone from the text, the
narrowed one of report 8 too [R]. The tests' diff and `lint_mutate.py`'s (`s16-route-then`) were not opened.

**5. For the record, the dropped rule (snapshot l4)** [R] (`A/guards.out`): block clauses not read from `res` in methods without a body:
abc1 `vpr` 108, `st` 9, base `vpr` 98; under anything but null tests 0, twice 0; l4's cover and routing rules 0 problems on those three
trees. So l4 refused nothing emitted; the wrong refusal of a user's guard is the lint-owner's result (report 8), which I did not reproduce.

## Not done (session 2)
- The S16 test classes, the rule sweeps, the 144-probe comparison and `lint_mutate` on the final text; note 6's ablations; finding 3's [I].
- Run them in a real worktree with the patch applied: the lint needs `internal/decisions` and `run_tests.py` beside it, my scratch copies
  (`A/final`, `A/final-head`) do not have them and give no valid full-lint counts.

Runs: no Silicon, no regeneration. Nothing written outside `S/audit-l4/`, this report and `S/auditor-l4-state.md`. No process of mine is
left (three background runs, all ended by themselves; checked with `pgrep`).
