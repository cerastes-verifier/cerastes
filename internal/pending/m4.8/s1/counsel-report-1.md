**Proceed after the changes** (B1, B2: one set member with its test, and the text of the 0067 amendment. No lane restart). 3 questions answered, 1 matter sent back to you (N1).

## Before the commit
- **B1 (blocking, small): `amount-raised` strengthens its row but still covers its group.** `acc(x.f, a)` to `write` asks for more; an `acc` cannot stand in a guard or under `!`, so there is no weakening case. The plan (l. 425-426) and your amendment both say only a dropped or weakened row covers, yet `STRENGTHENING` (viper_mutate.py l. 146, Commit 3 state) leaves it out: 2,533 mutants, and 8 of the 9 in sample.json are kills, so most of its survivors would be hidden. Fix: add it to `STRENGTHENING`, to the class loop of `test_the_kill_of_a_stronger_row_covers_no_group`, to the "A STRONGER ROW" docstring and to the amendment. The lane's frozen copy must stay as it is (its run.py splits the phases by this set); `amount-raised` simply stays in phase 1, and `--owed` reads the new set.
  The freeze, walk and chain classes may keep their kills: they model a misplaced or repeated statement and have their own records (0078; 0077 item 13; 0073 item 19). The amendment should name that exception.
- **B2 (blocking, text of the record):** "goes on failing (432 of 464 came back unchanged)" comes from the first, shortest tests. The uniform sample (sample.json; `guard-widened` is the earlier name) gives 41 of 65 valid: guard-true 21 of 33, bound 20 of 32. Give both numbers or the sample's, and say "often", not "goes on failing". The reason that stands is the direction of the change, not the rate.
  Add one sentence: for a row under `!` or a guard the tool still generates NO weakened bound (s9.md, "three gaps", (1)). The commit renames that gap; it does not close it.

## Questions
1. **Classification: right for the bounds; no soundness content (test evidence only).** I wrote a separate parser and compared it with `polarity()` on every `<`/`<=` of the check rows in S/base/vpr (19,893 files, 34,870 row shapes): 79,873 agree on stronger, 44,941 on weaker, 25,305 on unknown. No strengthening is filed as a weakening. The 2 differences (`exists`) are filed as unknown, the safe side. My parser does not read the 208 `forperm` shapes; the tool files every `<`/`<=` in them as unknown, also the safe side.
   `requires`/`invariant`/`ensures`: the class is about the row's text, and that is the right reading. A weaker clause can be killed by a `new` error on the side that assumes it; the suite would still notice that weakening, so the cover is honest.
   **Should fix before the reading, not the commit:** the group key is (class, keyword, shape), so the first `<` and the first `<=` of one row share a group. A kill of `0 <= k` then hides a survivor of `k < n`. At most 2,571 row shapes are concerned (more than one `bound-widened` mutant; some are the two variants of one `<=`). `desc` is in the results, so key the bound classes by the changed comparison too; nothing is run again.
2. **Other behaviour: nothing harmful.** The patch applies to HEAD (094257e544), touches the two script files only, gives the lane's tool byte for byte, and has no `expect:` line or golden. count.json: 0 cases differ from the old tool but for the names. Beyond the author's list:
   - `--classes bound-widened` now selects only the weak ones, and `--max-per-class` samples three classes instead of one. No script in `scripts/` passes either to this tool.
   - The path fix normalizes the map's side only; an `expect:` line spelled with `../` would give "base differs" (fails closed).
   - The total is 173,794 now, not 173,790 (4 mutants in the 2 header tests): use it in the status.
3. **Order: settled, last is right.** Phase 2's kills cover nothing by definition. Two conditions:
   - It is an order, not a cut. 2212 says the whole corpus: if phase 2 or tests/long is unfinished at the close, list it as not measured.
   - **Should fix before the reading:** a group of a strengthening class with one survivor can now never be covered, by any twin, and 2212's list of reasons has none for it, so by the letter each blocks the close. Proposal inside 2212 ("a kill elsewhere in the corpus"): print these groups in their own section, each explained only by a kill of a dropped or weakened mutant of the same (keyword, shape); without one it stays unexplained. That fails closed.

## Sent back to you
- **N1: the off-by-one of the overflow rows is not tested by this run.** 38,894 mutants tighten a bound under `!` or a guard, mostly `!(a < MIN || MAX < a)`; none loosens one (`MAX < (a - 1)` lets MAX + 1 through). A twin that overflows by a lot kills the drop and misses this. A class that lowers the right operand where the polarity is -1 would give the evidence 2212 wants, and is worth more than phase 2's `bound-strengthened`. It adds to the plan's tool change, so it is your decision and a listed deviation; phase 2 has not started, so there is room. Default without it: the limit stated in 0067 (B2) and in the survivors' table, as owed.

## Notes
- `--owed` drops `invalid` mutants, time-outs too: a row whose only mutants timed out appears nowhere. The reading must take `not_measured.txt` in as unexplained.
- Commit with `git apply --cached` as the author says: the tree's two files also hold Commit 2's note changes. After B1, renew both patches and check that they still give the tree's files. No Claude trailer on the commit.

## Checked
Read: the patch, the 0067 diff, plan §6 and 2212, the state log, the author's report, run.py, sample.json, count.json, test_c3.log (137 OK). Ran: my parser comparison and a class count over the kept Viper, in the scratchpad; no Silicon, no tests.
Unverified: 432 of 464 (only in your state log), and the lane's state on clang4.

## Needs
After B1: `python3 scripts/test_viper_mutate.py` at the Commit 3 state (your run).
