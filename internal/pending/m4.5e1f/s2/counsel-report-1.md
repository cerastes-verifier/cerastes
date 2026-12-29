Item 1: PROCEED AFTER THE CHANGES (no way found for a wrong program to verify; five text changes, one measurement owed). Item 2: one question, settled on a condition; none sent back.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f; S = W/build/m4.5e1f/s2. lower.cpp lines: the working tree with p0 as I read it (il-analyst-2 is editing it).

## 1. Record 0081 item 6
**Soundness: fails closed.** Changing the formula is inside the plan: section 3 ("revised only by the tables below"), the record's status line, section 5 (a shape over the time rule keeps the first slot).

(i) "The amounts refuse no program that verifies today": HOLDS for the amounts.
   `kr < amt_k` needs `g && n > 0` and a slot below `amt_k`; today's row demands at least `amt_k` there under the same `g`, so it fails today. The new row `none < kr` is `none < amt_k` elsewhere, which every method requires without a guard (`amount_bounds`, 28695); `main` has `write / 2`. Heap part: today's row makes the least equal `perm(first)`. It says nothing of TIME (g05): only the Silicon set over the older programs shows that.
(ii) "No divisor": HOLDS. `many_read_atoms` counts sites of the whole `requires`: globals, string and element atoms, argv, assigned parameters. So a structure's array part beside a range over that array is two sites, and out. The rule is asked per field and places meet only within one field, so both of a pair are in or both out. What is left is one site: two array parts, in different member blocks.
   One pair the sentence misses: the `const` array part of an `owns` atom, held at `write / 2`, can be one cell with a read range (record 0078 item 10, "Two atoms": a half and a read share fit). `range_may_meet` skips `o.owns`, as the base does. Fail closed: `kr` never asks more than `amt_k` did, and Viper checks the sum in the invariant. Say it.
(iii) "A wrong `kr` never accepts": HOLDS. For range places no conjunct or row has `kr` in a condition; `none < kr` is asserted, and kept values are proved again at the back edge. For heap parts `kv > none` does guard conjuncts (36043 on), so `none` makes them vacuous: the loop then holds nothing and knows less, and a read in the body is `permission`. I found no row that takes `kv == none` as a licence; the whole-block framing uses (7990, 8153, 8336) are not concerned.

**Findings**
1. BLOCKING for the commit of the text: the time rule is not final. S/t-p-time2.md does not exist yet, and test-mutator-2 is measuring the very chunks the definition leaves out (a local array, address-taken locals, a `const` table, malloc cells, heap part beside a cell or a range). Wait for it, or write "provisional until t-p-time2" into item 6.
2. SHOULD FIX, unproved: two array parts were NOT measured in the final form. p0 divides there: S/test-mutator/run4/p0/07b_part_two_R.vpr 132 and 139 have `least / 2` (`range_may_meet` counts a sibling part when the leaf is empty). T-P's "two array parts: inside" and the smoke probes of 07b are of another formula. Run 07b R, Wb, Wa on the final binary and say so.
3. SHOULD FIX, missing: item 7 (5b) has no place for the sum form. Lines 142 to 145 of that file carry the sibling's `kr` as an addend (`kr_0 + (same block && ... ? kr_1 : none)`), at the entry and the back edge. The lint must admit exactly that. Item 6 should say that the marked rows keep their sum form.
4. SHOULD FIX, wording that is false or ambiguous:
   a. "exactly one `:=`, never in the body": an inner loop's `kr` and `kb` stand in the OUTER body. Write "never in the body of the loop whose rows name it".
   b. T-P, "Measured with a prototype": the refusal by the fixed `M` was argued by reading (S/t-p.md (e)); no binary had it. Say "by reading".
   c. Chunks: does a range place count heap array parts? The text counts them only for heap parts. Say which, both ways. "The function holds three chunks" should read "its `requires` and its read-only blocks give".
   d. (i) is stated for `kr` only; add the heap part's sentence, and "in amount, not in time".
5. SHOULD FIX, log it (1923, for the owner's review, as 1917 was): the time rule narrows his 1900. Four of section 2's six approved self-test flips (`two_reads` / `two_reads_eat`) do not happen, section 4's positive "two places that meet" is not built, and a range over a structure of three members of one type keeps its false alarm. No `expect:` line changes, so it is no stop. The Memory page must name the three-member case.
6. NOTE, not measured: a structure with an array member and a scalar of one type (`int a[3]; int n;`, session 1's `range_least_member_array` shape) in a loop: two chunks, one with an inner binder. Also two `int` leaves with a nested loop or a lend in the body. Add them to t-p-time2.
7. NOTE: a heap part with a slot given away whole, after a keep, now passes the loop, and the error comes in the body. A test that expects `permission` at the loop line there would move: a stop if the regeneration shows one.
8. NOTE: `heldgroup_loop_consume.c` and `main_args_loop_literal_callee_consumes.c` keep in the BODY. By reading they stay `permission` at the closing brace (the loop starts at `amt_k`). Confirm in the Silicon set.

## 2. Question 1922
- **Soundness first:** fails closed.
- **Answer:** settled, (a), on a condition. To log: "1922. Session 1's calls stay as built for a range over a structure of three members of one type: a correct program verifies (13 s against 9 s), the wrong one is reported in 100 to 102 s against 7 to 11 s, inside the driver's 300 s. It is over the plan's section 5, so it is listed as a deviation for the owner's review; home M4.8."
- **The condition:** t-p-time2 (d) measures the neighbour, a two-`int` structure beside one `reads(*x)`, at a call. If a wrong program there gets NO verdict in 300 s, this answer does not cover it: 1917 kept the first slot for exactly that. Bring it back; giving calls the chunk rule would refuse programs that verify in `main`, which is the owner's.
- **Why:** default limit 300 s (src/driver/verify_main.cpp 78, 99); S/t-p-time.md, "Calls" and its repeats.
- **The alternative (b):** refuses correct programs that verify in `main`. But the brief's second ground is not borne out: no `range_least_*` test has three chunks (`range_least_struct.c` has two `int` members; the `W` and `B` tests an array and an `int`), and V-A's list shows none by file name (I did not open them all). Do not log "tests would change" without a regeneration.
- "On no page": acceptable, since the verdict is right and in time. A shape with no verdict would need its sentence.

## Checked
Read: the diff; t-p.md, t-p-time.md, t-p-lint.md; the test-mutator's and il-analyst's reports 1 and 2 / 1; the state log; the plan; record 0081; 0078 item 10; `range_places`, `range_row_amount`, `many_read_atoms`, the heap parts and rows of `loop()`; the emitted Viper of 07b, 09 and 11. T-P's times agree with t-p-time.md.
Taken unverified: that every run was made as reported, and 66 of 66 probes. I ran nothing.
## Needs
S/t-p-time2.md (findings 1, 6; the condition of 1922); 07b's three programs on the final binary (finding 2).
