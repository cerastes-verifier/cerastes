# S13 Deeper automatic folds: cerastes closes every node a function opened, and opens a node reached through a link (one session, two if the audits run over): plan

Planned 2026-12-24 on `main` (`6064d2edf2`), approved by the owner the same day.

## Context

**Why.** A list or tree owned through `owning` members is opened and closed by cerastes itself (records 0071, 0073): an
`unfold` before a statement that dereferences a node variable, a `fold` on demand where the list is handed over. The fold
goes **one node deep**. A function that has two nodes open, as a rotation, a swap, or a look at the second node has,
must write `CERASTES_FOLD(cerastes_owns_block(m))` or it is refused. And a node is opened only through a variable:
`s->head->value` and `n->next->value = 3` are `permission` errors until the user goes through a local. Both refuse correct
programs that C programmers write every day. The owner gave this its own row on 2026-12-08 (after Klose and Müller's
recursive fold rule, `internal/notes/references.md` §8).

**What a user gets.** The two rotations of a balanced tree, a swap of the first two nodes, a node made around another node
(`folder_wrap`), and reads and writes through links, with nothing written but the contracts.

**The owner's answers at this planning (2026-12-24, the question dialog; logged from 1200):**
- **1200** Scope: the recursive fold **and** the opening through a loaded node. Predicates a user defines (`nodes(n)`,
  `stack(s)`) keep their written folds: not in this row.
- **1201** Spikes during planning: allowed (4 runs at a time here; the old computer too).
- **1202** Audits: Opus at `xhigh` for every round and for the advisor (Fable's limit is reached until 2026-12-28, 03:00 New
  York); then **one Fable read of the whole diff**, before M4.8, in whichever session is then running.
- **1203** The flips of §1 are approved: "Approve all nine", and a tenth with the condition of a `switch` ("Yes, include it"; it lifts one case of Q-3).

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content):
- **1204** A **written** `CERASTES_FOLD` stays one node deep: it closes exactly the node it names.
- **1205** The depth is computed per function (how many nodes it can have open), not a constant: every function that opens
  at most one node keeps its Viper byte for byte.
- **1206** The nested rows spell the link as an expression; a local that holds the deeper node was tried and gives no
  speed (§2, spikes).
- **1207** In a loop, a chain that starts at a holder (`s->head->value`, `s` a stack) is not opened; one that starts at a node variable is. And
  **`switch (n->value)` inside a loop opens `n` only where the loop's own invariant holds `n`'s list**: anywhere else the inserted `unfold` would turn a
  loop that is accepted today into a refused one (`programs/loop_switch.c` verifies today; the same loop with an `if` is refused).

**What the spikes showed** (2026-12-24; Viper of the frozen base at `6064d2ed`, rewritten by a script exactly as §2 says, run
in the pinned Silicon with `--exhaleMode=2`; C23; `internal/pending/s13/planning/spikes.md`):
- Of the 563 programs that hold a fold on demand, **85 change** under item 17's depth; the other 478 stay byte for byte. All 85 were run:
  34 verify as before, 43 fail at exactly their category and line, **8 flip to `verified`** (§1). No positive broke. (After the cold read's fixes
  the 57 of them whose text changed were run again, with the same result.)
- **Time:** 21 pairs on one machine: 825 s against 799 s (1.03 times); tree programs run as pairs here: 1.03 to 1.09 times.
- Programs written as a user would, with no fold: both rotations, the swap, three nodes open, reads and writes through one, two and three links, `free` of a
  leaf's link, a consuming loop that reads `n->next->value`, two nodes from a constructor linked and returned (opener (iii)):
  all verify; the seven wrong twins each fail at the row that names the mistake. The double
  rotation takes 80 s (45 s with written folds).

**The cold read** (Opus, 2026-12-24; every point was checked, the blocking ones by runs) found no wrong program that verifies and no hidden leak. It found two wrong
programs that the first draft's rule ended in Silicon's own failure (exit 3) where today's error is `permission`; §2 item 17's two sentences marked **(C1)** and **(C2)** are the
fixes, and both programs now fail at a row in source terms (`programs/site_deep.c`, `levels_shared.c`).

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13 && claude --agent orchestrator
  --model opus --effort xhigh`, first message `S13, session 1, from Step 0 (.claude/plans/s13-deeper-folds.md)`.
- **Worktree** `.claude/worktrees/s13`, branch `s13`, made by the planning from its commit on `main`; no submodules and no build
  yet: `git -C <worktree> submodule update --init --reference` against the main checkout's modules, then
  `scripts/bootstrap.sh --build-only`. Session directory `S = build/s13/s1`; builds under `flock build/s13/build.lock`. Kept
  reports go to `internal/pending/s13/s1/`.
- **M4.7 is live** (sessions 7 and 8, `.claude/worktrees/m4.7`): nothing of its worktree, branch, lane, slice or containers is
  touched. **Never `cd` into a worktree or `.claude/worktrees`**: `git -C`, absolute paths, `git show <branch>:<path>`. The tools in
  `internal/pending/m4.7/s6/tools/` (`baseline.sh`, `mkwt.sh`, `sidecut.sh`, `land.sh`, `prove.sh`, `rejtexts.py`, `rowdiff.py`,
  `static-stages.sh`, `memrun`, `watchdog-m47.sh`) name M4.7's worktree: edg-backend copies what is used to `S/tools/` with this
  worktree's paths and the slice `cerastes-s13.slice` before anything runs.
- **Machines.** This workstation: at most **6** verifier runs while M4.7's orchestrator is live, never more than 20 minus
  `pgrep -c java`, each through `memrun`. **The old computer** (`mborland@192.168.1.167`; lane `~/cerastes-lanes/s13`, never `base`):
  the targeted test runs of development, 10 at once at most; `uptime; free -g; pgrep -c java; docker ps` first, a memory limit of 24 GB,
  the boot ID before and after. **clang4:** the full check only (§6).
- **Where the two sessions meet:** `src/vir/lower.cpp`, `src/vir/vir.cpp`, `src/vir/check.cpp`, `src/backend/encode.cpp`,
  `scripts/lint_viper.py`, `annotations.adoc`, `memory.adoc`: other functions and other paragraphs. New files avoid its names:
  `src/viper/selftest_cases100.inc`; tests `own_deep_*`, `own_via_*`. **If `m4.7` reaches `main` before our full check:** merge `main`
  (never a rebase), build, regenerate, repeat §3's proofs, then check once. If not, our check runs on `s13` alone and M4.7 merges
  `main` at its next start, as its plan says; `VIR_CASES_MIN` and `VIR_REJECTIONS_MIN` are then the sum of both sides' additions.
- **Read at start:** this plan; `internal/handoff.md` (§4 binds); record 0071 items 6 to 9, 12, 14 and "Listed limits"; record 0073
  items 6 to 11, 13, 14, 16 and "Not built". To the briefings only: `internal/pending/s13/planning/spikes.md` with its programs and
  `tools/`; `internal/encoding.md`, "Lists owned through fields" (Parts B and C); `tests/README.md` on headers and twins.
- **Advisor checkpoints** (the `advisor` agent, `model: opus` until the reset): before Commit R; a spike or proof outside its table;
  before the close.

## 1. Scope, with each form's consumer

| Part | Form | Consumer |
|---|---|---|
| F | the fold on demand closes every node below the one handed over, at a call, a `return`, a loop's entry and its back edge | the owner's row (2026-12-08); the 4 doc examples and about 10 tests that write a fold today |
| V | a statement that reads, writes or passes through a chain of links (`s->head->value`, `n->next->value = v`, `t->left->right->value`, `free(t->left)`) opens each node on the way; the condition of a `switch` opens nodes as an `if`'s does | the owner, 1200 and 1203 |
| D | the pages, the tutorial's two passages, record 0073 "As built", the row's close | invariant 8; record 0049 item 4 |

**Flips** (answer 1203; an `expect:` line outside this list that would change is a stop for the owner). `N` =
`tests/memory/negative`.
- **Part F, eight, `error permission` becomes `verified`** (each ran `verified` in the spike): `N/own_list_fold_two_deep_missing.c`,
  `N/own_list_fold_two_deep_call_missing.c`, `N/own_list_loop_entry_two_deep_missing.c`, `N/own_list_loop_backedge_two_deep_missing.c`,
  `N/own_list_create_chain_open.c`, `N/own_tree_fold_deep_missing.c`, `N/own_nodes_folder_wrap_no_fold.c`, and the doc example
  `doc/modules/ROOT/examples/tutorial/lists_owning_second_no_fold_error.c` (deleted: `lists_owning_second.c` becomes this program).
- **Part V, two, the same change:** `N/own_list_limit_load_deref.c` (L22, `s->head->value`) and `N/own_list_limit_switch.c` (L31, `switch (n->value)`).

Each flipped file keeps its program; its header says `verified`, it moves from `negative/` to `tests/memory/` (its `twin:` line and the
twin's follow), and the rule it pinned gets a new must-fail twin (§3, tests). A new test's own `expect:` line may be corrected after its
first run (question 160), each listed in the status entry.

**Existing programs whose Viper changes, by rule** (any other is a stop): Part F: the programs with a function that has two or more
openers (§2 item 17), by the inserted blocks, the place of the links' rows behind them, and §2's texts in the maps. Part V: the programs with a chain in a statement
(found by the planning: `own_list_strict_owner_direct.c`, its `_leak` twin, and the flip above), by the inserted `if` blocks alone. A
script removes the inserted blocks and must give the base text byte for byte (`S/tools/unnest.py`, §3).

**Not built** (each keeps today's outcome, pinned; home M8 unless said):
- folds or unfolds inserted for a user's predicate (answer 1200; `internal/notes/m8.md`);
- a chain that starts at a holder inside a loop; at a global; through a holder in a holder (`a->s->head->value`); through a cast, a
  conditional or a comma expression; `&n->next->value`; a chain in a loop's condition or step (refused as today when it starts at a node
  variable); a node variable assigned in the statement that dereferences it (record 0071, "Listed limits"); a `switch` in a loop beyond
  item 18's; a chain read in an argument beside a list (`stack_push(s, s->head->value)`: record 0076 item 20 refuses a read through an `owning` member there); a link passed to a function that takes the node by its block site
  as a non-null pointer (`node_free(t->left)`: the `unfold` would stand before item 11's local);
- a contract or an invariant that reads inside a list (`s->head->value` in a `requires`);
- a hand-over deeper than the cap of item 17; a written fold that goes deeper than its node (1204);
- `termination` after a write into a node that is folded back in a loop or before a recursive call (D5; `own_list_limit_loop_write_refold.c`,
  `own_tree_rec_limit_borrow_then_recurse.c`): a deeper fold can now reach that false alarm where `permission` stood before;
- walks that keep their structure (S14).

## 2. Rule text: record 0073, "Amended by S13" (filed as Commit R, before code; pointers in 0071 items 6 and 8 and "Listed limits")

**17. The fold on demand closes every open node below the one handed over** (amends items 8 and 14; 0071 item 8).
- **Openers.** `open_nodes(f)` counts the nodes a function can have open. For each pointer variable `v` to a node (a parameter's copy, a
  local, a local the reader made) that (i) an `unfold` statement of `f` names, inserted or written, or (ii) is a parameter on which
  `f`'s `requires` has a block site, or (iii) takes its value from a call whose `ensures` has a block site over the result: the number of
  its definitions (a parameter's entry, an initializer, an assignment), where a definition inside a loop whose body also calls `free(v)` counts
  nothing; at least 1. Plus one per (iv) store of a call's result into a link (`n->next = calloc(...)`), and one per distinct chain prefix of item 18
  (none before Commit 2). Counted over the whole body, with no flow analysis. **It has no soundness content:** too low, a hand-over
  reports what it reports today; too high, a guard is evaluated for nothing.
- **Depth.** `d` = `open_nodes(f)`, at least 1, at most 8 where every node predicate the hand-over can reach has one link, 4 where one
  has two, 3 where one has three, 2 where one has more (at most 15 blocks at a hand-over). With `d` = 1 the Viper is today's, byte for byte.
- **Viper.** In the fold on demand over `a` with depth `d` > 1, after the block's rows: for each link in member order the fold of its empty instance (item 8's) and right
  after it, with `V` the link's value and `D` its flag cell, the nested block
  ```
  if (((((a != null) && (perm(V) > none)) && D) && (V != null)) && (perm(Q(V)) < write)) {
    <per block site `q` of the clause list: assert (V != null) ==> (block_of(V) != block_of(q))>
    <item 8's rows and `fold acc(Q(V), write)`, over V, with depth d - 1>
  }
  ```
  **(C1) The rows of the links stand after all of these:** per link the held row and the liveness row, then the sibling rows, the payload rows and the `fold`, as item 8 has them. A
  nested fold of one link can consume the instance that another link needs (one closed node under two parents of different levels); a held row that stood before it would have passed.
  **(C2) The separation rows are repeated at every level:** a node reached two links below the list that is also handed over by a block site of the same clause list (`both(s, n)`, `n` the second node of
  `s`) would be folded away, and the next guard would read a cell that is no longer held.
  `D` is there because a link that was never given a value is one error at that line, not five (found by the spikes:
  `own_list_create_next_unset.c`, `own_nodes_folder_new_items_unset.c`, `own_tree_result_nonnull_right_unset.c`). A hand-over of the literal `NULL` gets no
  nested block.
- **No row's condition changes,** and with `d` = 1 no row's place. So a fold that was not justified still fails at a row in source terms, and Viper's own `fold` stands behind
  every row (`internal`). The order at a hand-over is unchanged: separation rows, every fold, the instances' rows, the leak rows at the end.
- **Texts.** A nested row reads as the root's does, over the longer path ("`f` returns without owning the whole allocation
  `s->head->next` points to"). The held row's advice stands only at the last level: "cerastes folds one node back" for `d` = 1 (today's
  text), "cerastes folds <d> nodes back here" for more, "write `CERASTES_FOLD` for the nodes beyond"; at the levels above it the row ends
  after "owns". The block rows of a call and of a loop say "one node back" too (`lower.cpp` 11106 to 11110, 35528): with `d` > 1 "cerastes folds one node back on demand" reads "cerastes folds
  the open nodes back on demand", and "folding one node back needs" reads "folding it back needs". A page that quotes such a message follows (`permission_payload_shared_error.c` is one).
- **A listed limit:** after a call that takes the list of `n` and gives it back, an open `m = n->next` is inside `n`'s list again, so a later `m->value` is `permission` at that read (today the call
  is refused); `n->next->value` or a new load mends it. Pinned.
- **Why it is sound.** A `fold` exchanges what the function holds for an instance of the same things; the guards decide only whether it is
  tried. Only nodes below the one handed over are folded, so a node that is not reachable from it stays open and is a leak where it was
  one. A cycle ends at a held row at every finite depth, since an instance has finite depth.

**18. A node reached through links is opened** (amends item 9; 0071 item 6).
- **A chain** is `r->m1`, `r->m1->m2`, ...: `r` a node variable (item 9's) and `m1` a link of its node, or `r` a holder variable (item 11's
  `holder_access_var`) and `m1` a link leaf of its structure; every later `m` a link of the node before it.
- **Which statements.** 0071 item 6's (an expression statement, a declaration, a `return`, a `check`, an `if`'s condition, a ghost
  statement) and, new, the condition of a `switch` (answer 1203: `switch (n->value)` opens `n` too), where the statement reads or writes through a chain (`chain->x`, `*chain`) or passes one to a parameter that carries an
  atom, of a function whose contract holds no instance (`free(t->left)`; a call whose contract holds one has item 11's local).
- **What is inserted**, before the statement: the root's own `unfold` when it is a node variable (today's), then one `Unfold` per prefix
  of the chain, shortest first, each prefix once per statement, flagged `inserted`, over the instance whose argument is the chain.
- **Viper**, no row, for the prefix with value `Vi`, cells read left to right so that no guard reads a cell that is not held:
  `if (r != null && perm(V1) > none && V1 != null && ... && perm(<first link cell of Vi>) == none && perm(Q(Vi)) >= write) { unfold
  acc(Q(Vi), write) }`. The rows of the statement are unchanged and report a null link, a missing node or an unset value as today.
- **Loops** (`do { } while (0)` is none: 0071 item 6). A chain that starts at a node variable is opened anywhere the variable itself is (its own `unfold` makes the loop a predicate loop
  today). A chain that starts at a holder is not opened inside a loop. The condition of a `switch` inside a loop opens a variable, or a chain that starts at it, only when the innermost loop's
  invariant holds the instance over that variable. So **no loop becomes a predicate loop by this item.** The reader has no state for "the loops around this statement and what they hold" (`cx_.loop_inst_vars`
  is cleared by an inner loop): edg-backend adds a stack.
- **Why it is sound:** as 0071 item 6: an `unfold` exchanges a held instance for its body.

**The lint** (record 0067; default deny; positive identification): `link_path`, a link of any depth over an identifier; the nested block of
item 17 in exactly its place (right behind the empty instance's fold of its link and before the held row of any link), its head built from the outer
argument, the link and the pointee's predicate, its body read by the rule of the fold on demand itself, recursively, at most 8 levels;
item 18's `if` built from its path, over a root that is a variable of the method, in a loop only over a root the innermost loop holds or
declares. `lint_predicates`' closing net refuses every line that names a predicate and is not classified, and its held-row patterns take an identifier only (5732 to 5734), so the recursive reader returns every nested
line. Two checks would go silent and are widened: the `fold.failed`/`internal` map entry of a fold (6653, one link only) and the `unfold`'s (5709, 7199, an identifier only). Over the literal `null` no nested block stands. Row
presence stays with `viper_mutate.py`, as in item 16.

| Table | Question | Expected; else |
|---|---|---|
| T-F (il-analyst, before Commit 1's code; 30 minutes) | which programs have `open_nodes` ≥ 2, from the frozen base's VIR | the planning's 85 C23 programs, plus those that (ii) to (iv) add; a positive among the additions is run in Silicon before its commit |
| T-V (edg-backend, before Commit 2's code; 30 minutes) | the VIR of each form of item 18 in C23 and C++20, and which loops `is_predicate_loop` names before and after | chains of `Deref(MemberAddr(...))`; no loop of the corpus, and not `programs/loop_switch.c`, becomes a predicate loop; else the advisor |

## 3. The session

**Step 0** (edg-backend): the worktree's build, `S/tools/`, the frozen base (its README last), the baseline (`regen_vpr.py`, the VIR
self-test's files, `rejections.py` with the raw texts), the watchdog. The orchestrator files **Commit R** meanwhile (§2's text, the pointers, the
advisor's word). test-mutator writes §3's tests as drafts from the record.

**Part F (Commit 1).**
- *il-analyst:* `open_nodes` (`src/vir/vir.cpp`, declared in `vir.h`; cached per function in lowering); `fold_on_demand` (`src/vir/lower.cpp`,
  the one function behind calls, returns, landings, loop entries and back edges) split into its rows over (`a`, text, depth) and the
  outer guard, the nested block by recursion, the clause list's block sites handed in by the callers, `link_cell` extended to give the flag cell; the texts (and the older cases that pin "folds one node back":
  `selftest_cases58.inc`, `59`, `60`). `selftest_cases100.inc`: the nested block
  for a list, a tree and a mutual pair, the cap, the texts, `d` = 1 unchanged.
- *lint-owner:* `link_path`, the recursive reader in `lint_list_blocks`, the readers that skip a fold on demand's block
  (`lint_list_loops`, `lint_null_fold_runs`, `lint_list_separation`, `lint_return_landings` with `landing_statement_problem`, which fixes indents and admits only empty folds inside), `lint_mutate.py` classes: a conjunct of the head
  dropped, the head over another link or another predicate, the block after a held row, a nested `fold` without its held rows, a nested block over a
  link of another node.
- *test-mutator:* the flips; positives `own_deep_*`: `rotate_right`, `rotate_left`, `swap_first_two`, three nodes deep, a chain of three built in
  `main`, two nodes from a function that returns them (opener (iii)), `folder_wrap`, a record payload two deep, each hand-over kind (call,
  `return`, entry, back edge, a `return` inside a loop); **the double rotation in `tests/long/`** (80 s alone). Must-fail twins, each failing at its own nested
  row: the second node's value unset (`uninitialized`), freed (`permission`), its link dangling, the lost third node (`leak`), a cycle of two, two
  links to one node at the second level (the sibling row), one node under two parents of different levels, in both member orders (C1: `levels_shared.c`), the second node handed over by a block site beside the list (C2:
  `site_deep.c`), a payload freed two deep.
  The planning's programs are in `internal/pending/s13/planning/programs/`.
- *Pages (the orchestrator):* `annotations.adoc` `#lists-fold-unfold`; `memory.adoc` `#owning-lists`, the bullet "It closes one node back"; `error-messages.adoc`,
  the hand-over bullets of `permission`; `tutorial/lists.adoc` from "cerastes closes one node back, not two", `tutorial/trees.adoc` before `folder_wrap`. Three
  examples lose their folds (`lists_owning_second.c`, `trees_folders.c`, `owning_list.c`); `fold_list.c` keeps its written pair as the example of
  the written form; the tutorial's error example becomes a second node whose value is never set.
- *Proofs:* `S/tools/unnest.py` over the regeneration (it removes the nested blocks and puts each link's rows back behind its empty fold; in the maps it undoes §2's two rewordings) gives the base text; the changed programs are T-F's list; the rejection corpus is
  identical in tag, line and text; the VIR self-test's changed cases are listed and read; every changed program and every flip run in Silicon at its `expect:` line
  in both modes (the old computer); §4's rule.
- **Audit F** (90 minutes, on the audit worktree's build): a wrong program that verifies through a nested fold (sharing across levels, cycles,
  a freed or foreign block, an unset cell, a node of another allocator, two hand-overs in one clause list, a site and a list in one `requires`); a leak that a
  deeper fold hides; a guard that reads a cell the state may not hold (a Silicon failure in place of the user's error); a loop's back edge and a landing; the
  number of errors a user sees for one cause. **Audit FL** (45 minutes): the lint admits nothing the encoder does not write.

**Part V (Commit 2).**
- *edg-backend:* `list_derefs` and `list_derefs_stmt` (`src/backend/encode.cpp`) learn the chain by positive identification, with `node_link_place` and
  `holder_link_place` as its first step; `inserted_unfolds` builds the prefixes; `loop_dereferences_list_node` unchanged; the holder rule in loops; `switch_statement` pushes the `unfold`s of its condition before the switch, as `if` does (`list_derefs` over the condition, `inserted_unfolds`).
- *il-analyst:* `check.cpp`'s two rules for an inserted `unfold` (8344 to 8361, and `instance_argument`, 4415 to 4429: a chain of links over a variable), `inserted_unfold` in `lower.cpp`, `open_nodes`' last term, self-test
  cases, the backstops for a malformed chain.
- *lint-owner:* item 18's `if`, the loop rule, two mutant classes.
- *test-mutator:* positives `own_via_*`: a read, a write, a compound assignment and `++`, a `check`, an `if` with `&&`, three links, a tree, `free` of a leaf's link, a
  consuming loop that looks at `n->next->value`, a `switch` on a node's member, through a link, and first in the body of a consuming loop, `loop_switch.c` unchanged; twins: a null link (`null-dereference`), a dropped rest (`leak`), an unset
  value, a chain through a freed node, the loop that skips a node. Pins for each form of "Not built" that has none.
- *Pages:* the bullet "It opens a node where the program dereferences it", the limits beside it.
- *Proofs:* as Part F, with `unnest.py` removing item 18's blocks; no program of the corpus newly refused.
- **Audit U** (60 minutes): a chain read before the statement that changes a link in the same statement; aliases of the opened node; which loops hold the new
  `unfold`; the interplay with item 11's locals and record 0076 item 20's.

**Part D (Commit 3):** the orchestrator reads the pages as a whole; record 0073 "As built (S13)"; `internal/encoding.md` (edg-backend, from the il-analyst's text too, with each commit);
`internal/notes/m8.md` (the lines this row lifts go, "Not built" comes in); `s14.md` gains one line (a `package` script's folds can use item 17).

**Split points:** after Commit 1 and after Commit 2. If the 10-hour point or a compaction comes before Part V, V is session 2 of this plan.

## 4. The time rule (fixed before the numbers)

An existing positive whose Viper changes may take at most 1.3 times its base time, both run alone on one machine, and at most 120 s. Over it:
the il-analyst measures which guard splits the path, and the cap of item 17 is lowered for trees before anything else is tried; still over: the advisor.
A new test over 120 s is made smaller or goes to `tests/long/`.

## 5. Ensemble

The orchestrator (Opus at `xhigh`): the record, the pages, every briefing at spawn, every commit, the state log `S/orchestrator-state.md`. The
soundness-auditor, `model: opus` on the Agent call (answer 1202), a fresh instance per round: F, FL, U, and re-reads scoped to a fix (30 minutes each).
Four Sonnet agents, one owner per file:
- **edg-backend:** the build, the baseline, `S/tools/` with `unnest.py`, T-V, `src/backend`, `internal/encoding.md`, the lanes on the old computer and the box, the full check.
- **il-analyst:** T-F, `src/vir/*`, `src/viper/selftest*` (the new `selftest_cases100.inc`), `check.sh`'s two case floors.
- **test-mutator:** `tests/`, the doc examples, the flips, the counts `scripts/test_run_tests.py` pins, `scripts/viper_mutate.py` and the mutation lane (its own `--vpr-dir`).
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/lint_mutate.py`, their tests, `scripts/testdata/`.

F's and V's encoder and lint work can overlap once Commit R is filed: V's reader (`encode.cpp`) does not wait for Commit 1, its landing does. Agents never call the advisor, write each
report to `S/<role>-report-<k>.md` too, hand back at most 40 lines, keep a state file, are replaced at about 350k tokens, stop every process they start, and brief themselves on "positive identification": a reader or a lint
rule names what it accepts. Shares of the 6 local runs: test-mutator 3, the auditor 1, the others 2 between them; of the old computer's 10: test-mutator 8, il-analyst 2. One `run_tests.py` runner per machine.

## 6. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline | Step 0; after a merge of `main` | recorded |
| T-F, T-V | §2 | their tables |
| §3's proofs (regeneration with `unnest.py`, rejection texts, self-test cases) | before Commits 1 and 2 | as written |
| every program whose Viper changed, both modes, both binaries | before Commits 1 and 2, the old computer | its `expect:` line; §4 |
| new and changed tests through `run_tests.py`, once each, timed | with their part, on a build no queued fix replaces | as written |
| `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` through `run_selftests.py` | before Commits 1 and 2 | pass |
| an auditor's probes | its time box and share | reported |
| `viper_mutate.py` on the new must-fail tests | after each commit, background lane | each nested row killed by a named test, or listed with its reason (item 16) |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc`; `static-stages.sh` | each commit with a page; before the box | clean |
| `CERASTES_LONG=1 scripts/check.sh` on clang4 (the handoff's §4 recipe, 24 jobs, a lane of our own) | once, after the last code change; never beside another session's full check | green |

No other run. A test lost to the 300 s limit in the full check is run alone before anything is concluded.

## 7. Questions, stop rules, acceptance, verification

Question numbers 1200 to 1249. A question goes to the advisor first; one that blocks a commit or a part goes to the owner at once by the handoff's §4 (push, the question in text, the 15-minute timer; never the
question dialog). **Stop and ask:** an `expect:` line outside §1's flips, or a golden, that would change; a change `unnest.py` does not prove; a wrong program that verifies and has no fix inside its part; an existing program newly refused;
an `inhale`, an axiom, a trusted row; a change to a row's condition; an EDG change; anything of M4.7's. A finding that fails closed and is still open after three rounds is pinned with a home and
committed. A form the work turns up that is not in §1 is pinned at once (M8) and listed as a deviation.

**Acceptance.** Commit R before code. **Commit 1:** the flips of Part F verify in both modes without a written fold; every nested row has a must-fail twin or a listed reason; `unnest.py` exact; Audits F and FL passed. **Commit 2:** the same for
item 18, Audit U passed. The pages and the tutorial say what is built. The full check green. The row closed in `plan.md` and `internal/notes/done.md`; the Fable read (1202) named in the handoff with the commit range; the cleanup reported per machine
(the lanes `~/cerastes-lanes/s13` and the box's removed).

**End to end:** `build/cerastes verify` on `tests/memory/own_deep_rotate_right.c`, `own_via_read.c` and `doc/modules/ROOT/examples/tutorial/lists_owning_second.c` (no fold in it) says `verified`; `--keep-vpr` shows the nested block; the twins fail at their
lines; `own_list_stack.c`'s Viper is the base's byte for byte; `python3 scripts/run_tests.py tests/memory` over `own_*` passes.

## 8. What the planning session leaves (after the approval; one commit on `main`, documents only; nothing pushed)

- This file as `.claude/plans/s13-deeper-folds.md`; `internal/pending/s13/planning/`: `spikes.md` (the tables above in full), the programs, `tools/` (the rewriting scripts and the comparison).
- `internal/questions.md`, "The planning of S13" (1200 to 1207). `internal/notes/s13.md` cut to a pointer (its inputs are in this plan); its line in `internal/notes/README.md`.
- `plan.md`: row 6 (one session, likely one) and S13's scope row shortened. `internal/handoff.md`: the header, §2 and §3 name S13's start beside M4.7's session 7, §1's machines line; within 250 lines. A status entry with the orchestrator's start-up reading.
- The branch `s13` and the worktree `.claude/worktrees/s13` from that commit.
- **Cleanup:** the scratch directory of the spikes, the slice `cerastes-s13plan.slice`, and `~/cerastes-lanes/s13-plan` on the old computer (made by this planning) are deleted; processes and zombies counted on both machines.