# counsel, S19 session 1, report 2: question 2234 (the stop in the capped run)

**3 questions answered; the wording of the record's rule goes back to you. The direction of (a) is right, but the rule being built is wrong in both directions. Tell il-analyst-C5 now.**
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s1, L = W/src/vir/lower.cpp.

**The correction, for C5:** take no cap where `older_text(x, arg, k)` (L 24239) keeps the text of before question 668, reached under the same guards as in `own_param` (L 24281). Do not test for `t__<n>`.

## 1. Is (a) right, and is its rule wide enough?
Soundness: fails closed. The site goes back to the amount the base lends, and every row stays.
**Answer: advice. Yes to dropping the cap, no to the rule "the amount starts from `t__<n>`".**

- **`t__0` is not a held group's total.** It is the local that `literal_lend_cap` (L 16081, record 0075 item 10 (i)) binds for nearly every lend in a function that holds a string literal, whatever place is lent. It holds the place's own least permission, often already less the group's share.
- **Too narrow: two more tests should fail on `a1`, and the rule misses them.** They are `tests/memory/negative/heldgroup_alias_reads_int_ro_keep.c` (command 655) and `heldgroup_pred_reads_cell_int_ro_keep.c` (645), the read-only-global siblings.
  - Neither is in the fetched table yet (592 of 773 rows).
  - Their text changes exactly as in the two failures: `mn__2 := (mn__1 < amt_0) ? mn__1 : amt_0`, with no `t__`, because no literal is held.
  - If either ends exit 0, my reading is wrong: send it to me.
- **Too wide: it takes E19, E20, E3 and F14 away from every function with a string literal.** In the corpus 178 of the 232 literal sites I count (you count 238) already lend the own amount less the shares; they have nothing to do with this failure. No new Part A test has a literal, so nothing would show the loss.
- **Why `older_text` is the right line.** S16's amendment of 0075 item 9 (the owner's answer (b) to question 671) keeps the older amount at these sites on purpose, so that a keeping callee gives `permission` and not exit 3. Item 3's cap undoes that choice. All four tests are its pins: C1 (a predicate) and C2 (a tested alias), each for a literal and a read-only global.
- **Expected size:** 8 programs, 16 files: `heldgroup_{alias_reads,pred_reads_cell}_{char_lit,int_ro}.c` and their `_keep` twins. My scan is by text, so C5 confirms it; any other file needs a reason.

**Probes for C5** (base, `a1`, new binary):
1. `call_lend_local_range_cell.c` and `call_two_given_results.c` with a string literal held in the function. I expect exit 3 on the base and "verified" on the new binary. Keep one of each as a test with its wrong twin.
2. A keeping callee of a `reads` cell of the group's field at sites that `own_param` leaves for another reason: a member `p->c`, a structure with an array member; once in a program with a predicate, once under an alias test. If the base gives `permission` alone and `a1` gives exit 3, widen the rule to: a `reads` cell of a held group's field, rooted at a parameter, with `own_param(x) < 0`. If not, stay with `older_text`.

Range sites need nothing: a `reads_range` bounded by the caller's read amount already has `amt_j` in its minimum, and the others take the own amount. Item 4 needs nothing either: `older_text` holds only for parameters.

**The alternatives.** (b) puts new rows in many files, outside the plan's items. (c) changes `expect:` lines, the owner's word only.
**To you:** item 3 of record 0086 needs this exception in its text, "as built", naming 0075 item 9's S16 amendment; also correct "Existing Viper that changes" and the wording of 2234, and list 2234 for the owner's review.

## 2. What must be proved again?
Soundness: no content of its own. **Answer: settled; your plan is enough with these additions.**
1. **Whole-tree proof once, on `a2`.** C5's point 4 regenerates the same tree, so let one run serve both. Require: against `S/a1/vpr` only the listed files differ, maps included; `unname.py` restores the base; self-test, `between.py` and refusals as for `a1`.
2. **Silicon on every changed file, both modes.** Results carry over only where the `.vpr` and its `.map` are byte-identical.
3. **The 31 new tests are not in `S/a1/vpr`** (all 31 absent). Generate them on `a1` and `a2` and compare, or run them again.
4. **Let `eb3-full` finish; do not restart it.** Commit when each row is exit 0 or belongs to a changed file that passes on `a2`.
5. **The Opus re-read, 30 minutes, blocks the commit.** Its questions: does the exception equal `older_text` as `own_param` reaches it, and do both `reads`-cell paths, named and written out, pass the base's amount?
6. **Part B and the lint stand on `a1`.** `part-b.patch` and `b2` move onto `a2`, and Commit 2's regeneration must then equal `a2`'s. Run the lint again over the changed files before 1L.

**The alternative,** the whole capped run again on `a2`: it adds nothing where the bytes are equal.

## 3. Anything read wrongly about the two tests?
Soundness: fails closed. **Answer: three points.**
- **"The total of a held group (0075 item 9's dividend)"** is the misreading above. The local comes from item 10 (i); the behaviour the tests pin comes from item 9's S16 amendment.
- **"Each row at the return passes alone"** holds for the alias test only (log 579: the internal check and nothing else). The predicate test (log 296) prints a `permission` error at line 39 and the internal check beside it. That error is the row "returns without the permission to read `*p`", not the group's give-back row that its header pins. On `a2` check the message as well as the line.
- **The headers name this failure:** "the own amount ends in the internal check, exit 3". With one atom on the place, item 3's cap equals the own amount where the blocks are one, so S16 had already measured this result.

## Checked
In the sources: both logs; the base and `a1` Viper of all four `_keep` tests; `literal_lend_cap`, `own_live_perm`, `older_text`, `own_param`, `lend_caps` and `capped`; 0075 items 9 and 10 with their amendments; record 0086; the plan's stops (133 to 136); the run's table and command list; a text scan of all capped sites in `S/a1/vpr`.
From the brief, unverified: that the base gives the one `permission` error on both tests, and that the entries' programs have no such site. I ran no verifier: the two sibling failures and the loss beside a literal are read from the text, not measured.

## Needs
- Rows 645 and 655 of `eb3-full`. Moving them to the front settles the narrow side at once.
- Probe 1 on the base, `a1` and the new binary, which settles the wide side.
