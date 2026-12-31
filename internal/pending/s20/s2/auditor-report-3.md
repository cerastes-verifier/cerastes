# Auditor (Opus), S20 session 2, report 3: re-read of the cap of question 2267 (e1 to e2)

**Verdict: PASS. Nothing blocking. One should-fix (a missing test), three notes.** No right program in exit 3 was found, and no wrong program that verifies. Lines are `$S/e2-wt/src/vir/lower.cpp`, equal to the worktree's file when read. [R] read or run here, [I] inferred.

## The claim holds
Suppose an enclosing loop would have a row for leaf `m` at index `i`, and the cap takes `m`'s row from a nested loop.
1. The enclosing loop has a row only if every store that reaches `m` is at one index (32454-32459). The nested loop stores `m`, so its index is `i` too [R].
2. The walk of the enclosing loop contains the walk of the nested one: `While` walks condition, body and step (32592), and no clearing of `ok` ends the walk of the other statements. `at_index` is filled before `ok` is touched (32452). So each leaf counted at `i` inside is counted at `i` outside [R].
3. The lines that skip a leaf before the count (32771, 32781) skip none outside that they count inside. `cells`, `const_leaf` and `owns` belong to the place; `reach` and `unsaid` come from `writes_in`, which only grows outward (33269) [R].
4. The group key (atom, object, field, index) is the same in both loops: two atoms are counted apart in each, and an enumeration has a field of its own [R]. An array declared in the outer body has no place in the outer loop, so no row there [R].

The other ways for a nested loop to lack a row also deny it to the enclosing loop: a store in another way, an index that is reassigned, a start at 0. I looked for a leaf that the sets reach but the walk does not, and found none [R code].

**Ghosts:** a ghost is made only while a kept row is written (32724), so neither stands without the other. **Order:** rows keep e1's order. In a loop over the cap with two indexes the two `li <= i` lines, declarations and assignments can change places, and so can the lines a nested loop inherits. If no loop of the program is over the cap, the text is e1's.

## Checked on texts (no Silicon) [R]
`$S/auditor-3/fuzz.py`, `fuzz2.py`, `check.py`: 2,720 random programs (nests up to three deep), 2,105 accepted by the tool, C23 and C++20. They mix local arrays, globals in `main`, `owns(ga)` plain and under a guard, arrays declared in a loop body, two indexes, starts at 0 and 1, `v[i] = z`, `v[i].t = u`, `long`, enumeration, `bool` and `const` leaves, member arrays, calls and `break`.
- 15,324 pairs of an outer row and a nested loop: the nested loop always has a value row for that cell under the same guard, and the outer `li <= i` where it assigns the index.
- Every ghost has its declaration, its assignment before the label, its `li <= i` and a row. No group has more than three rows. Without the `li_` lines, e1 and e2 are the base's text.
- 956 programs lost rows to the cap. In 18 of them lines changed order, always as described above.
- Control: the same checker on e1's text with the cap counted by rows reports 112 programs, so it does see the failure in question.
- Two `owns(ga)` atoms in one contract, and `owns` beside `reads` of one global, are refused by the tool, so that nest cannot be written.

## Runs, one at a time through `memrun` [R]
| program (`$S/auditor-3/p/`, C23) | e2 | base |
|---|---|---|
| `right_held.c`: guarded `owns(ga)`, outer stores `d`, inner four `int` leaves and `e`; checks `ga[0].e` | verified, 20 s | false `check`, 20 s |
| `wrong_held.c`: its twin, `ga[0].e` really written | `check`, line 20, 18 s | not run (it does not verify) |
| `capped_nest.c` | `check`, line 18, 40 s (the known false alarm, not exit 3) | not run |

The record's reason is right: `capped_nest` with the cap counted by rows (a text I cut from e1's) fails in Silicon with "Loop invariant ... might not be preserved", 57 s.

## Issues
1. **Should fix (test): 32786, the range branch of the cap has no test.** The range tests use a structure of two `int` members, and the new self-test cases use locals only. `right_held.c` would catch a count by rows there [I]. A cap that is missing there needs a `check(ga[0].a == ..)` that fails, as in `loop_below_four_members_false_alarm.c` [I].
2. **Note (time only).** Only stores at the index count, as the record says. `v[i].a`, `.b`, `.c` beside `v[0].d = 6` or `set(&v[i].d)` keep three rows although the loop writes four `int` leaves (`p2_const_index.c`, `p6_call.c`). I did not measure their time.
3. **Note.** The cap only removes invariants that Silicon would have proved, so it cannot make a wrong program verify. The diff has no `inhale`, `assume` or axiom.
4. **Note.** The comment at 32740 leaves out why the index is the same in both loops (point 1). One clause would complete it.

Not done: the self-tests, `run_tests.py`, the lint on e2's texts, the times behind the number three. One of my commands held a `cd /dev/null` against the rule; it failed and changed nothing. No process of mine is left.
