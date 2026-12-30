# test-mutator-M 6b: what happens if the row is lost (the spoil on the 19 open pilot units)

## Verdict
17 units (19 with the three 31204 literals apart). **Silicon's own check stands behind 11; 2 can never fail (C cannot reach); 4 are not discharged**: 2 need a test
(nothing behind: one verifies), 1 has only an internal row of the encoder behind it, 1 is not shown (the report does not name the row's condition).
No program verified wrongly on the unmutated tool: every unspoiled text verifies; all spoils are edits of the Viper text. No tracked file changed.

| verdict | units (pilot number, origin) |
|---|---|
| native behind (11) | 1 (23552), 2 (29792), 3 (30228, a formal: see below), 4 (31205), 5+11+16 (31204), 7 (37098, see below), 8 (31203), 10 (23537), 15 (34234), 17 (10931), 18 (12190) |
| C cannot reach (2) | 13 (10807: `!(g == null) ==> g != null`), 14 (24528: `perm(lv) >= min(.., perm(lv)) / 2`) |
| needs a test (2) | 9 (20988 unsequenced: VERIFIES with the row lost), 6 (22183 forming `&p[i]`: a later call's precondition reports, about the formed pointer, not `p != null`) |
| internal row only (1) | 12 (28810): only the encoder's internal assert "the pointer a function returns" reports; without internal asserts no native clause does |
| not shown (1) | 19 (23537): the callee's precondition reports a permission of the pointee, lost with the moved pointer, not the offset condition |

## Your first measure (the row dropped or weakened alone), on the 17
N (something still reports) 14; V 1 (unit 9); no run 2 (13, 14: cannot fail); needs a program 0 as a text could always be built (3 and 17 needed another partner).
What reports there is often another row of ours, so these N are weaker evidence than the column above.

## Method (counsel 3, points 1 to 6)
Per unit a `verified` test; spoil before R; A: R reports; B: the same with every user row of that operation dropped; live: B with `assert false` set after
the spoil: reported; C: rows dropped, no spoil: verifies. Smallest spoil: `== write` and `>= a` rows were also failed by a sliver (1/1024 below what the row
asks); no sliver ever verified where the whole share did not. Also run: B with the internal asserts of the span dropped too.
All of A, B, live, C hold for every "native behind" unit (5: only the one-slot spoil; its whole-range spoils and `lost alone` are NOT MEASURED, over the
limit; 11 and 16, the same folded unit, are complete).

**Not done, and it limits the claim:** counsel's point 7 (a script check that carries one program's result to every site and form of the unit). Each result
is one program and one form of the row. Each unit was built by hand (partner, spoil statements, the operation's rows): nothing here scales by itself to the
some 590 open units.

## Points for your judgement
- Unit 3: the failed fact is a formal's (`0 <= n`), spoiled by taking the `requires` out of the text. By your rule for a formal's null it would be "needs a
  test" instead (then 10 native, 5 not discharged).
- Unit 7: the report stands at the loop's `decreases` line (the pure function's precondition), not at the call or the `invariant`.
- Unit 15: the row is written as `if (!cond) { assert false }`; its `if` blocks were dropped with it (left in, the condition's own read fails first).
- Unit 17: in every verified program this row's branch is dead (15 rows probed); the spoil unfolds the tree first. With the whole share gone an internal row
  reading the field reports first; with internal asserts dropped, or with the sliver, the `fold` does.
- For the owner's sizes: 4 of 17 not discharged, 2 of them with nothing behind. On counsel's some 590 open units that is about 70 (nothing behind) to 140 (all
  not discharged) tests; 17 units is a small sample (counsel's range was 10 to 210).

## The phase-2 count (no prover)
0 lines that a strengthening mutant stands on (guard-true 32,433, bound-strengthened 38,894, bound-moved 734, amount-raised 2,533; 38,502 lines; 6,282 tests,
tests/long among them) lack a mutant that drops or weakens the row. Made with the run's own viper_mutate.py. So phase 2 adds no line.

## The literal fold
`bymessage.py` folds string literals (self-check extended); the function-type form stays apart. Unit ids of literal units change: `mk_targets.py` at phase 1's
end takes the folded ones.

## Files (under build/m4.8/s2/lane-m/)
spoil/pilot.tsv (per unit and spoil: controls, results, what reports, verdict), spoil/spoil.py (build, table), spoil/spoilrun.py, spoil/proberun.py,
spoil/find.py, spoil/runs.json, spoil/detail.txt; phase2/count.py, phase2/summary.txt, phase2/without.tsv (empty).
