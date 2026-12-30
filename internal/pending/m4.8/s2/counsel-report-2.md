# counsel, call 2 of M4.8 session 2: the unit for reading the mutation run (2212)

**4 questions: 3 answered as advice (1, 3, 4), 1 answered "no" (2). The ruling itself goes to the owner. Do not put (b) to him as method.md words it: its site is the wrong one, and it would hide most of what the run found.**
No verdict of the tool depends on this. The risk is evidence that looks stronger than it is. My tallies are over `lane-m/all.jsonl` (phase 1 at about 60 %), covering classes only, read from the kept maps; no Silicon run.

## 1. What (b) hides, and the unit I would defend (advice)
**Blocking: a site on `emit_assert` is one site for nearly every expression.** `lower.cpp:26551`, in `emit_full`, writes the checks collected in a full expression. They are made by `obl(...)` (4023), called from 126 other lines: reads (7413, 7416), `+ - *` (22668, 22674),
division (22685), shifts (22709 to 22732), call rows (22985 to 23603). With the site on the helper these all merge, split only by category. So "rows of two emitters never merge" (method.md section 4 (b)) is false, and "at most about 200 sites" counts the wrong lines.
What so coarse a unit does to the open list (units without a kill / all units):

| unit (each with the mutant class and the category) | open / all |
|---|---|
| category alone (what 26551 comes near to for expression rows) | 9 / 88 |
| + the row's diagnostic from the map, quoted names and digits folded | 367 / 781 |
| + place kind (`v_`, `d_`, `lv`, `tok` ..), guarded, quantified, top operator | 1,299 / 1,985 |
| the whole folded row (the letter) | 3,823 / 5,837 |

Other merges, by line:
- `block_rows` (10909) makes the null, token, offset, liveness, cell and flag rows (10939, 10952, 11000, 11007, 11063, 11067). They reach `emit_assert` through one lambda per caller (11851, 31253), with a computed category (`cat`, 10929).
  **Trap:** `add` is a `std::function`, so a defaulted `source_location` cannot be passed through it. The site must be an explicit argument at each `add(...)`.
- `named_const_check` has 13 callers and one `emit_assert` (40260). `range_check` (239) emits nothing; it returns an expression, so its 22 calls are no sites.
- Exhales: every jump goes through `leave_to` (28479) to `scope_exit` (7233) or `array_scope_exit` (7084). By site alone a kill at a `break` covers the `return`, which is exactly entry 1116. An `exhale` also has no map entry, so no message helps.

**The unit to defend: (origin, class, category, folded diagnostic).** Origin is the line that BUILDS the check: the `obl` call, else the `emit_*` call outside `emit_full`, else the `add` line in `block_rows`; for an `exhale`, its line plus the jump it stands before (`l_end`, `l_brk`, `l_cont`, block end).
The diagnostic separates call, return, loop entry and back edge where one origin serves several; the origin separates rows that share one text. Four conditions:
1. **For a dropped row, only `lost` or `verified` counts as a kill.** `judge` (`viper_mutate.py:1109`) also calls `new` a kill: 322 of the assert-dropped ones. There every expected error stayed and another appeared, because a passed `assert` is also assumed; it does not show that the check is noticed. The table's 367 becomes 403.
2. **List the origins with no mutant at all.** `check_rows` (506) mutates only rows at a C line with an expected error, so an origin that no such line reaches is invisible today, under (a) too.
3. **Publish the forms.** Of 310 assert-dropped diagnostics with a kill, 103 also have a form (place kind, guard, quantifier, operator) without one: for "calls `_`, which needs to own `_`", 38 of 39 forms. The list goes to S10 with the whole-row list.
4. The patch goes on the base `6a648313a2`, not on HEAD (`lower.cpp` differs), and its Viper must be byte-identical to the base's; otherwise the line numbers do not join to the results.
The open count of this unit is NOT MEASURED: at least 367 today (403 with condition 1). The diagnostic half needs no patch and can be tabulated now; it also survives the join, where line numbers do not.
**The alternative:** the 1,299 forms as the blocking unit. More honest per row, but about three times the reading; I would publish it, not block on it.

## 2. A reading that needs no change of words: no
- "A row no must-fail test aims at is no survivor" contradicts record 0067: item 2 defines a survivor as "a row no twin exercises", item 9 as a mutant after which exactly the base's errors remain. It would discharge 2,212 groups by definition, and those are the finding.
- What does help: 2212's words do not name the unit of "elsewhere". The whole folded row is record 0067 item 9's group and the tool's `SHAPE_WIDTH = 0`; item 16 already found that key "not a usable commit gate" because "row shapes are per program", and applied "each check row a part adds is shown exercised by a killed mutant". The new unit follows that precedent.
- It still changes what plan section 8 accepts and amends 0067 item 9, so it is the owner's. **Correction to the brief:** 2212 was not his answer; it was "settled by the planner, for his review" (`questions.md:5003`, 5021). Tell him so.

## 3. The three named entries: owed; choose mutants by writer, not by number (advice)
- They are owed: the plan (section 6, lane M) names them, and no class reaches them. Hand mutants stay inside the plan.
- **"Or goes to S10 by name" does not.** The plan and the triage (section 7) say a survivor "brings the entry back to M4.8". A miss gets a twin here; anything else is the owner's.
- Start from what is on disk. In these notes "Silicon verifies a must-fail program" means the test NOTICES the mutant, a kill:
  - `offset_of`: S11's Audit LB, F1: the extra disjunct makes `heap_loop_carry_and_leak.c` and `heap_loop_null_root_two_nulls_dropped.c` verify. Two kills recorded on older Viper; repeat both on the base.
  - 439 (b): `m4.8.md:443` says two tests catch it "and nothing else does": `owning_param_nobody_route_null.c` and `owning_param_nobody_leaf_null.c`, both in `tests/memory/negative/`. Repeat both. Most important of the three: the position is ASSUMED, so Silicon cannot object.
  - Read chain: the program was an audit probe, "not a test" (`internal/pending/s11/s1/lint-chain-gap/range_bad.c`). `heap_array_loop_cell_invariant_about_zero.c` has a recorded kill for the arms that name a token; I found none for a lost RANGE arm. Repeat the two saved mutations on the probe; if they verify, adopt it as the must-fail test.
- Then one mutant per writer: each place that writes a null test into an assumed clause; each copy of an invariant (next clause's prior, entry row, back-edge row) for each kind of arm; each writer of an exemption term. If that is more than ten, it is more than ten.

## 4. The text for the owner
> **Question (next free number). What must the mutation run show before M4 closes?** (No soundness content of its own: no verdict changes. It decides how strong our evidence is that the tests would notice if the encoder lost a check.)
> The run deletes or weakens one check at a time in the Viper of the must-fail tests and looks whether a test notices. Question 2212, settled by the planner for your review, says every unnoticed change needs a kill elsewhere in the corpus, a new test or a stated reason, or M4 does not close.
> It does not say what "elsewhere" compares. The tool compares the whole text of the check, which differs from program to program. At 60 % of the first phase 3,823 of 5,837 such texts have no kill; about 900 may still get one. In a pilot of 40, 34 were checks that no test we tried makes fail.
> **(a) Keep the whole text.** Strictest. About 3,000 texts would each need a test or a reason, many of them the same check in another program. M4 stays open until that is done.
> **(b) Compare by the line of the encoder that builds the check, together with the error message it gives the user (recommended).** Each such pair needs one program in which losing the check loses an expected error; a pair without one gets a test or a reason, or M4 stays open.
> By message alone 367 of 781 are open today (403 by the stricter rule for a kill that we would use); with the encoder line as many or more, not measured yet. Cost: a private patch that is never committed, one regeneration without the prover, and those tests.
> What (b) does not show: one line can write a check in several forms, and one noticed form covers the others. Today 103 of the 310 messages with a kill have such a form. We would publish that list and the whole-text list and hand both to S10, and the record would state the limit.
> **(c) Close M4 with the list as it is, unexplained, as input for S10.** Cheapest. Messages that no test guards today would stay unguarded at the close.
> **Recommendation: (b).** Until you answer, 2212 stands as written and M4 does not close on this point; we go on with the run and prepare the table for (b), which commits us to nothing.

The last line matters: the 15-minute rule takes the fail-closed option, and here that is (a), not (b).

## Checked
In the sources: `lower.cpp` at the lines cited; `viper_mutate.py` (`judge`, `check_rows`, `row_key`, `groups_of`); record 0067 whole; plan section 6 lane M and section 8; 2212 and its heading; `m4.8.md`, `s9.md` and the triage on the three entries; Audit LB's F1. My tally gives the tool's 3,823.
The script is `/tmp/claude-1000/s/495560940775/scratchpad/an.py`; its place, guard and operator folds are rough regular expressions, so read 1,299 and 103 as sizes, not as lists.
From the brief or method.md, unverified: the pilot's 34 of 40, the 901 groups that may fall, 2,212 and 1,540, the peel's cost.
## Needs
- The open count of (origin, class, category, diagnostic): the patch and one regeneration of `6a648313a2`. Give him the number if it exists before he answers.
- Whether the peel counts as "the mutation run" of his answer to 2346: the state log limits that word to the run itself. If in doubt, run it in the night hours.
