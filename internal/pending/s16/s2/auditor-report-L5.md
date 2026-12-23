# Audit L5 (S16 session 2): the lint's part of Commit 1m

**Verdict: BLOCKING, one item (finding 1), by the briefing's own definition (question 1; the oracle is HEAD's lint).**
The patched lint admits a wrong text that HEAD's lint refuses, and the must-fail test
`tests/memory/negative/cover_read_nobody_cell_wrong.c` VERIFIES with that text. The author's sentence that "no text rule can
tell them apart" is not true for this text: a rule of a few lines separates it from every member read the lowering wrote in
the outputs I had. Everything else is should-fix or a note. The choice among the three lints (HEAD, the patch, the patch plus
the narrow rule) is the orchestrator's; my reading of each side is under finding 1.

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16`, S2 = `W/build/s16/s2`, A = `S2/audit-l5` (my scratch).
Patch read: `S2/lint-owner-5/commit1m.patch` (identical to `recheck.patch`; its `lint_viper.py` part identical to
`git -C S2/lint-wt diff`). [R] = code read or output produced in this audit; [I] = inferred. 02:35 to 02:50 UTC, 2026-12-23.
Nothing in the repository was changed; one Silicon run; no process of mine is left.

## Findings

### 1. BLOCKING: a routed read replaced whole by a leaf's framing link lints clean, and a must-fail test verifies with it
`S2/lint-wt/scripts/lint_viper.py:17005-17006` (the `links` set leaves out every `_route_framing_link`), with
`:16973-16977` (`_route_framing_link`) and `:16962-16970` (`_route_framing_tail`).

- The text [R]: in `f_make__0` of `cover_read_nobody_cell_wrong.c.c23.vpr` (session 1's `abc1/vpr`, line 56) the routed read
  `(((!(p_s__1 == null)) && ((res == L0) || (res == L1))) ? ((res == L0) ? L0.v_int : L1.v_int) : res.v_int)` replaced by
  `((res == L0) ? L0.v_int : 0)` (`L0` = `loc(member(p_s__1, 0), 0)`). File: `A/m_cell_wrong_framing.vpr`.
- Lint, whole file [R]: HEAD 1 problem (`:56 ... picks a leaf cell of *r outside a routed read`), patched 0. The unchanged
  file: 0 and 0.
- Silicon on it, the one run [R] (`A/m_cell_wrong_framing.silicon.log`, the harness's command line, one prover):
  `Silicon finished verification successfully in 2.15s.` The test expects `error check @ L24`. Why [I]: `(.. ? .. : 0) == 5`
  makes the caller assume `res == &v.a`, so the branch `q == &c` is dead and the wrong check is never reached. The unmutated
  file was NOT re-run (its error is the test's `expect:` line and session 1's run).
- The family, cover of two leaves, `routed_read_problems` on both lints [R] (`A/t1.py`, 57 texts by 7 covers): refused at
  HEAD and clean now are `(res == X ? X.f : 0)` for either leaf; `COND ? (res == X ? X.f : 0) : 0`;
  `res == X ? X.f : (res == Y ? X.f : 0)`; `res == X ? X.f : (true ? X.f : 0)`; `c ? X.f : (res == X ? X.f : 0)`;
  `COND ? X.f : (res == X ? X.f : 0)`; `G ? X.f : (res == X ? X.f : 0)`. All are of one kind: no conditional with the
  else-arm `res.f` is left, and a framing-shaped read of ONE leaf stands in its place. Every other mutation the briefing
  lists (a link dropped, a leaf swapped, a cell's term in the condition, the last arm the constant, the field changed, the
  else-arm changed) is refused by both lints under every cover tried.
- **Is the author's claim true? Half.** In a method whose cover names the leaf `X`, the lowering's read of `X` is never the
  bare link: it stands under `X`'s own permission first, `G ? X.f : ... : (res == X ? X.f : d)`
  (`member_read.vpr:85,86,103`, `u_leaf.vpr:48`, `q3`). Counted over every file of `abc1/vpr`, `abc1/st`, the s16 testdata
  and the author's `p/` and `u/` that holds a framing link (9 files; none is in `abc1`) [R, `A/t3.py`]: a link of a leaf the
  cover names is the else-arm of a conditional that reads the same `X.f` in 9 of 9; the 4 links that stand alone are in
  methods with no cover. Reason [I, `cov_of` read, the building of `contract_read`'s disjunct list not read]: a cover term
  for `X` exists only because an implicit atom of the `ensures` holds `X`, and that atom is a disjunct of `X`'s framing.
  A scratch prototype (`A/t4.py`, `narrow`: refuse a framing link of a leaf the cover names unless it is the else-arm of a
  conditional whose then-arm is the same read) [R]: refuses the Silicon-run text and 3 more of the family; refuses nothing
  the patched lint accepts in the 63 conditional `ensures` clauses of those files, the s16 testdata and my probes.
- **What no text rule can tell apart** [R for the lint, I for the verdicts]: the FULL framing of a member
  (`G ? Y.f : (res == Y ? Y.f : 0)`, the text of `s->b`), and a plain read (`Y.v_int == 5`), in the place of `*r`. HEAD
  refuses the first only because it refuses every framing link, and lints the second clean. The map file does not help: for
  the clause it gives the file, line and column of the `ensures` (`16 5`), not its text [R].
- **Both sides.** HEAD: refuses this family; leaves Audit L3's finding 1 open (the patch's `then_cell_wrong.vpr`, which the
  test's text says Silicon verifies: not re-run by me; HEAD 0 problems, patched 1 [R]); refuses every legal member read
  beside a result, of which the 17886 files of `abc1` hold none, so its price today is nothing in `check.sh` and a refusal
  of the first test that has the form (`m4.8.md` (f)). The patch: closes L3's finding 1 and the member form of (f), opens
  this family. Each lint alone lets through one wrong text with which a must-fail program verifies. The patch plus the
  narrow rule refuses both on everything tried here; it needs a mutation class (the author: "no class for it"), a test and
  its ablation.

### 2. Should fix: two parts of the new marking that no test pins
Ablations in scratch copies with the repository's layout, `S16RoutedReadTests`, `S16MemberReadTests`, `S16CoverGuardTests`;
the control copy passes [R] (`A/abl2/*.log`). My first set-up was wrong (the lint takes `ROOT` from its own path, the
control failed 14 tests); those results are discarded.

| ablation (`lint_viper.py`) | result |
|---|---|
| rule (a), two leaves or more (`:17016`) | 5 failures |
| rule (b), a condition of leaf terms only (`:17014`) | 10 failures |
| **rule (c), `picks` (`:17015`) set to False** | **OK, no test fails** |
| `links` keeps the framing links (`:17006`) | 8 failures |
| `picks` without `not _route_framing_link` | 2 failures |
| `_route_framing_tail`: any last arm | 4 failures |
| `_route_framing_tail`: any then-arm | 2 failures |
| **`_route_framing_link` without `_route_leaf_root(x) is not None` (`:16977`)** | **OK, no test fails** |

Witnesses, no cover [R]: `c ? (res == p ? p.v : X.v) : res.v` and `c ? (res == X ? Y.v : X.v) : res.v` are refused by HEAD
and the patch and clean without (c); `c ? (res == p ? p.v : 0) : res.v` is refused by both and clean without the leaf test.
Not run with these two ablations: the rest of `test_lint_viper.py`, `test_lint_mutate.py`.

### 3. Note, home `internal/notes/m4.8.md` (d)/(f): the cell form of the false refusal stands
`ensures(r, (c ? *p : *r) == 5)` with `p` a parameter whose cell the `ensures` does not give back (`A/p4_cell.c`): the
lowering writes `((p_c__1 != 0) ? ((res == p_p__0) ? p_p__0.v_int : 0) : res.v_int) == 5` (`A/p4_cell.vpr:79`), and BOTH
lints refuse it, "picks among ..., which is no chain" [R]. No regression (HEAD refuses it). The report's line 6 ("delete (f)",
and (d)'s `c ? s->a : *r`) is right for the member form only: keep a line for `c ? *p : *r`. The program's verdict: not run.

### 4. Notes
- Part 0 confirmed [R]: `leaf_cover_read` (`W/src/vir/lower.cpp:12627-12664`) returns null below two leaves, and counts
  the leaves by the filter `cov_of` uses for `by_leaf` (`:12573-12591`: implicit `owns`, or `reads` under `reads`; no array
  leaf; the read's type), so `_route_cover_leaves` counts what the lowering counts [I]. Probes [R]: one scalar leaf beside an
  array member gives a one-leaf cover and the plain `res.v_int` (`A/p2_array`), clean in both.
- Question 3, none found [R]: a read of `*r` BEFORE the covered atom (another clause, the same clause: `A/p1_before`,
  `A/p3_same_clause`) is written `(G && L == res) ? res.v_int : ... : 0`, `res.v_int` never the else-arm; clean in both.
- Question 2, none found: under two leaves or a leaf-terms condition every then-arm tried is refused (`t1.py`). As at HEAD,
  clean in both: `COND ? X.f : 0` and `res == X ? Y.f : 0` (the author's line 5). Else-arm respellings: not probed.
- Question 4, no crash [R]: 57 texts by 7 covers (none, a cell only, one leaf, two, three); 32 whole files (s16 testdata,
  the author's `p/` and `u/`, `u_cell` among them); a file with every `ensures` removed. Counts HEAD/patched as the author
  reports: `member_read` 8/0, `q3` to `q7`, `u_leaf`, `u_none` newly clean, `then_cell_wrong` 0/1, the rest alike.
- `test_lint_viper.py` (S16CoverGuardTests): one existing assertion made stricter and two ablations narrowed from the whole
  `lint_cover_guards` to the moved functions; the control passes. No `expect:` line touched.

## Reproduced, and not
Reproduced [R]: HEAD refuses and the patch accepts the named text (unit and whole file); the three S16 test classes pass on
the patched text; the member-read files newly clean; `then_cell_wrong` newly refused; no crash; part 0 in the code.
**Not run:** the whole `test_lint_viper.py` and `test_lint_mutate.py`; `lint_mutate --new/--base`; the sweeps of `abc1/vpr`
and `abc1/st` (of them I read the one test's Viper; my grep found no file there that holds a framing link); the 1006 samples; Silicon on the
unmutated test, on `then_cell*.vpr`, on `p4_cell`, on the text of `s->b`.
