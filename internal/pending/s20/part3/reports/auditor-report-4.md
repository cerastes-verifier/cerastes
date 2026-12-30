# Audit D (S20 session 1): rule D of record 0085, item 6, d3b against c2 and the base

**Verdict: PASS, no blocking item.** No wrong program verified, no right program ended in exit 3 because of the rule. Two should-fix.
Probes and tables: `$S/audit-d/` (p, p2, p3, p5, p8 run; p9, p10 mostly by emitted text; `b*.tsv`, `vv2.tsv` in the lane). Line numbers are d3b's `src/vir/lower.cpp`.

## Should fix
1. **Time on elements with several leaves of one scalar type** (`loop_below_invariants` 32685 to 32697: one quantified row per stored leaf). [R] Seconds, c2 then d3b; the c2 and base texts of the four-leaf fill are byte-identical, so the base pays c2's time.
   - four `int` leaves stored at `i`, from `i = 1` (`p4/lv4_plain.c`): lane 199/223 and 200/221; here 94/185 and 148/222 (loaded machine).
   - the same from `i = 0` (`lv4z_plain`): lane 216/288, one round. Nothing is below 0, so this common loop pays for a row that says nothing.
   - `v[i] = z`, four leaves (`whole4`): lane 374 / no answer in 400, one round; here d3b answers in 248, c2 not run here.
   - a nest with one pair (`p10/decl.c`): 128/178, one round. Two and three leaves: 6/7, 21/25. Four leaves of four types: 18/20.
   No program found that c2 answers and d3b does not within the default 300 s, but the four-leaf fills come close. The corpus does not show it (its longest run is 27 s). For you: accept and write the numbers in "As built", or give no pair where the entry value is the literal 0 (a change of rule text).
2. **No test depends on the range form** (`owns(ga)` in a function other than `main`, 32699 to 32714). [R] `selftest_cases122.inc` has only a local array, and record 0085's test list for item 6 does not name the form. [I] Dropping the branch would change no verdict: over the 23 changed programs only the local-array pin flips (L2's report 3). Commit 3 needs a right and a wrong one; `p5/helper_nest.c` verifies, and `p5/look_bump_wrong.c` fails at its `check` in the helper and in `main`. The self-test also has no loop that really writes below `i0`; `p5/inner_const_store_wrong.c` is one.

## Notes
3. **An older exit 3, not this row's:** `p2/c_atom_on_elem.c`, right, C23: `q = &v[0]` and a loop invariant `cerastes_owns(*q)` beside the place of `v`. "Loop invariant acc(..aw_v0__0) .. might not hold on entry", exit 3 on base, c2 and d3b alike. I found no entry for it by grep in handoff, questions, notes and the M4.8 planning files.
4. A loop that also allocates and frees a block gets no pair (`p5/owner_beside.c`): false `check`, text identical to c2's. Fail closed.
5. `loop_value` (32346) strips explicit casts too. Right today because a cast that changes the value is a `conversion` error (`p/i_cast_wrap_*`: that error, no exit 3). An M8 modular type must revisit it with the index type.

## The six points [R unless marked]
1. *Index:* narrow types, checked casts, enumerator, `+ 0`, `+ -1`, `const` local, `switch`, `goto`, `break`, `do while (0)`, depth 4, an uninitialised start: as the record says. Fifteen forms of assignment in a nested loop: every nested loop carries `i0 <= i` (text). `&i` in a `check`, enumeration and `volatile` indexes, floating constants: refused by the tool. Pointer, contract and comma forms: il-analyst-D's probes, read only.
2. *Second writer:* no pair for another index, a member copy at another index (the whole copy: il-analyst-D's probe, read only), a pointer into `v`, a callee given `v`, `&v[k]`, `&v[i]`, `&v[k].x`, or owning `ga`, or with a predicate instance. `p == &ga[0]` in a contract is refused, so that alias cannot be written.
3. *Where it must not stand:* none on plain arrays, ranges, a member array's cells, `reads(ga)`. A guarded `owns(ga)` has its row under the guard. The `bool` index: il-analyst-D's probe, read only.
4. *Ghost:* negative start, start past the end, two loops in a row, two indexes over two arrays, re-entry of an inner loop, an array declared in the outer loop: all verify.
5. *Wrong programs:* 12, each reported at its own line, none verifies on d3b, so there was no base question to answer. `p/x_no_store_contradiction.c` has the pair and a `check(false)` after the loop, which fails: the pair is not contradictory. It is true at the entry by construction and proved at each back edge.
6. *Time:* item 1. Emission for 40 leaves in 8 nested loops: 0.24 s on c2, 0.29 s on d3b.

No `inhale`, `assume`, axiom or bodyless method in the diff of `lower.cpp`; the self-test case `loop_below_call` has a trusted callee, as test scaffolding.

## Runs
d3b on the lane, both modes: 120 runs, 86 verified, 28 with errors, 6 not measured (three eight-leaf programs over 240 s; the plain one is not answered on c2 in 300 s either, the other two were not run on c2). d3b here: 20 programs of p2 in one mode, plus the timing pairs and three single runs. Every error on a program I had marked right was read: my own invariant or contract was wrong, except note 4's false alarm and note 3.
Not run: the lint, `run_tests.py`, the trigger re-read (another instance's), whole4 on c2 here. In the lane's last list 12 texts show "no verdict": I had removed them to end the queue. No process of mine is left.
