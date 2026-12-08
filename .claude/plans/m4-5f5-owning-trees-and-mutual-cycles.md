# M4.5f5 Owning trees and mutual cycles (four sessions, likely five): plan

Planned 2026-12-08, approved by the owner the same day.

## Context

M4.5f4 is closed: a list owned through its own member verifies (record 0071). Every other cycle of `owning` members
is still refused. This row (`plan.md`, "The order of what is left", row 3) builds them: a **tree** (two owning
members of a node's own type), **structures that own each other**, a node with an **owned payload**, and what a
tree's code needs: an instance over a **result**, a **function's measure** over an instance (recursion is how a
tree is walked) and the natural call forms. It generalizes record 0071's list node to a **node** of any ownership
cycle, on the same machinery.

**Settled with the owner at this planning** (the question dialogs of 2026-12-08; `internal/questions.md`, the block
"The planning of M4.5f5"; every option of every question was fail closed):
- **Q-1** (the handoff's; D6): an ordinary loop that loads a list leaf is built here (Part L).
- **Q-2** (D7): a holder handed to a callee by its block site inside a loop is admitted here (Part L).
- **Q-3** (O2, D3): the dereferences that get no inserted `unfold` stay listed limits.
- **Q-4** (D4): a `return` inside a loop becomes a new flat row before M4.8 (**S12**, `internal/notes/s12.md`); not here.
- **564** the consumers are three programs (a binary search tree; a folder tree by mutual ownership; a list of
  entries that each own a record), "plus nested lists": a node may own a list or tree of another type. A string
  payload (`CERASTES_OWNING char *name`) waits for M4.6 (a counted `char` block); a payload here is one object.
- **565** only the predicates cerastes writes get the new shapes; a user's predicate keeps record 0070's (M8).
- **566** `f(v->m)` and `v->m = f(...)` with an instance are both built, as the reader's rewriting with a local.
- **567, 569** one row, **four sessions, likely five** (the row said 2 (3); M4.5f4's parts landed about twice
  their planned test files), with §5's overflow rule.
- **568** (the cold read found no consumer; asked again): item 6's pair rule is built ("Build it").

Record **0073 (Owning trees and mutual cycles)**, or the next free number, is filed by session 1 from §2 before code
(invariant 6); from then on the record wins over this plan. §2 is written as changes to record 0071's items: read
both. Behind this plan: `internal/pending/m4.5f5/planning/` (`trees.md`, `cycles.md`, `silicon.md`: the code and
Silicon facts, by file and line; `port.md`: the three programs; `cold-read.md`: a fresh agent's attack on the
draft, its items taken).

## 0. Start (session 1)

- **The owner's command:** `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.5f5 -b m4.5f5 main`,
  then `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 && claude --agent orchestrator --model opus --effort xhigh`,
  first message `M4.5f5, session 1, from Step 0 (.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md)`. Later
  sessions: the same worktree, `M4.5f5, session <n>, from Part <X>` as the handoff says.
- **Worktree** `.claude/worktrees/m4.5f5`, branch `m4.5f5`; no submodules and no build yet (Step 0). Session directory
  `build/m4.5f5/s<n>`.
- **Read at start (about 100 KB, measured):** this plan; `internal/handoff.md`; record 0071's Decision, "Not built"
  and "Listed limits" (lines 50 to 262, 23 KB); record 0070 items 1 to 6 (5 KB); `trees.md` sections 1 and 2 and its
  traps, `cycles.md` sections 4 and 5 and its traps, `silicon.md` Part 1, a to d (20 KB). The surveys' other
  sections go into the briefings of the agents that need them. Nothing else at start.
- **Tests** on this workstation; the full check the fastest way (handoff §4: the box's lane stands at `be227354`, so
  the bundle is `be227354..m4.5f5`). **Builds:** `flock build/m4.5f5/build.lock cmake --build build/cmake`.
- **Machine limit (handoff §4): 12 concurrent verifier runs in all.** Shares, stated in every briefing: test-mutator
  6, il-analyst 3, edg-backend 1, lint-owner 1; the auditor 4, and only while no `run_tests.py` or `viper_mutate.py`
  run is active; batches through `xargs -P` or `--jobs` only. The lint over a whole regeneration (a commit's proof)
  starts its own `java` processes: it runs alone.
- **Advisor checkpoints:** before record 0073 is filed; before Commits 1 to 5; before each close. **Audits early:**
  start each round as soon as its snapshot exists; keep the full check for a wait. **A part not started by hour
  10 opens the next session;** the status entry reports the count.

## 1. Scope, with each form's consumer

**The consumers** (`port.md`, question 564; no annotation but contracts, two loop invariants and one
`CERASTES_FOLD`): **(T)** `struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int
value; };` with `tree_insert` (`ensures(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)`, body `t->left =
tree_insert(t->left, v);`), `tree_contains` (the tree in and out), `tree_dispose` (`tree_dispose(t->left);
tree_dispose(t->right); free(t);`) and `main`; **(F)** `struct folder
{ CERASTES_OWNING struct item *items; int id; }; struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING
struct folder *sub; int size; };` with `folder_new`, `folder_add` (by the folder's block site), `folder_wrap` (a new
folder whose one item holds another: one written `CERASTES_FOLD`), `folder_dispose` and `items_dispose` calling each
other, `main`; **(E)** `struct record { int id; int score; }; struct entry { CERASTES_OWNING struct entry *next;
CERASTES_OWNING struct record *rec; int key; };` with `entry_push`, `entry_pop`, `entries_dispose` (a loop that frees
the record and the entry), and, for question 564's nested lists, `struct shelf { CERASTES_OWNING struct shelf *next;
CERASTES_OWNING struct entry *entries; };` with `shelf_push` and `shelves_dispose`, and `main`.

| Form built | Consumer |
|---|---|
| A **node**: a structure on a cycle of `owning` members; its **links** (to its own type, to another node of its cycle, to a node of another cycle) and the **node predicate** cerastes writes for it | (T), (F); a link into another cycle: (E)'s `shelf` (question 564) |
| A **payload**: a node's `owning` member that points to one integer object or to a plain structure, as a clause of the node's predicate | (E); one integer object: the owner's form of question 560, as far as it is built before M4.6 |
| The closure of a block site over a node or a holder: one instance per link leaf | `folder_add`; a holder of a tree (`struct set { CERASTES_OWNING struct tree *root; }`) on the Memory page |
| `v == NULL \|\| cerastes_owns_block(v)` over a pointer to any node; over the **result** in an `ensures`, with a comparison beside it | every function of (T), (F), (E) |
| Two instances of node predicates in one clause list that may both be empty (the pair row guarded): a block site over a tree node; two empty lists at one hand-over | question 568; lifts record 0071's listed false alarm |
| `fold` on demand and written `fold` over a node with several links and payloads, sibling links that must differ; the inserted `unfold` and the value rule for any node | every function; `folder_wrap`'s written fold |
| A **function's measure** over an instance, implied or written | implied: the recursive functions of (T) and (F); written: question 557's answer applied to functions, the Annotations page's example |
| `f(v->m)` and `v->m = f(...)` for a call whose contract holds an instance | (T), (F); question 566 |
| An ordinary loop that loads the link leaf of a `requires` site (D6) | Q-1 |
| A hand-over by block site inside a loop (D7), a holder of a tree created and disposed per iteration included | Q-2 |
| The pages, a tutorial chapter, the three programs as tests | invariant 8; record 0049 item 4 |

**Not built: each rejected at its C line, pinned, with this home:**
- **M4.6:** a string payload (a counted `char` block).
- **M4.8** (as today, record 0071): a site that covers a payload or another non-node owning leaf beside a link leaf
  (a node with a payload under `cerastes_owns_block(p)`; a holder with a non-node owning sibling). A node with a
  payload is handed over folded.
- **M8:** a user's predicate with a second nested instance, mutual recursion or a second block (question 565); a
  cycle through a by-value member; a payload whose structure has an owning or marked member, or that is anything
  but one integer or one plain structure; a marked owning member of a node; every form record 0071 sends to M8 for a
  list, now for any node (named objects, `owning` variables, parameters and results, getters and `pure` functions, a
  measure beside another component, markers and `restrict`, the vlibc spelling, `--strict-owner`); a function's
  instance measure
  whose instance its `requires` does not hold; a recursion cycle that mixes instance measures with integer ones; an
  instance in a `requires` beside a block site over the result in the `ensures` (record 0069 item 4, per contract:
  the page tells users to write the result as an instance); an argument or assignment target beyond item 11's two
  forms; D7's hand-over of a variable the loop neither holds nor declares; D6 for a structure with two or more link
  leaves, and for a holder the function holds otherwise than by a `requires` site (both stay `lifetime`).
- **Listed limits (each pinned as it behaves; fail closed):** record 0071's, now for every node (Q-3's dereferences;
  more than one node open at a hand-over; reads inside an instance; a walk that keeps its list; D5); a `return`
  inside a loop (S12); a recursive call on a subtree the function wrote and folded back may report `termination`
  (the nested fact is per snapshot: pinned if a test meets it, M4.5f3).
- **Inside the row:** a form a later part builds is refused until its part lands, with a message naming the part,
  and gets no pin before then.

**Flips (pre-approved; no other `expect:` line changes, else stop and ask). A lifted pin is retired and replaced by
new tests, never re-expected in place. By rule first:** at Step 0 the test-mutator lists every pin and self-test
case whose refusal §2 lifts (`scripts/rejections.py`) and every must-fail test whose expected error is a pair row
between two list instances (the base maps), the lint-owner every lint case that asserts a rule §2 changes; an
entry F1 to F5 do not cover is a stop.
- F1 (Commit 1): `negative/own_list_reject_tree.c` retired; the self-test cases `owning_field_cycle_self` and
  `listpl_predicate_not_over_a_list_node` made positive or rewritten to a shape that stays refused; the three
  pinned false alarms of two empty lists retired (item 6): `negative/own_list_pair_two_empty.c`,
  `own_list_limit_loop_two_empty.c`, `own_list_call_stack_and_node_both_empty.c`; and
  `negative/own_list_leak_beside_two_sites.c` loses its `expect: error permission @ L36` line (that same false
  alarm, added by a first-run correction) and keeps its `leak`. The planning's grep found no other.
  **Existing Viper that changes:** exactly the files whose clause lists hold two or more instances of list
  predicates (the pair row's form and the later instance's null fold); the il-analyst lists them from the base
  before the change, and `vprdiff` shows no other file changes. Among them the lint's committed fixture
  `scripts/testdata/predicates/list_pair.vpr` and its map, regenerated in Commit 1 with the lint cases anchored on
  it (`test_lint_viper.py`: U16, L14 to L17, SP4).
- F2 (Commit 2): `negative/own_list_reject_instance_over_result.c` and `own_list_reject_measure_function.c` retired.
- F3 (Commit 3): `negative/own_list_limit_ordinary_loop_loads_head.c` and the four
  `own_list_reject_loop_site_handover*.c` retired; the six lint testdata maps that hold the fold on demand's call
  row (`scripts/testdata/predicates/list_{bare,loop_handover,pair,stack}.vpr.map`, `probes/audit_cl_r08`, `_r10`)
  regenerated for item 15's wording, their `.vpr` unchanged by Commit 3; and by rule in the regeneration
  (`vprdiff` compares maps): every map line that holds the old call row's text changes to the new text and nothing
  else (53 tests, 204 rows at M4.5f4's close).
- F4 (Commit 4): `negative/reject_owning_field_mutual.c` retired; the self-test case `owning_field_cycle_pair`
  positive. `negative/own_list_reject_cycle_by_value.c` keeps its `expect:` line; its message names M8.
- F5 (Commit 5): `negative/own_list_reject_payload.c` retired (an owning `int *` beside the link, refused today
  through `list_shape_refusal` with home "M8"); the planning's grep found no other pin of a payload.
- Every message that names M4.5f5 (six sites: `silicon.md` Part 2) is lifted with its form or names its new home.
  **Page sentences that turn false change in the commit that lifts their form** (`silicon.md` Part 2 lists them
  by line; also `memory.adoc:2627-2629`, D7's). `<cerastes.h>` does not change.

## 2. Record 0073: rule text (changes to record 0071's items; revised only by P90's and S59's tables and the audits)

Amends 0071 items 1 to 12 and 14 and its listed limits; 0055 items 2 to 4; 0069 item 4; 0070 items 2 to 4, 6 and
13; 0013 items 1, 2 and 4; 0021 item 4. No new category, no new tag; facts P90, S59.

1. **Nodes** (0071 item 1). The **owning graph** has an edge S -> T for each `owning` pointer member of S whose
   pointee is the structure T. S is a **node** when it lies on a cycle of that graph (0071's list node: its one
   link points to its own type). An owning member of a node is a **link** when its pointee is a node (its own type,
   another node of its cycle, a node of another cycle), else a **payload**: its pointee one integer type (`bool`,
   an enumeration and `char` included) or a structure that is not a node, has no owning or marked member and that a
   block site can cover today. The other members are 0071 item 1's. The test reads the front end's field lists, so
   it holds in any declaration order and with forward declarations. Everything else is `unsupported_annotation` at
   the owning member, with §1's home.
2. **Node predicates** (0071 item 2). One predicate per node, each added before any routine is encoded and after
   every structure its links reach is read. Nullable; the block atom; then per owning member in declaration order:
   a link: 0070 item 3's unit of the pointee's predicate over the link (the liveness `acc` always under `!= null`:
   two null links would otherwise hold one cell twice, an infeasible state); a payload: `p.m != null ==>` 0055's
   block clause of that leaf (its token and liveness at `write`, offset 0, its cells). `PredicateBody` carries the
   links (callee, member, text) and the payloads as data; nothing is derived from the parameter's type. The Viper
   prefix stays `PL_`. The reader's graph rule for a user's predicate is unchanged; `check.cpp` and the lint admit a
   cycle of predicates only among node predicates, and no user's predicate nests one. **Texts**, by the links
   alone: "the list `a` owns" for a node whose one link points to its own type (unchanged), "the tree `a` owns" for
   one whose two or more links all do, "the nodes `a` owns" for any other.
3. **What may hold a node** (0071 item 3). Every refusal and every traversal guard of item 3 is keyed on one
   definition in the VIR, `is_node` and `holds_node` over the structures' owning members (the il-analyst's); none
   asks for a member that points to its own structure. The reader makes item 1's test on the front end's field
   lists, where it must refuse at the member, and `check.cpp` requires that the two agree: every node of the VIR
   has its node predicate and no other structure has one. **Order:** that definition is in place,
   behaviour-neutral, before any commit accepts a node that is not a list node (a mutual cycle passes today's guards
   and the closure would recurse without end).
4. **The closure** (0071 item 4). A site covers each link leaf of its structure with the instance of that leaf's
   pointee predicate, in member order: a tree node's site holds two. A site whose structure has a payload or another
   non-node owning leaf beside a link leaf stays refused (M4.8).
5. **The written instance** (0071 item 5): over a pointer to any node; and over **the result** in an `ensures`,
   `r == NULL || cerastes_owns_block(r)`, keyed apart from every parameter. At a return: item 8's fold on demand
   over the returned value, then the held and liveness rows; the leak row's exemption is the returned value. A
   comparison (`r != NULL`) may stand beside it, as beside a parameter's. The caller receives the unit from the
   postcondition; such a call stands alone (item 11).
6. **Pairs and empty instances** (0070 item 4, 0071 item 4 and its listed false alarm; question 568). Between two
   instances of node predicates, of one predicate or of two, in one clause list (a call, a return, a loop's entry
   and back edge) the pair row is `a == null || a != b`: an empty list holds nothing. An instance that has an
   earlier instance of its own predicate in the clause list makes its own empty instance first, `if (b == null) {
   fold acc(P(null), write) }`, no row, before its fold on demand, so Viper's exhale finds one unit each. The
   first instance of a predicate, and so every hand-over of one instance, keeps 0071's Viper byte for byte. Between
   a node instance and a user's instance the row stays strict. **Order:** the row's new form, the null fold and the
   lint's pair rule land in one commit. Why it is sound: a fold of `P(null)` holds nothing, and `a == b != null`
   fails the row, with Viper's exhale behind it.
7. **Stores** (0071 item 7). A store into a link: `x != null ==> ((offset_of(x) == 0 && <the token of x's block>)
   || perm(Q(x)) >= write)`, `Q` the link's pointee predicate. A store into a payload member: 0055 item 4, unchanged.
8. **Folds** (0071 items 8 and 9), on demand and written, over `P(a)`, every row under `a != null ==>`: the block's
   rows; then per link `m` in member order: the empty instance (`if (a != null && perm(<a.m's cell>) > none && a.m
   == null) { fold acc(Q(null), write) }`, no row), the held row (`perm(Q(a.m)) >= write`), the liveness row; then
   per pair of links of one predicate the **sibling row** `a.m1 == null || a.m1 != a.m2` (`permission`: "... while
   `t->left` and `t->right` point to the same node"); then per payload `m`, under `a.m != null ==>`, its block's rows
   as a hand-over of an owning leaf has them (the whole allocation, offset 0, liveness, every cell has a value),
   and per pair of payloads of one pointee type the same sibling row (an assert consumes nothing, so two members
   that share a block would pass each one's rows); then the `fold`. One node deep, as before. **Order:** no commit
   accepts a tree before these rows run over every link (with one link's rows only, a leaf and a shared subtree
   end in Viper's own `fold.failed`).
9. **The inserted `unfold`** (0071 item 6): for a pointer variable to any node; the guard's cell is the node's first
   link. **The written forms** (0071 item 9): over a pointer variable to any node.
10. **Measures** (0013 items 1, 2 and 4; 0071 item 10). A loop: as 0071, for any node instance. **A function** in a
    recursion cycle takes an instance as its measure: written, `CERASTES_DECREASES(v == NULL ||
    cerastes_owns_block(v))`, `v` a parameter whose instance the `requires` holds, alone; or implied, when it has no
    `decreases` and its `requires` holds exactly one instance written over a bare parameter (item 5's spelling; an
    instance a site's closure holds over a leaf never counts). Either way the reader puts that instance into the
    function's `decreases_` before the missing-measure rule runs, so every later layer reads one datum; a cycle
    whose functions do not all take instance measures, or all integer ones, is refused there (M8). Viper:
    `decreases P(p)` on the method, over the parameter's entry value. At each call into the cycle Silicon's check
    reports `termination` at the call ("the recursion through this call to `f` may not terminate: the tree `t` owns
    may not get smaller", a note at the measure). No explicit row of 0021 item 4: such a call stands alone, and a
    fixed point before it is an internal error. The unit's rows at the call stand before the plugin's reads, so
    `predicateinstance.no.access` stays `internal`.
11. **Call forms** (0069 item 4; question 566). For a call whose contract holds an instance: an argument `v->m`,
    `v` item 9's variable and `m` a link, is read as a local the reader makes, initialized from `v->m` before the
    call; an expression statement `v->m = f(...)`, `m` a link, as that call assigned to such a local, then the
    store. The local is declared at the statement it rewrites (in a loop's body it is a variable that body
    declares, so the predicate loop's holder rule admits it). Every later layer sees today's forms; the statement
    dereferences `v`, so item 9's `unfold` stands first. Any other argument or position is refused as today.
12. **Leaks** (0071 item 12): per node predicate, item 2's texts. A payload's token inside an instance is accounted
    for by that instance's row alone; an open node's payload is a top-level token.
13. **D6: the loop place of a link leaf** (0071 item 11's corrected sub-item). An ordinary loop that loads the link
    leaf `L` of a `requires` block site whose structure has exactly one link leaf carries a liveness-only place for
    it: at the entry `eb := L`, the read guarded as item 12's snapshot is, and `kl := perm(<the liveness cell of
    eb's block>)`; the invariant `eb != null ==> acc(<that cell>, kl)` under the alias guards the derived places
    have; the not-lost row at the back edge. No token, no cell, no instance: the instance stays in the frame.
    Never in a predicate loop.
14. **D7: a hand-over by block site inside a loop** (0071 item 8 "Loops"). The refusal `list_site_handover_in_loop`
    is lifted for an argument that is a variable the innermost loop holds or its body declares: the fold on demand
    stands over the loaded leaf, and the loop is a predicate loop by item 8's trigger. Any other argument stays
    refused (M8).
15. **The call row's text**: the fold on demand's block row at a call is reworded into one sentence in the form
    the loop's rows have; the orchestrator words it.
16. **The lint** (0067; G rules, default deny). A `PL_` body with several nested units and payload clauses; a cycle
    among `PL_` predicates; the folds with one empty-instance block, one held row and one liveness row per link,
    the sibling rows and the payload rows; the guarded pair row with the second instance's null fold; the result's
    unit; `decreases PL(p)` on a method whose `requires` holds that unit; item 13's place; item 14's fold over a
    loaded leaf in a loop; and `is_predicate_loop`'s **call trigger** (a call whose callee's contract holds a node
    instance makes its loop a predicate loop). A rule the lint cannot state from the
    Viper text goes to `internal/notes/s9.md` as an admission, with `viper_mutate.py` as its check.

**P90** (edg-backend, 45 minutes; both modes; results to `internal/il-inventory.md`, chapter M4.5f5):

| Probe | Expected, then build | Otherwise |
|---|---|---|
| (a) the fields of (T), (F) with `struct item;` declared first, (E) | `owning` on each member, the pointee types as written, in both orders | stop and ask |
| (b) `CERASTES_DECREASES(t == NULL \|\| cerastes_owns_block(t))` after a parameter list; `ensures(r, (r == NULL \|\| cerastes_owns_block(r)) && r != NULL)` | no diagnostic from EDG or the annotation checks; the trees | stop and ask |
| (c) `tree_dispose(t->left);` and `t->left = tree_insert(t->left, v);` | the operand nodes item 11 rewrites | stop and ask |
| (d) `port.md`'s three programs under clang and gcc, `-Wall -Wextra -Werror -U__CERASTES__`, C and C++ | clean | change the idiom; else stop and ask |

**S59** (il-analyst, 3 runs at once; hand-written Viper in exactly the emitted style of items 2 to 14, with
`--exhaleMode=2`, under `build/m4.5f5/s1/s59/`; test-mutator files them as `tests/viper-smoke/memory/s59_*.vpr`).
**(r), (t) and their rows of (c) first, in 150 minutes: they gate record 0073 and Part A.** (m), (n), (p), (l) and
their rows of (c) run beside Part A (120 minutes) and gate Parts C, P and L; the record takes their outcomes as an
amendment before the part they gate.

| Fixture | Expected, then build | Otherwise |
|---|---|---|
| (r) recursion: (T)'s predicate and its three functions as methods with `decreases PL(t)`, the guarded `unfold`, calls on locals, the folds on demand at the returns; a loop that descends the left side, disposing each right subtree, with `decreases PL(t)`; twins: a recursive call on `t` itself, on a freshly allocated node, before the `unfold`; an unheld argument at a recursive call | verifies with no `import`; each twin `termination.failed` at the call; the unheld argument reports the `permission` row alone | stop and ask (a tree has no walker without recursion) |
| (t) the tree as data: a leaf folded (two empty instances); `left == right != null` (the sibling row; without it `fold.failed`); a site over a tree node at a call and a return under item 6 (a leaf verifies; `a == b != null` fails the pair row); two empty trees at one call, at a return, in one loop invariant | as written; each twin one error at its row | stop and ask |
| (m) (F): two predicates that nest each other; the two disposers with instance measures calling each other; `folder_add` by its site; `folder_wrap` with its written fold | verifies; a recursive call on the same instance fails `termination.failed` | mutual cycles are not built here: they stay refused and become the flat row M4.5f6 (the owner is told at once); F4, (F) and its page text are dropped, Part C keeps (n), the sessions stand |
| (n) a link into another cycle: (E)'s `shelf` over a plain `entry` list, pushed and disposed (a loop that hands each shelf's entries to their disposer) | verifies; a shelf freed with its entries still owned fails at the leak row | stop and ask |
| (p) (E): the predicate with its payload clause; `entry_push`, `entry_pop`; the dispose loop that frees the record and the entry (`decreases PL(e)`); twins: the record not freed (the back edge's token row), two entries sharing a record, one node whose two payloads share a block, a record never written | verifies; each twin one error at its row | the loop fails: (E) disposes by recursion and the loop is a listed limit; anything else: stop and ask |
| (c) feasibility: `assert false` fails after every contract and invariant of (r), (t), (m), (n) and (p), each link null and not | as written | stop and ask |
| (l) item 13's loop in cerastes's loop shape (twins: the loop frees the head; a local copy of the leaf held by a heap place); item 14's loop that creates, fills and disposes a holder (twin: not disposed) | verifies; each twin fails | item 13 or 14 is not built and stays as pinned today (reported at the close) |
| every fixture | under 120 s | stop and ask |

## 3. Session 1: Step 0, Part A

Hours from the start: Step 0 with P90 and S59's first group to 4; record 0073 filed by 4.5; Commit 1a by 6; S59's
second group done by 7; audits A and AL done by 9.5; the full check from 10.

**Step 0.** edg-backend: the submodules with `--reference`, `silver` inside Silicon, `scripts/bootstrap.sh` (handoff
§4); the baseline into `build/m4.5f5/s1/base` (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`);
P90. il-analyst: S59's first group once the Silicon jar is built; its second group is written by a second
il-analyst instance that holds no file of `src/`. test-mutator and lint-owner: the Flips' lists by rule;
test-mutator pre-registers Part A's tests from §2. The orchestrator drafts record 0073 and files it when P90 and
S59's first group are in (advisor first).

**Part A: trees (items 1 to 9, 12 and item 10's loop sentence for a node whose links all point to its own type;
item 6 whole).**
- **A1, loud plumbing, behaviour-neutral** (il-analyst, the one holder of `lower.cpp`; edg-backend the reader;
  lint-owner the lint's shapes): `PredicateBody`'s links as a list and its payload list; item 3's one definition,
  still true only for a list node; a loop or an explicit branch (an internal error until its step) at every site of
  `trees.md` section 1 and `cycles.md` sections 2 and 4. Proof: byte-identical regeneration, the self-test and the
  rejection corpus unchanged. **Audit A1** (30 minutes: the sites against both lists). **Commit 1a. Split point.**
- A2 (il-analyst): item 3's definition for several links to the node's own type; items 2, 6, 7, 8 and 12 in
  `predicate_decl`, `fold_on_demand`, `fold_stmt`, `instance_rows`, `leaf_value_rule` and `check.cpp`'s list rules,
  each step with self-test cases; F1's Viper list first.
- A3 (edg-backend): items 1, 4, 5 and 9 for several links to the node's own type; the refusal of a tree is lifted
  last, after A2 is in.
- test-mutator: about 45 files (`tests/memory/own_tree_*.c`, twins and pins in `negative/`): a leaf made, folded and
  handed over; a node with one child; a site over a tree node at a call and a return; a holder of a tree; the
  inserted `unfold` and both written forms; each row of items 6 to 8 with a twin failing for that reason at that
  line; `a == b != NULL` at a call, a return, a loop and a site's sibling leaves; a shared subtree; two empty lists
  and two empty trees at one hand-over (verify); a `main` here keeps its tree empty or hands it to a caller (a tree
  cannot be freed before Part B); one pin per refused form §1 gives Part A; F1. lint-owner: item 16's rules for
  these shapes, the fixture `list_pair` regenerated.
- **Proofs** (each part's, before its commit): `vprdiff` against the base (only the Flips' files change);
  `rejections.py --base` (only the Flips); the VIR self-test; both lint commands 0 refused; `run_tests.py
  --check-headers`; `scripts/format.sh --check` (a new `src/` file after `git add -N`); `check_doc_examples.py` when a
  page or example changed; `viper_mutate.py` on the new must-fail tests.
- **Audit A** (one full round, 90 minutes; a fix gets a 30-minute re-read): no rule reads one link where a node has
  two; the sibling and pair rows against Viper's own fold and exhale, null and not; that the second instance's null
  fold cannot make a non-empty instance; vacuity of a site with two instances, with S59 (c); that list programs
  keep their Viper but for F1's files. **Audit AL** (60 minutes, in parallel): hand-written Viper that passes item
  16's rules while Silicon reads what the encoder never writes. **Commit 1. Split point.**

**The full check and the close** (every session): `CERASTES_LONG=1 scripts/check.sh` once, after the last code
change; red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; still red: the owner at
once. Cleanup and documents: `.claude/agents/orchestrator.md`, "Closing the session".

## 4. Session 2: Part B, Part L

A new baseline at session 1's tip. Read this plan, the handoff, record 0073.

**Part B: Commit 2, recursion (items 5's result, 10 and 11).** edg-backend: the result instance in
`convert_list_sites` (its own key); the function measure, written (`spec_block_atom`, `encode_measure`) and implied
(before `require_measures_in_cycles` runs), with its refusals; item 11's rewriting in the call rules. il-analyst: the
method's `decreases` and the call's check with an instance branch, no explicit row; `check.cpp`'s measure and
instance rules. test-mutator: about 45 files: the three functions of (T) one by one and their S59 (r) twins; the
measure implied and written; a result instance null and not, with `r != NULL` beside it, received and handed on;
`f(v->m)` and `v->m = f(...)` with twins (the store's value rule failing, a call that drops the subtree), each
form inside a loop too; a loop that descends one side of a tree and disposes the other as it goes (item 10 for a
loop over a tree: the implied measure; a twin that leaks the other side); a function that takes a list and returns it longer (the page's example,
rewritten); each refused form; F2. lint-owner: the method measure, the result unit, the call trigger. **Audit B**
(90 minutes): the measure cannot be met by a call that does not descend; every recursion cycle has measures of one
kind or is refused; the result's key cannot meet a parameter's; the rewriting's local cannot be named by the
program, changes no evaluation order the C standard fixes and is declared where a loop's rules expect it. **Audit BL** (45 minutes). **Split point.**

**Part L: Commit 3, the loop items (items 13 to 15).** il-analyst: item 13's key, snapshot and place in the loop
place code (`cycles.md` section 5), ordinary loops only; item 14 in `check.cpp`; item 15's text. edg-backend: the
regeneration and the proof that no loop without such a load changes. test-mutator: about 25 files: the loop that
tests `s->head` (verifies) with twins (the loop frees the head, stores into it); a holder of a tree; two link leaves
(the listed `lifetime`); the four D7 shapes verified with twins (the holder not disposed, a hand-over of an outer
variable refused); a holder of a tree created, filled and disposed per iteration; F3. lint-owner: items 13 and 14,
the six maps. **Audit L** (60 minutes): the place holds no more than liveness and is given back; no predicate loop
gets one; the hand-over's fold meets a leak row. **Audit LL** (30 minutes). **Split point.**

## 5. Session 3: Part C, Part P

**The overflow rule (question 569):** if Commit 4 lands later than hour 6 of this session, the session closes on
it; Part P opens session 4 and Part D becomes session 5.

**Part C: Commit 4, mutual cycles and links into another cycle (items 1 to 3 whole; every item for a link whose
pointee is another node).** il-analyst first: item 3's `is_node` and `holds_node` over any cycle, with `check.cpp`'s
agreement rule; then the callee's predicate in the empty-instance fold, the held row and the value rule, and
`check.cpp`'s cycle and list rules. edg-backend: the node test over the front end's field lists, the predicates of
a cycle created together, every reader key from "its own structure" to the link's pointee (`list_node_of`,
`close_source`, `convert_list_sites`, `inserted_unfolds`, the measures); the mutual refusal lifted last.
test-mutator: about 40 files: the functions of (F) one by one; the two-structure pin's form made, handed over and
disposed; a cycle of three (the node test's rule, for Audit C); `shelf` over a plain list and a holder of one; each
row with its twin; forward declarations in both orders; F4. lint-owner: cycles among `PL_` predicates. **Audit C** (90
minutes): no traversal can loop on a cycle of any length; a user's predicate still cannot join a cycle; the unit of
another predicate is guarded exactly as its own; texts name the right structure. **Audit CL** (45 minutes).
**Split point.**

**Part P: Commit 5, payloads (items 1, 2, 7, 8 and 12 for a payload).** edg-backend: the member rule and its
refusals, the payload's refusal lifted last. il-analyst: the clause in `predicate_decl`, the payload's rows in both
folds, `check.cpp`. test-mutator: about 35 files: the functions of (E) one by one; an `int` payload and a structure
payload, null and not; the loop that frees both with twins (the record not freed, freed twice, shared by two
entries, never written); two payloads of one node that share a block; a node with a payload under a block site
(refused, M4.8); each refused pointee; F5. lint-owner: the clause and its rows. **Audit
P** (60 minutes): the payload's liveness and token cannot be held twice or dropped; a fold cannot hide an unwritten
cell; the token inside an instance against every leak row. **Audit PL** (45 minutes). **Split point.**

## 6. The last session (4, or 5 by the overflow rule): Part D, the row's close

**Part D: Commit 6, the consumers, the pages, the tutorial.**
- test-mutator: `tests/memory/own_tree_bst.c`, `own_tree_folders.c`, `own_list_records.c` (with `shelf`) from
  `port.md`, each with about five twins (a subtree dropped, a recursive call that does not descend, a use after
  dispose, a record leaked, a shared child); about 14 doc examples, each derived from an existing test.
- The orchestrator (every example a test): `memory.adoc`, "A structure that owns more of its own kind" grows into
  nodes, links and payloads, with §1's limits; `annotations.adoc` (`decreases` over an instance on a function; the call forms); `error-messages.adoc` (the new
  texts); `verifying.adoc` (the implied measure of a recursive function); a tutorial chapter `tutorial/trees.adoc`,
  "A tree that owns its subtrees", after the lists chapter, and `nav.adoc`. **Audit D** (30 minutes).
- **The row's close:** record 0073 accepted with its As built section; `plan.md`'s row to Done;
  `internal/notes/m4.5f.md` for M4.5f3; `internal/notes/m8.md`, `m4.6.md`, `m4.8.md`; the full check; the close.

## 7. Ensemble

The orchestrator (Opus at `xhigh`: record 0073, the pages, every commit, each briefing at spawn), the
soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents with disjoint files:
- **edg-backend:** `src/backend`, `src/driver`, the build; P90; baselines, regenerations and `rejections.py`;
  `internal/encoding.md`, `internal/il-inventory.md`.
- **il-analyst:** `src/vir`, `src/viper` (one holder of `lower.cpp`); S59 (under `build/`); the self-test cases.
- **test-mutator:** `tests/`, the doc examples, the harness, pins, twins; `viper_mutate.py` runs.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, its tests and testdata.
Agents never call the advisor, write each report to `build/m4.5f5/s<n>/<role>-report-<k>.md` too, keep to their
share of the 12 verifier runs, are replaced from their state file when their context runs low, and stop every
process they start. Every reader and lint rule is briefed as positive identification.

## 8. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, VIR self-test, `rejections.py`) | Step 0; each session's start | recorded |
| P90's probes; S59's fixtures | Step 0; S59's second group beside Part A | §2's tables |
| the proofs of §3 (Part A's list) | before each of Commits 1a to 6 | as §3 says |
| the lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`) | before Commits 1 to 5 | pass |
| new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written (question 160) |
| `viper_mutate.py` on the new must-fail tests | each part's end, in a background lane with its own `--vpr-dir` | each new check row killed |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | each commit that changes a page; Part D | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 9. Questions and stop rules

Settled before the session: Q-1 to Q-4 and 564 to 569 (Context). A question goes to the advisor first; one that
blocks a commit or a part goes to the owner at once (the question dialog, a push notification first). **Stop and
ask:** an outcome outside P90's or S59's tables; an `expect:` line outside §1's Flips that would change; an existing
program's Viper or map that changes outside F1 and F3; a wrong program that verifies and has no fix inside the item;
a fixture or test over 120 s that no narrowing brings down. A form the work turns up that is not in §1 is pinned at
once with M8 as its home and listed as a deviation.

## 10. Acceptance

Session 1: Commits 1a and 1; the full check green; the cleanup reported per machine; the status entry (60 lines at
most, the start-up reading measured, sessions used against 4, likely 5) and the handoff (250 lines at most).
Session 2: Commits 2 and 3. Session 3: Commits 4 and 5, or Commit 4 alone by §5's overflow rule. The last session:
Commit 6; record 0073 accepted; the row closed in `plan.md`; the notes written. A sixth session is a question to
the owner the moment it is foreseen.

