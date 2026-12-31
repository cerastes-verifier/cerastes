# Audit L: the lint's rule for a guarded leak row (2026-12-31, Opus)

Diff: `git -C W diff -- scripts/lint_viper.py scripts/test_lint_viper.py`. No proof run by Silicon; W unchanged. Probes: S/audit-L/.

## Verdict
NO BLOCKING ISSUE. No contract ordering that stands under a `!` in the spelling of the lowering gets through. Neither widening ("any address", "the field's zero") is a hole.
Four things to fix, all in the lint or its tests; none changes a verdict of the tool.

## What the old rule refused
HEAD's rule could not parse any `assert forperm t: Ref [t.tok] :: ..` line, so it refused EVERY such line that has `!(`, `== block_of(` and `offset_of(`. "The old one refused it" therefore says nothing by itself; the useful reference is S21's own lint, which accepts all of them.
On 13 other kinds of line (`assert`, `if`, `:=`, `inhale`, `invariant`, `forperm` over `lv`, a predicate, two fields, another variable, negated, guarded) the two rules answer alike on 66 guards each (nonleak.py).

## Issues
1. SHOULD-FIX, scripts/lint_viper.py `_membership_cell`: a third spelling of the membership test is not known.
   A local array is held as `block_of(A) == block_of(v_h) && 0 <= offset_of(A) && offset_of(A) < 2`. Two effects:
   a. Refused though right (fails closed). S/audit-L/p3/ptr_into_local.c (`int h[2]; int *p = h;` with `p[0] == 0 || cerastes_owns_block(q)`), p2/range_and_local.c. HEAD's lint refuses too, S21's accepts.
   b. Not checked when it stands alone: `!((<that test> ? <another cell>.v_int : 0) == 0)`, default 7, or no read at all pass the rule (last.py).
   Arrays of structures have a fourth spelling (`offset_of(parent_of(block_of(A)))`); beside a plain range it is refused too: p2/struct_and_range.c, p2/range_and_struct.c.
   No file of the corpus has these rows, so the check stays green today; the next test of the form turns it red.
   I tried the third spelling in a scratch copy: the two programs pass, the three wrong texts are refused, the 46 tests of NegatedLeakRowTests and PointerOrderTests pass, no other answer changes over 59 files. The fourth can be a line in s9.md.
2. SHOULD-FIX, scripts/test_lint_viper.py `NegatedLeakRowTests`: 19 faults planted in the rule, 9 not noticed (rulemut.py). One is equivalent (`value-not-read`: the cell is read in the test already), one only makes the rule stricter (`offsets-anywhere`). Seven are gaps:
   the lower bound unchecked; the lower bound with any operator; `kv_` unchecked; `none` unchecked; the sides of the membership test not read (an ordering in the range's base, its count or the named place); the last branch not read; arithmetic over offsets not seen.
   The rule itself refuses a row of each of the seven kinds; no test holds it to that. My rows: mut.py (`bare-in-base`, `bare-in-K`, `bare-named-place`, `range-reversed`, `range-lo-strict`), last.py (lower bound alone reversed), gaps.py (the other four).
3. SHOULD-FIX (small), `_membership_cell` and `_offset_term`: two ways to compare offsets under a `!` still pass.
   `offset_of(A) < offset_of(B) + (offset_of(q) - offset_of(B))`: the count is not looked at. The tool refuses a pointer difference in an atom's count (p/paramdiff.c), so refusing `offset_of` there costs nothing.
   `(c ? offset_of(p) : 0) < offset_of(q)`: `_offset_term` does not look into a `?:`.
   The lowering writes neither today. Both are one-line changes; tried in the same scratch copy.
4. SHOULD-FIX (words), internal/decisions/0088-*.md line 195 (uncommitted): "two offsets may be compared only in the membership test of a framed read, and that `?:` reads the same cell" is false for issue 1b and issue 3, and "reads S21's guarded leak rows too" is false for issue 1a. The docstring of the test class says the same.
5. NOTE. A negation without `!` passes when the line has a `!(` elsewhere: `((S ? 1 : 0) == 0) && !(..)`, `S == false`, `S != true`, `S ? false : true`, `S ==> false`, De Morgan's form (S = a contract's ordering). 1c's reader never saw these on any line. In the leak rows I emitted the `||` path is always `!(<left>)`, and inside it `(S ? 1 : 0) == 0` is refused.
6. NOTE, older (S21). Nothing ties the guard's framed read to the row of item 7 that says its cell is held. With one wrong guard written at all 37 places of the file (another block, count 0, another `kv_`, the range branch dropped) the whole lint is clean, and S21's own lint is too. Item 7's row still states the right framing term, so a read that falls to its default in silence would show only in the must-fail twins. For s9.md.
7. NOTE. Right rows with a user's ordering in the guard are refused (p/andread, arm, eqzero, nebool, intoforder, notorder, condorderread, ptrorderread): the known limit of s9.md line 782, wider than its two examples (any ordering in the guard, also one of two pointers read from the range).

## The two widenings
- Named place = any address: no hole. The place and its `kv_` cannot be tied by name (`loc(member(v_v__1, 0), 0)` goes with `kv_h1_m0__0`), and an ordering inside the place is refused. `A == A`, `A == null` and a `kv_` of another place pass; a test that holds wrongly makes Silicon ask for permission to `A` (reasoned, not run); one that fails wrongly is issue 6.
- Default = the field's zero: no hole. It is a literal, so it can hide nothing; `false` and `null` are what the tool emits (p/boolcell, p/ptrcell), `0` for function pointers, enumerations and characters.

## Numbers
| Hand-edited rows of loop_atom_read_range_guard_local.c (c++20) | Files | Rule passes | Whole lint clean |
|---|---|---|---|
| Only the leak row changed | 72 | 39 | 1 |
| The guard changed at all 37 places | 66 | 33 | 33 |

The first line's one clean file is the unchanged one: the rule of record 0059 item 10 refuses every leak row whose guard differs from the loop's, or that names another list, token or block. So rule 1c counts only for an error that the encoder makes everywhere alike.

## Reproduced
- The 20 files: HEAD's rule refuses 20, the diff 0, over all 30 files of S/side-join1/vpr whose token leak row has `!(` and `== block_of(`.
- plant.py: 104 planted faults, 0 survivors (its own counts: 20 rows + 104 = the "124" of the report, which counts the rows as mutants).
- NegatedLeakRowTests and PointerOrderTests: 46 OK; the new class fails against HEAD's lint; ProbeTwinTests and ReadOnlyBlockTests pass with a current jar.

## Not tried
- The full lint over 21,265 files after the last edit (a run by someone else was live), lint_mutate.py, the whole self-tests.
- Any proof by Silicon: whether the programs of issue 1 verify, and the base's verdicts. No wrong program was found, so there is none to compare.
- C++ sources, nested and `do` loops with my programs (hand-edited rows only at one nesting level), heap arrays (`calloc` of a count is refused), a guard in a kept walk or over a predicate.
- Finding 2 of the owner's report (the two tests moved to pending).
