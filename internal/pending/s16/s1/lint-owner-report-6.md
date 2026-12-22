# lint-owner-4 report 6 (S16 s1): Audit L2's findings

**Outcome.** Findings 1, 2, 3 and note 5 are closed. Note 6 is not built. Both long test scripts pass on the final files. All of `$W/scripts`
(parts 1, 2 and this) is ready for Commit 1. `lint_viper.py` sha256 baa871b2ea77; all hashes in `S/lint-owner-4/final.sha256`.
`S` = `build/s16/s1`. [R] = output produced or code read this session; [I] = inferred.

## 1. Changes (on top of lint-owner-3's files; originals in `S/lint-owner-4/orig/`)
- Finding 1 (`routed_read_problems`, new `_route_reads_leaf`): a conditional whose else-arm is `res.v_F` and whose then-arm reads a leaf cell
  anywhere in it is a routed read; the old mark (then-arm picks on `res`) stays. A chain of no link under `res == L` alone is accepted where
  the cover is that one leaf.
- Finding 2 (`cover_guard_problems`): a carried clause's chain is exactly `!(P == null)`, then `!(C)`.
- Finding 3 and note 5 (same function): the block clause of a covering place's pointer (`P` with `res` turned into `E`) stands under null tests
  only, once. `_cover_last_arm` factored out.
- `lint_mutate`: `s16-route-chain`, `s16-cover-antecedent`, `s16-carrier-respelled`.
- Tests: 3 new cases in `test_lint_viper.py`, counts in `test_lint_mutate.py`; testdata `collapsed.vpr`, `collapsed_wrong.vpr` (+ maps,
  `collapsed.c`; the maps' path rewritten to `scripts/testdata/s16/collapsed.c`).

## 2. Proofs [R]
| proof | result |
|---|---|
| `test_lint_viper.py`, whole, final files | 2635 OK (1395 s), `S/lint-owner-4/test_lint_viper.log` |
| `test_lint_mutate.py`, whole, final files | 104 OK (269 s) |
| Probe pair under Silicon (2 runs, `lane-b.slot`) | `collapsed.vpr`: check reported at L130; `collapsed_wrong.vpr`: VERIFIED. New lint: clean; refused |
| Sweep (cover, routing, share sum, grouping) over ab1 (17,819), base vpr+st, c2 regen+st, a3 vpr+st | 0 problems (366 files hold what the rules read) |
| `lint_mutate --new <final> --base S/base-wt/scripts --scope contracts --max-per-class 2`, 16 files | regressions 0; every `s16-*` class 0 clean |
| Audit L2's mutants (`S/audit-l2/{mut,rmut,smut,umut}`), full lint | all c12, g1-g6, r3/r3b/r3c/r30, s1-s13 refused |

Not run: the full lint over lane A/B/C file lists (only the three changed rules differ, and those were swept at rule level); `abc1` has no
generated tree and was not swept.

## 3. Still clean among the auditor's mutants
| mutant | why |
|---|---|
| f0, r0, r9, f1, f9 | control, or the same formula |
| r14, r26 | a plain leaf read / a conditional on the cell outside the routed read: a user can write both (Audit L2: out of reach) |
| h2, h3, r8, r22; u1 | the cover, and the null test of an uncarried clause, are read by no rule (findings 4 and older) |
| r25 | two edits: collapsed chain AND else-arm `(res.v_int + 0)`; the briefed mark asks for the else-arm `res.v_F` |
| q73/q140 (6 each) | note 6 |

## 4. Deviations and residue (for the orchestrator)
1. The routing mark as briefed also refuses a user's `c ? s->a : *r` in a postcondition (else-arm a bare `res.v_F`, i.e. no leaf cover). No
   emitted file has it (sweep). Fails closed, lint only. Narrowing it to methods whose cover has leaf terms would admit it; not done.
2. Finding 3's closure changes one part 1 unit-test line: a carrier under `(k != 0) ==>` was asserted clean and is now refused. It was a
   lint unit test, not an `expect:` line. A bodiless contract that owns a covering field under a user's condition would be lint-refused (0 of
   12 emitted).
3. "Null tests only" admits any pointer's null test above a carrier, `!(null == null)` included: null tests above clauses are read by no rule
   (older, as u1).

## 5. Lines for `internal/notes/m4.8.md`
- lint (Audit L2 finding 4): the output object's cover is read by no rule against the method's own parameter clauses; a cover and a routed
  read's condition wrong the same way are clean.
- lint (Audit L2 note 6): a return's share sum is judged by each term's form, not that the terms are the method's own (guard `(false) && E`,
  `lvloc(block_of(res)) == lvloc(block_of(res))`, swapped amounts, a term twice or a third term are clean; Silicon checks the line).

No processes of mine left. (A `test_li..` run under `S/audit-l3-wt` is another agent's; not touched.)
