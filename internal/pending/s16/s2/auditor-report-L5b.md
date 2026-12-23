# Audit L5b (S16 session 2): the re-read of the lint patch, P1 and P2

**Verdict on P1: passed.** No text that HEAD's lint refuses is clean under P1 in anything I ran or read (question 795's rule);
no crash; no emitted text newly refused. Notes only, none a regression against HEAD. P2 (not landing): two sentences at the end.

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16`, S2 = `W/build/s16/s2`, A = `S2/audit-l5`, S1 = `W/build/s16/s1`.
P1 = `S2/lint-owner-5/commit1m-p1.patch` (sha256 c2cd5210199c [R]); the tracked diff of `S2/lint-wt` is byte for byte P1's four
scripts [R]. HEAD's lint = `W/scripts/lint_viper.py` (`git diff 4a2a19c0 -- scripts` empty [R]; the branch tip moved to aab829c3 meanwhile, tests only, the scripts the same [R]). [R] = code read or output I
produced; [I] = inferred. 03:21 to 03:30 UTC, 2026-12-23. No Silicon run; nothing in the repository changed; no process left.

## 1. HEAD as the oracle: a text HEAD refuses and P1 accepts? None found
- **The diff, read [R]** (`lint-wt/scripts/lint_viper.py:16996-17005`). HEAD skips a conditional with last arm `res.f` when
  `not _route_reads_leaf(then) and (head is None or its condition is no res == X)`; P1 skips it only when that holds AND
  `_route_cover_leaves(cover) < 2`. So P1 judges every conditional HEAD judges, by the same unchanged body. `links` and the
  `links - inside` refusal are unchanged. A newly judged conditional can take nothing out of `links - inside`: it adds its own
  triple, which is no link (a link's then-arm reads a leaf, so HEAD judged it), and its chain loop adds a triple only for an
  arm `L.f` of a leaf, which its then-arm does not hold. No condition got weaker. The other hunks: `_carrier_clause_problems`
  and `_carried_under_more` are HEAD's lines moved, the same expressions in the same order.
- **Run [R]** ("lost" = a HEAD problem message that P1 does not report, which is stricter than refused-then-clean):

| what | size | lost | newly refused | crash |
|---|---|---|---|---|
| my `t1.py` with 15 rows added (`A/t1b.out`) | 72 texts by 7 covers, 504 cells: 364 both refuse, 95 both clean | 0 | 45 cells, all under two or three leaves | 0 |
| enumeration (`A/b2.py`): 13 covers, 15 conditions, 22 then-arms, 7 else-arms, 5 contexts | 150150 texts | 0 | 5316 | 0 |
| session 1's 1006 samples, clause by clause | 565 conditional `ensures` | 0 | 24 clauses in 24 files, all Audit L3/L4 then-arm mutants | 0 |
| `abc1/vpr` and `abc1/st`: every file with a conditional ending `: res.v_F` in an `ensures` | 50 files (the author's 50), 68 clauses | 0 | **0** | 0 |
| s16 testdata, the author's `p/` and `u/`, my probes, clause by clause | 39 files, 61 clauses | 0 | 1 (`then_cell_wrong`) | 0 |
| the same 40 files, WHOLE lint (`A/b3.py`) | 40 files | 0 | 1 file (`then_cell_wrong` 0/1) | 0 |
| `cover_guard_problems`, HEAD against P1, every method of the files above | 2511 methods | no difference | | 0 |

- **My family and the full framing**, under none, a cell, one leaf, one leaf and a cell, two, two and a cell, three leaves:
  refused by HEAD and by P1 in every cell. That is the 10 texts of L5's finding 1, `G ? Y.f : (res == Y ? Y.f : 0)`, and the
  three-disjunct text of `s->a`. Whole file: `A/m_cell_wrong_framing.vpr` (the text Silicon verified in L5) HEAD 1, P1 1.
  The member-read files stay refused alike (`q3` 2/2, `q4` 4/4, `q5` 3/3, `q6` 2/2, `q7` 2/2, `u_leaf` 1/1, `u_none` 1/1).

## 2. Audit L3's finding 1 and part 0
- **Closed where it can arise from one edit, a cover of two leaves or more [R].** `then_cell_wrong.vpr:56`: HEAD 0, P1 1
  ("picks among `p_p__0.v_int`, which is no chain"). L3's own Silicon-verified file `S1/audit-l3/sil/n1_then_cell.vpr` and
  `n1/n1_then_cell`, `n11`, `n13`, `n14` are among the 24 newly refused. Then-arms of my own under the routed condition, all
  clean at HEAD and refused by P1 under two, two and a cell, three leaves: a `static` cell, `old(p.v_int)`, a ghost variable,
  `res.v_int` itself, `loc(block_of(res), 0).v_int`, `(p.v_int)`, `p.v_int + 0`, `c ? p.v : p.v`, a leaf with a space dropped;
  also the cell's read under the first build's condition, under `c`, under `true`.
- Of session 1's 40 then-arm files P1 refuses 30; the 10 clean ones are the 4 controls, `k9m_res_token_turned_param`
  (another rule's subject) and 5 that are clean at HEAD too: the else-arm respelled (`n3`, `t13` `(res).v_int`, `t14`
  `res.v_int + 0`, `t19` `res .v_int`) and `t11` (both arms `.d_int`).
- **Part 0 [R].** One leaf: `q2_param_one`, `one_leaf.vpr`, `q1_static_one`, `A/p2_array` (a scalar leaf beside an array member)
  hold `(c ? 1 : res.v_int)`; clean in HEAD and P1, whole file. Two leaves, as the lowering writes it (`A/p5_two_cond.c`, lowered
  here through the hook): `(c ? 1 : (COND ? chain : res.v_int)) == 5` (`A/p5_two_cond.vpr:48`); clean in both, whole file. A read
  before the covered atom (`A/p1_before`, `A/p3_same_clause`): clean in both. The plain `c ? 1 : res.v_int` under two leaves is
  newly refused, and the lowering does not write it there (`leaf_cover_read`, `W/src/vir/lower.cpp:12661`).

## 3. Crash, emitted texts, ablations
- Crash: none in any row of the table, covers `true`, a reversed equality and a `static` structure's leaf among them.
- Emitted text newly refused: none. For `routed_read_problems` my abc1 row is not a sample: P1 differs from HEAD only on a
  conditional whose last arm is `res.v_F`, and those 50 files are all of `abc1` that hold one [R, grep over both trees].
  The WHOLE lint over `abc1` I took from the author (12996 files clean); not re-run.
- Ablations of P1's text, scratch copies with the repository's layout, `S16RoutedReadTests`, `S16RoutedReadLeafCountTests`,
  `S16CoverGuardTests`; the control passes, 20 tests [R] (`A/abl3/*.log`): the two-leaf mark removed, 2 failures; `picks`
  removed (L5's finding 2), 2 failures; `_route_reads_leaf` removed, 1 failure; leaf names counted as disjuncts, 1 failure;
  the threshold 3, 2 failures. Each part of the marking is pinned. L5's second unpinned part is P2 text.

## Notes (none a regression; home `W/internal/notes/m4.8.md`, "From S16's lint rounds")
1. Under a cover that names fewer than two leaves, a then-arm cell under a routed read's own condition is clean in HEAD and in
   P1 (`then cell`, columns none, cell, one). It takes a cover and a read wrong together; the first patch's rule for it is in P2.
2. The else-arm respellings and `t11` above: clean in both, two edits each.
3. (d) and (f) stay as they are: every member read beside a result, and `c ? *p : *r` (`A/p4_cell.vpr:79`), are refused by
   HEAD and P1. The earlier "delete (f)" does not apply to P1.
4. P1 removes the in-test ablation of `_route_reads_leaf` from an existing test (`test_lint_viper.py`, the hunk at 37604);
   the rule stays pinned by `test_a_chain_collapsed_to_one_leaf_is_refused` (the third ablation above).

## P2 (over P1; `lint-owner-5/abl-tree`; not landed), function level only [R] (`A/b4.py`, `A/b5.py`)
Under a cover of two leaves P2 refuses my whole family, the Silicon-verified file included (`m_cell_wrong_framing` 1/1/1), and
makes the member-read files clean (`q3` to `q7`, `u_leaf`, `u_none`: 0 problems). Still clean of mine under P2, refused at HEAD:
the full framing of another member in the place of `*r` (`G ? Y.f : (res == Y ? Y.f : 0)`, under one and two leaves), a bare
link of a leaf the cover does not name, and every framing-shaped text where the method has no cover; `c ? *p : *r` stays refused.

## Not checked
The whole `test_lint_viper.py` and `test_lint_mutate.py` (3 classes only, on a copy); `lint_mutate --new/--base`; the new
class `s16-route-then` of `lint_mutate.py` (read, not run); the whole lint over `abc1/vpr` and `abc1/st`;
`cover_guard_problems` over all of `abc1` (2511 methods only); P2 beyond the lines above; any Silicon run.
