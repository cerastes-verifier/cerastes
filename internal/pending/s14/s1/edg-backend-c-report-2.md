# edg-backend-c report 2 (S14 s1): undepth.py (question 1420), Part C end to end, the depth sentence; 2026-12-25 01:5xZ

Outcome: all three done. $W/src and internal/ untouched by me. `S` = `build/s14/s1`. [R] = read or run by me.

## 1. `S/tools/undepth.py <deeper> <new>` (two files or two regeneration directories) [R]
- What it accepts, only in a method with a kept walk (`w_p_N :=`): every fold on demand (the back edge's, a jump's, a give-back's, an ordinary one) and every step of the deeper file cut to the depth the new file has for that predicate in that method; item 17's
  nested blocks known by their whole head over the link (`unnest.nested_head`), held/liveness rows put back behind the empty folds; the map texts that name a depth (held advice "one node back"/"<d> nodes back here", "open nodes back on demand",
  "folding it back needs"). Then both files and maps must be identical. Reported: two depths for one predicate in one method (a block gone at one place only), a risen depth, any change in a method without a walk, anything else.
- Real pair on the 11 planning programs: k1 (frozen) against il-analyst-v-c's build of 20:53 (`vir.cpp` change, taken from his side tree): **11 explained**: depths 2->1 (8 programs), 3->1 (a3_tree), 3->2 (c2_headread), 4->2 (c4_two_walks).
- `S/tools/undepth_test.py`: every line of each walk method dropped (2524) and altered (2219), every map row's text and category altered (1958 each), one nested block dropped at one place (14), with the row behind it (14), the sides swapped, a
  method without a walk, the deeper file as new: **all reported, 0 failures**.
- Limit: a depth that is lower than it should be **at every place alike** is accepted (the text does not say `d`); il-analyst-v-c's runs and the twins are the check of the number.
- **Not run: the whole corpus.** His regeneration does not exist yet. When it does: `python3 S/tools/undepth.py S/il-analyst-l-c/regen-k1 <his regen>` (that regen-k1 is k1's, 16088 files), and `S/base/st`-style self-test trees the same way.

## 2. Part C's forms end to end (frozen c1, one at a time, memrun) [R] (`S/edg-backend-c/partc/`)
- Refused forms (`other_node`, `no_walk`, `call_in_walk`, `do_walk`, `goto_after`): exit 2 with today's text, both modes.
- Accepted `plain`, `search`, `for_step`: verified, both modes, as written (5 to 8 s).
- Accepted `chain`, `last`, `nested`: **as written `permission` at the return** (`nested` also `invariant-entry`: the probe's own `r <= k` with no `0 <= k`). With the contract `h != NULL && (h == NULL || cerastes_owns_block(h))` (and `0 <= k`) all three verify,
  both modes (6 to 10 s). `unwand.py` on c1 not repeated (il-analyst-l-c: identical to k1).

### For you: a limit that no record lists
A kept walk under the contract spelled `h != NULL && cerastes_owns_block(h)` ends `permission` "returns without owning the whole allocation `h` points to": that spelling is a block site (the node's cells and the list behind it), and the give-back returns
the folded list. No Part C form is needed (`plain_block.c`). Fail-closed. **`CERASTES_UNFOLD(cerastes_owns_block(h));` behind the loop mends it** (`plain_block_unfold.c`: verified). The test-mutator's drafts write the list spelling. Your call: a listed limit and
a pin (M8), or a sentence on the Part D page.

## 3. `S/edg-backend-c/encoding-depth.patch` [R: `git apply --check` on HEAD; stacks with encoding-partk, -partc-on-partk and encoding-keeps]
One sentence pair in "The depth" bullet of record 0073 item 17's section. Read against il-analyst-v-c's side-tree change (the cursor added to `freeing.back()` when `kept_walk` names the loop); his report is not in yet.
Question 1420 also asks for text in records 0073 and 0077 (counsel's condition 3): not mine.

## Counsel
None. Processes: none left.
