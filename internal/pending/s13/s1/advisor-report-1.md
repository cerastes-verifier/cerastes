# Advisor report 1 (S13 session 1, Commit R; Opus, 2026-12-24; read only, nothing run)

**Verdict: proceed after the changes.** Five questions settled, none is the owner's. No wrong program that verifies was found. One hole the brief does not name (finding 1) falsifies the draft's
"still fails at a row in source terms". It fails closed, but it is the class that (C1) and (C2) were made for. Finding 1 must be in the text before it is filed; 2 to 5 are text corrections for the same edit; 6 is for Commit 2.

## Questions

**Q1. Fails closed. Settled: (a); a row against the ancestors is redundant. But (C2) must also cover PAYLOADS (finding 1).**
- *Why (b) adds nothing.* Take the first nested fold, if any, that folds a node `z` still open above it. Its rows need `Q(w)` at `write` for `z`'s link `w` on that path. `w` is itself open above, and its guard found
  `perm(Q(w)) < write`. Only a fold of `w` could have changed that, and it would be an earlier such fold: contradiction. (If `z` links to itself, `w` is `z`.) No heap write stands between. So no open ancestor's cells are consumed, and the later guards, held, sibling and payload rows read held cells.
- *The other cases hold:* two parents (C1); a node-typed site (C2); a second instance reachable from the first (a variable: its token row fails; a leaf: its cell is in a site, C2). At a loop the draft is right: `check.cpp` 13277 to 13284 refuses any atom in such an invariant.
  A landing has the same rows: `fold_on_demand` has three callers (`lower.cpp` 11103, 11209, 35524), and 0038 item 7a only moves what `instance_returns` builds.
- *Agrees with the caller:* yes on (a) against (b); it missed payloads.

**Q2. No unsound measure. Settled: none; but the premise is wrong.** Silicon's plugin adds nested facts at an `unfold` only, never at a `fold` (silver, `NestedPredicates.scala` 34 to 37; the relation is transitive and irreflexive,
`predicate_instance_nested.vpr`). So item 17 adds no fact at all: its folds can only lose one (D5, `termination`, fail closed). Item 18's inserted `unfold`s do add facts, the same ones a local's `unfold` adds today, true of finite instances. **Move the question from Audit F to Audit U.**

**Q3. No soundness content. Settled: yes,** for the lint, texts and maps too: `d` chooses only how many guarded folds are tried, and each has its rows and Viper's own `fold` behind it. The lint does not check `d`; a `d` too low reports what it reports today. The `<d>` of the held row's text must be the capped depth, as drafted.

**Q4. Fails closed. Settled: (a), as drafted, with two probes.** An `unfold` only exchanges a held instance, and on every path where the statement reads the unset link its own value row fails.
- *The alternative (b) as the brief states it is wrong:* the flag cell has its own permission (`flag_perm`, `lower.cpp` 3924). In item 17 the block rows assert it first (9767); before item 18's `if` no row stands, and `perm(Vi) > none` speaks of the value cell only. (b) would need `perm(<Di's cell>) > none` too.
- *Probes for Part V's tests:* (i) must-fail: an unset link beside **two** other held lists (one is the easy case); one error, `uninitialized`. (ii) must-verify: `if (have && n->next->value > 0)`, the link unset when `have` is false, another held list handed over afterwards. If (ii) fails, take (b) with both conjuncts.
- *Agrees with the caller:* yes.

**Q5. No soundness content. Settled: one sentence is wrong and two forms are missing.** Item 18 says "a call whose contract holds one has item 11's local". That is true of ONE link only. `height(t->left->right)`, `tree_dispose(t->left->left)` and `n->next->next = node_new(v)` stay refused
(0073 item 11; pins `own_tree_reject_callarg_deep.c`, `own_tree_reject_store_target_deep.c`). A balanced tree's code meets the first at once. Findings 3 and 4.

## Findings, with the sentences to change

1. **Blocking (text, and Commit 1's code): a payload handed over by a block site beside the list.** Contract `cerastes_owns_block(s) && cerastes_owns_block(r)`, `r` a `struct record *` (admitted: `check.cpp` 5276 to 5285). The caller has two nodes open and passes `r == s->head->next->rec`.
   The nested fold consumes `r`'s token, liveness and cells; the separation rows compare only the NODE with the sites. Today: `permission` at the held row. With the draft [inferred]: at a call `lifetime`, "uses `r` after the object ... may have ended" (`ptr_use`, 7600), a false text;
   at a return no row is left, and Silicon's own postcondition check fails: exit 3. In (C2), after "...a cell that is no longer held.", add:
   > **(C2, payloads)** In a nested block, right behind the rows of a payload `m` of `V` and before `V`'s `fold`, the same row stands for the payload against the same sites: `assert (V != null) ==> ((V->m != null) ==> (block_of(V->m) != block_of(q)))`, `permission`: a block that the clause list also hands over by a block site would be folded away with the node. The root keeps the rows of item 8: a payload of the root node that is also a block site is a listed limit.

   Tests: a must-fail twin at a call and one at a return; a must-verify that hands over a fresh record beside the list.
   **The root has this hole today** (at depth 1; not S13's doing). Probe it (Needs). If the return is an exit 3, the row may stand at the root too, only against sites of the payload's pointee type, and only if the regeneration shows no existing program changed (else the plan's stop rule); list it as a deviation. Otherwise: a line in `internal/notes/m8.md`.
2. **Should fix: "Why it is sound", item 17.** Replace its last sentence by:
   > No node is folded while it is open above: the first such fold would need the instance of its own link on that path, a node also open above, whose guard found it not held. So a cycle ends at a held row at every depth, and no guard or row reads a cell that a nested fold consumed. A `fold` gives Silicon's termination plugin no nested fact (only an `unfold` does), so this item gives a measure no new fact.
3. **Should fix: item 18, "Which statements".** Replace the last parenthesis by: "(`free(t->left)`; for a call whose contract holds one, item 11's local serves an argument of one link, `v->m` or `s->m`; a longer chain there stays refused)".
4. **Should fix: "Not built".** Add: "a chain of two or more links as the argument of a call whose contract holds an instance (`tree_dispose(t->left->left)`), and such a call's result stored through one (`t->left->left = f(...)`): refused as before, item 11".
5. **Note: headers and pointers.** Item 17 also amends item 15 (its texts): say so, and give item 15 a pointer in `pointers.py`. In the pointer for 0071's "Listed limits", "the read through a chain of links, the `switch`'s condition outside a loop" is too narrow: write "a dereference through a chain of links, the `switch`'s condition (in a loop only over what its invariant holds)".
6. **Note, for Commit 2's proof (not the record's text).** The plan's §1 says Part V changes existing programs "by the inserted `if` blocks alone". But item 17 counts chain prefixes from Commit 2, so `d` can rise there and nested blocks and the held row's text change too (`own_list_strict_owner_direct.c`: one for its `malloc` into `s->head`, one for the prefix, `d` = 2). Put this in T-V's expected list, so that it is not read as a stop.

## Checked
Draft, `pointers.py`, the plan's §1, §2, §3, §7; 0071 items 1 to 14 and its limits; 0073 items 1 to 16, "Not built", "Listed limits"; 0076 item 20; 0038 item 7a; the spikes, the cold read, `site_deep.c`, `levels_shared.c`; `lower.cpp` `fold_on_demand`, `payload_rows`, `block_rows`, `separation_rows`, the three callers, `ptr_use`, the call's order;
`check.cpp` `instance_rules` and the loop rule; the plugin's source. The bound of 15 blocks is right (8; 1+2+4+8; 1+3+9), and so are "the empty instance at the root only" and the sites of (C2). A search of the payload tests and examples found no contract with two plain block sites on one line, so finding 1 has no test today.
**Unverified:** every Silicon outcome in finding 1 is a reading; that the front end's reader accepts finding 1's contract was read from its refusals only; the planning's 85 runs and times are taken from `spikes.md`.

## Needs
Two short runs on today's binary (test-mutator's share): finding 1 at the ROOT (`h = s->entries; r = h->rec;`), once as `take(s, r)` and once as `return r` under `ensures` with both blocks. They decide the root half only; the record does not wait for them.
