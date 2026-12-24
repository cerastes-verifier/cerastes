# il-analyst-b report 1 (S13 session 1): Part V in the VIR and the lowering

**Outcome: built, and the proof holds. No stop.** Against f1, exactly T-V's four programs change (8 files), by the `if` blocks alone; rejections identical; self-test 0 problems; the 10 new lowering cases and both Part V flips pass in Silicon (C23). [R]
Deliverable: `S/il-analyst-b/part-v-vir.patch` (against refs/tmp/s13-s1-f1; `git -C W apply --check` passes on W's present tree). Apply WITH `S/edg-backend-b/part-v.patch` (the corrected reader; not in my patch).

## What is in the patch [R] (`format.sh --check`: 159 files conform)
- `vir.h`/`vir.cpp`: `LinkChain`, `link_chain(expr, out)`: THE one definition of a chain (`Deref(MemberAddr(q, m))`, `q` a Local or a chain; first step a node link, or from a holder an owning, not `ref_to_uninit`, member whose pointee is a node; later steps links). `open_nodes` adds one per distinct (root, member path) of the INSERTED unfolds.
- `check.cpp`: the inserted-`unfold` rule takes a chain (message now ends "... or a chain of links (record 0071 item 6, record 0073 item 18)"); `instance_argument` reads the chain for inserted ones only (`chain_instances_`), the unmarked rule applies to the root; backstop: a holder chain at `loop_depth_ > 0`.
- `lower.cpp`: `member_cell`; `inserted_unfold` with item 18's guard (variable form byte for byte as before). No row, no flag conjunct.
- `selftest_cases100.inc`: 10 lowering cases (`s13v_*`: 1, 2, 3 links, same chain counted once, null link, holder, holder null head, tree's second link, mutual pair, switch) and 8 rejections (written unfold over a chain, address-taken root, owning root, non-link member, global, holder in holder, holder chain in a loop, lowering's backstop); `selftest.cpp` calls `define_s13v_cases`; `check.sh` floors 5232 / 1605.

## How far the checker's loop backstop sees
It refuses a chain from a HOLDER in a `while`/`for`/`do` (not `do {} while (0)`). It does NOT see the `switch` rule (only over what the innermost loop holds) nor anything about a node-rooted chain in a loop: an inserted unfold does not say which statement it stands for. It also does not require the root's own unfold before a chain's. These are the reader's alone; none has soundness content (the block is guarded).

## Proof [R] (final sources; binaries frozen in il-analyst-b/bin)
- Regeneration: 15632/15632, missing 0 (il-analyst-b/vpr, regen.log).
- `unnest.py --item18 f1/vpr il-analyst-b/vpr`: rc 0; compared 15632; "changed by item 18: 8 files of 4 programs": own_list_limit_load_deref, own_list_limit_switch, own_list_strict_owner_direct, its _leak twin. only in base 0, only in new 0, NOT item 18: 0.
  Printed per method: load_deref -1 unfold, switch -1 (a variable's before the `switch`), strict_owner and _leak -2 each. (unnest-item18.log)
- `unnest.py --both base/vpr il-analyst-b/vpr`: 182 files of 91 programs; the 6 "NOT items 17 and 18" are the three doc examples whose SOURCE Part F edited (owning_list, lists_owning_second, trees_folders; same 6 as f1's own log); only in base 16 / new 114 are moved and new tests. (unnest-both.log)
- `rejections.py`: byte identical to f1/rejections.txt (8330 lines, 5880 runs).
- VIR self-test: 5232 lowering, 1605 rejections, 0 problems. The `s13v_*.vpr` in Silicon: 10 PASS (st-silicon.txt). I did not run the other 5222 (the regeneration and unnest do not cover them; edg-backend-b read them identical on an earlier state).
- No `d` rises in the four programs: `s->head = malloc(..)` is a store into a holder's leaf, not into a node's link, so (iv) does not count it and d stays 1. The advisor's note 6 and the briefing expected d = 2 for own_list_strict_owner_direct.

## Silicon, C23, this workstation, one at a time through memrun [R] (runs1/summary; reader before the c_text fix, which changes map text only)
verified: free_link, loaded_read, loaded_three, loaded_tree (130 s at load ~80), loaded_write, loop_peek, loop_switch, the flips own_list_limit_load_deref and own_list_limit_switch, own_via_unset_link_guarded.
failing as expected: loaded_drop `leak` L12; loaded_read_null `null-dereference` L9; loop_peek_skip `leak` L17.
Extra probes (runs2): a `switch` through a link inside a loop that holds the list: verified; a chain in a `for` initialization: passes the read (its one error is my program's `int` overflow).
Not run by me: C++20 in Silicon; the other V drafts in Silicon (all of them reach Silicon or their expected refusal in both modes under the no-Silicon hook: no internal error).

## The unset link (advisor Q4)
- `own_via_unset_link_beside_lists.c`: THREE errors at L23, not the pre-registered one: `null-dereference` "dereferences `n->next`, which may be null", `permission` "reads `(n->next)->value` without owning it ...", `uninitialized` "`n->next` may be read here before it is given a value". The f1 binary (no Part V) prints the same three: the chain's `unfold` changes nothing here; Silicon reports every failing row of the read.
- `own_via_unset_link_guarded.c`: verified. So (a) stands: no flag cell in the guard.

## For the orchestrator
1. test-mutator: the beside_lists twin's `expect:` needs its three errors (a new test's own line, question 160; status entry).
2. Commit 2 needs the lint: W's present `lint_viper.py` refuses every item-18 block (40 problems over the 10 `s13v_*.vpr`), as expected before lint-owner's change.
3. `part-v-rows.md` is refreshed for the corrected reader (map text `s->head->next`).
No process of mine is running. Side tree `il-analyst-b/v-wt` kept.
