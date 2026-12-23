# lint-owner-5 report 11 (S16 s2): the lint split in two (advisor Q3)

`S2` = `build/s16/s2`, `D` = `S2/lint-owner-5`. [R] = output produced or code read this session.

## Outcome
- **P1 (land it):** `D/commit1m-p1.patch`, over HEAD 4a2a19c0, sha256 c2cd5210199c. It only adds refusals: nothing HEAD refuses is
  clean under it [R].
- **P2 (saved, not landed):** `D/commit1m-p2.patch`, over P1, sha256 982bd05526bb. The admission with the audit's narrow rule. Its S16
  test classes pass; **the two whole test scripts, `lint_mutate --base` and the sweeps were NOT run on P1+P2.**
- P1 is not "my patch with the admission removed": my marking had replaced HEAD's condition. P1 is the handed-in patch with HEAD's
  condition kept, plus the two-leaf mark.
- `commit1m.patch`, `commit1m-2.patch` and `commit1m-final.patch` are superseded: do not land any of them.

## P1: what it changes (`scripts/lint_viper.py`, `routed_read_problems`)
A conditional with the last arm `res.f` is judged as a routed read where HEAD judged it (its other arm reads a leaf cell, or picks on
`res`) **or** the cover's leaf terms name two or more leaves (`_route_cover_leaves`, as `leaf_cover_read` routes). `links`, the refusal
of a link outside a routed read, and HEAD's chain analysis are unchanged. Plus the moved functions `_carrier_clause_problems`,
`_carried_under_more`.

Why it cannot turn a refusal clean [R: read]: a newly judged conditional reads no leaf and does not pick on `res`, so its chain
analysis always fails and adds a problem; it can exempt no link without one.

- Closes Audit L3's finding 1 (a then-arm that reads a cell or a constant) under two leaves or more.
- Part 0: `(c ? 1 : *r) == 5` under a one-leaf cover stays clean (testdata `one_leaf.{c,vpr,vpr.map}`, the lowering's own Viper).
- Under one leaf or none, L3's finding 1 form is the user's `c ? x : *r` and stays clean, as at HEAD (no routed read is written there).
- Still refused, as at HEAD: every member read beside a covered result (m4.8.md (f)), the full framing of another member in the place
  of `*r`, the audit's blocking text.
- Audit L5 should-fix 2, P1's part: a test with cells on both sides of a condition on `res` fails with `picks` set to False. The leaf test
  of `_route_framing_link` is P2 text; P1 has no such function.
- Mutator: the handed-in class `s16-route-then`. Tests: the handed-in ones with two expectations corrected for part 0 (the handed-in
  test judged under a ONE-leaf cover, and expected `c ? s.v : *r` clean where no leaf covers, which HEAD and P1 refuse);
  `S16RoutedReadLeafCountTests` (3).

## P1: proofs [R], `CERASTES_JOBS=1`, final text (`D/final-p1.sha256`)
| proof | result |
|---|---|
| `test_lint_mutate.py`, whole | 104 OK (161 s) |
| `test_lint_viper.py`, whole | 2639 OK (1176 s), `CERASTES_REQUIRE_E2E=1` |
| `lint_mutate --new P1 --base HEAD`, 58 files | 44 clean and mutated: regressions 0; every `s16-*` class 0 clean; `s16-route-then` 21 of 21 refused, all clean at HEAD |
| lint over `abc1/vpr`, whole | 12996 files clean |
| full lint over the 86 new files, the six new tests' Viper (12, hook, `frozen/m`), the 50 abc1 files with a routed read | 148 files clean |
| clause by clause, HEAD against P1: `abc1/vpr` (13059 conditional `ensures`), `abc1/st` (612), the 86 (80), the six (16) | refused at HEAD and clean now 0; newly refused 0 |
| same, 1006 samples of session 1 | lost 0; newly refused 24 clauses, all Audit L3/L4 then-arm mutants |
| same, probes, testdata, audit files (99) | lost 0; newly refused 2 (`then_cell_wrong`) |
| auditor's `t1.py` (all rows by 7 covers) | no cell lost; newly refused: `then cell`, `then const`, `user c?1:*r` under 2 and 3 leaves (the lowering writes none) |
| full framing and the audit's regression family, 10 texts by 7 covers | lost 0, gained 0; the full framing in the place of `*r` refused under all |
| the mutator's own mutants (P2's classes included) on `ensures` lines of 94 files | 770: lost 0, gained 29, all `s16-route-then` |
| `cover_guard_problems` on those files and mutants, HEAD against P1 | no difference |
| ablations (scratch tree `D/abl-tree`): two-leaf mark removed; one leaf marks too; `picks` False | each fails tests; control passes |

## P2 (over P1)
Admits `res == X ? X.f : ... : d` (`d` = `null`, `false`, `0`), where the cover names `X` only behind the covering atom's disjunct
`G ? X.f : ... : (res == X ? X.f : d)` (`_route_leaf_guards`, `_route_behind_guard`); changes the marking to: two leaves or more, or a
condition of leaf terms only, or a then-arm that picks on `res` and is no framing read. Classes `s16-route-last`, `s16-route-whole`; tests
`S16MemberReadTests`, `S16BareFramingLinkTests` (right `route_cell.vpr`, wrong `route_cell_whole_wrong.vpr` = the audit's Silicon-verified
text).
- **The lowering writes no bare link of a covered leaf** [R: `src/vir/lower.cpp`]: the disjuncts are built per atom at 15496-15590, the
  atom that covers `X` giving `G` alone for the read of `X` (15576-15580: no equality for the very place read), the result's atom
  `res == X` (15580); the chain is written at 15833-15837; an unguarded `G` makes the read direct, with no chain (15697-15701). The
  covering atoms are implicit ones, which stand before written output atoms (`src/vir/check.cpp` 4493-4497). The one skip of a covering
  atom's disjunct (a marked parameter, 15559-15563) has no legal read: `ref_to_uninit` rejects a postcondition that reads the member
  [R: probe `D/p/r1_marked.c`].
- Ablations on the P2 text (S16 classes): narrow rule removed, `picks` False, the leaf test dropped, any head condition: each fails [R].
- **What the owner decides:** under P2 the full framing of a member (`G ? Y.f : (res == Y ? Y.f : 0)`, the text of `s->b`; and
  `G ? X.f : (res == X ? X.f : 0)`) in the place of `*r` lints clean, where HEAD and P1 refuse it. No text rule reaches it.
- `c ? *p : *r` (the cell form) stays refused in both (Audit L5 note 3; not built).
- Run on the earlier admission text (same `lint_viper.py` as P2): 591 abc1/framing files with a cover or a routed read clean [R].

## Lines for `internal/notes/m4.8.md`
(f) stays open while only P1 is landed: the fix is P2, waiting for the owner. (d) unchanged.

## Left
No process of mine is left. `S2/lint-wt` holds P1 uncommitted (its `third_party` symlinks removed); `D/abl-tree` holds P1+P2 (HEAD export).
