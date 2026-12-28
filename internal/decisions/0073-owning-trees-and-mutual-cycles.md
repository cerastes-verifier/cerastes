# 0073 — Owning trees and mutual cycles (M4.5f5)

- **Status:** **accepted** (2026-12-10, M4.5f5 session 4, with its As built section below; filed 2026-12-08, M4.5f5 session 1, after P90 and S59's first group, before code: invariant 6;
  amended by S59's second group and Audits A and AL in session 1, by Audit B in session 2, and in session 3 by the owner's
  answers at session 2's close and on 2026-12-09 (item 11 through a holder; item 1's payload structures, Q-s3-2), by
  Audit C (the listed limits), Audit I3 (item 13 for nested loops, as the owner asked at session 2's close), Audits P,
  PL and their re-reads (the payload atoms, the listed limit of a dereference)), written
  from the plan's §2
  (`.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`, approved by the owner on 2026-12-08); to be revised only
  by P90's and S59's decision tables (below, "Facts and the branches taken"; `internal/il-inventory.md`, chapter
  M4.5f5; S59's fixtures, written under `build/m4.5f5/s1/s59/` and filed as `tests/viper-smoke/memory/s59_*.vpr`) and
  by the audits (A1, A, AL; B, BL; L, LL; C, CL; P, PL; D). From its filing on, this record wins over the plan. Owner
  decisions (`internal/questions.md`, the block "The planning of M4.5f5"; every option of every question was fail
  closed):
  - **Q-1** (D6): an ordinary loop that loads a list leaf is built here (item 13).
  - **Q-2** (D7): a holder handed to a callee by its block site inside a loop is admitted here (item 14).
  - **Q-3** (O2, D3): the dereferences that get no inserted `unfold` stay listed limits.
  - **Q-4** (D4): a `return` inside a loop becomes a new flat row before M4.8 (**S12**, `internal/notes/s12.md`).
  - **564**: the consumers are three programs (a binary search tree; a folder tree by mutual ownership; a list of
    entries that each own a record), "plus nested lists": a node may own a list or tree of another type. A string
    payload (`CERASTES_OWNING char *name`) waits for M4.6; a payload here is one object.
  - **565**: only the predicates cerastes writes get the new shapes; a user's predicate keeps record 0070's (M8).
  - **566**: `f(v->m)` and `v->m = f(...)` with an instance are both built, as the reader's rewriting with a local
    (item 11).
  - **567, 569**: one row, four sessions, likely five, with the plan's §5 overflow rule.
  - **568** ("Build it"): item 6's pair rule.
  - Settled by the planner with the advisor and after a cold read, for the owner's review: the design below; the
    narrowest forms and their homes ("Not built"); the listed limits.
- **Amends** 0071 items 1 to 12 and 14 and its listed limits; 0055 items 2 to 4; 0069 item 4; 0070 items 2 to 4, 6
  and 13; 0013 items 1, 2 and 4; 0021 item 4. No new category, no new tag.

## Context

Record 0071 made a structure whose one `owning` member points to its own type a **list node**, owned through that
member by a nullable, self-nested predicate cerastes writes (the **list predicate**), with an inserted `unfold`
before a statement that dereferences a node, a `fold` on demand at each hand-over, written `fold`/`unfold`, loops and
their measure. Every other cycle of `owning` members stayed refused, naming M4.5f5: a tree (two owning members of the
node's own type), structures that own each other, a node with an owned payload; and so did what a tree's code needs:
an instance over a function's result, a function's measure over an instance (a tree is walked by recursion), and the
call forms `tree_dispose(t->left)` and `t->left = tree_insert(t->left, v)`.

This record generalizes the list node to a **node** of any cycle of the owning graph, on the same machinery: one
predicate per node, one nested unit per link, the fold's rows per link, and the pair row relaxed for empty instances.
Its consumers are three programs (`internal/pending/m4.5f5/planning/port.md`, question 564), written with no
annotation but contracts, two loop invariants and one `CERASTES_FOLD`: **(T)** a binary search tree (`struct tree {
CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };`, `tree_insert`,
`tree_contains`, `tree_dispose`, `main`); **(F)** a folder tree by mutual ownership (`struct folder { CERASTES_OWNING
struct item *items; int id; }; struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub;
int size; };`); **(E)** entries that own records (`struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING
struct record *rec; int key; };`) and shelves of entries (`struct shelf { CERASTES_OWNING struct shelf *next;
CERASTES_OWNING struct entry *entries; };`). Facts: P90 (the IL of the new forms) and S59 (Silicon on this record's
Viper, written by hand in the emitted style), in `internal/il-inventory.md`, chapter M4.5f5; the table at the end maps
each outcome to the branch taken.

## Decision

1. **Nodes** (amends 0071 item 1). The **owning graph** has an edge S -> T for each `owning` pointer member of S
   whose pointee is the structure T. S is a **node** when it lies on a cycle of that graph (0071's list node: its one
   link points to its own type). An owning member of a node is a **link** when its pointee is a node (its own type,
   another node of its cycle, a node of another cycle), else a **payload**: its pointee one integer type (`bool`, an
   enumeration and `char` included) or a structure that is not a node, has no owning or marked member and that a
   block site can cover today, and whose members are integers, enumerations, `bool` and non-owning pointers (amended
   in session 3 before Part P's commit, the owner: "Refuse both, M8": a payload structure with an array member or a
   structure member held by value, which the lint does not read and no consumer has, is refused at the member, M8). The other members are 0071 item 1's. The test reads the front end's field lists, so it
   holds in any declaration order and with forward declarations. Everything else is `unsupported_annotation` at the
   owning member, with the home "Not built" gives.
2. **Node predicates** (amends 0071 item 2). One predicate per node, each added before any routine is encoded and
   after every structure its links reach is read. Nullable; the block atom; then per owning member in declaration
   order: a link: 0070 item 3's unit of the pointee's predicate over the link (the liveness `acc` always under `!=
   null`: two null links would otherwise hold one cell twice, an infeasible state); a payload: `p.m != null ==>`
   0055's block clause of that leaf (its token and liveness at `write`, offset 0, its cells). `PredicateBody` carries
   the links (callee, member, text) and the payloads as data; nothing is derived from the parameter's type. The Viper
   prefix stays `PL_`. The reader's graph rule for a user's predicate is unchanged; `check.cpp` and the lint admit a
   cycle of predicates only among node predicates, and no user's predicate nests one. **Texts**, by the links alone:
   "the list `a` owns" for a node whose one link points to its own type (unchanged), "the tree `a` owns" for one whose
   two or more links all do, "the nodes `a` owns" for any other.
3. **What may hold a node** (amends 0071 item 3). Every refusal and every traversal guard of 0071 item 3 is keyed on
   one definition in the VIR, `is_node` and `holds_node` over the structures' owning members; none asks for a member
   that points to its own structure. The reader makes item 1's test on the front end's field lists, where it must
   refuse at the member, and `check.cpp` requires that the two agree: every node of the VIR has its node predicate and
   no other structure has one. **Order:** that definition is in place, behaviour-neutral, before any commit accepts a
   node that is not a list node (a mutual cycle passes today's guards and the closure would recurse without end).
4. **The closure** (amends 0071 item 4). A site covers each link leaf of its structure with the instance of that
   leaf's pointee predicate, in member order: a tree node's site holds two. A site whose structure has a payload or
   another non-node owning leaf beside a link leaf stays refused (M4.8).
5. **The written instance** (amends 0071 item 5): over a pointer to any node; and over **the result** in an `ensures`,
   `r == NULL || cerastes_owns_block(r)`, keyed apart from every parameter. At a return: item 8's fold on demand over
   the returned value, then the held and liveness rows; the leak row's exemption is the returned value. A comparison
   (`r != NULL`) may stand beside it, as beside a parameter's. The caller receives the unit from the postcondition;
   such a call stands alone (item 11).
6. **Pairs and empty instances** (amends 0070 item 4, 0071 item 4 and its listed false alarm; question 568). Between
   two instances of node predicates, of one predicate or of two, in one clause list (a call, a return, a loop's entry
   and back edge) the pair row is `a == null || a != b`: an empty list holds nothing. An instance that has an earlier
   instance of its own predicate in the clause list makes its own empty instance first, `if (b == null) { fold
   acc(P(null), write) }`, no row, before its fold on demand, so Viper's exhale finds one unit each. The first
   instance of a predicate, and so every hand-over of one instance, keeps 0071's Viper byte for byte. Between a node
   instance and a user's instance the row stays strict. **Order:** the row's new form, the null fold and the lint's
   rule for the null fold land in one commit (the pair row itself is an `assert` row, kept out of the lint's text rules
   by item 16 as amended after Audit AL: its presence is `viper_mutate.py`'s, with Viper's own exhale behind it). Why it is sound: a fold of `P(null)` holds nothing, and `a == b != null` fails the
   row, with Viper's exhale behind it.
7. **Stores** (amends 0071 item 7). A store into a link: `x != null ==> ((offset_of(x) == 0 && <the token of x's
   block>) || perm(Q(x)) >= write)`, `Q` the link's pointee predicate. A store into a payload member: 0055 item 4,
   unchanged.
8. **Folds** (amends 0071 items 8 and 9), on demand and written, over `P(a)`, every row under `a != null ==>`: the
   block's rows; then per link `m` in member order: the empty instance (`if (a != null && perm(<a.m's cell>) > none &&
   a.m == null) { fold acc(Q(null), write) }`, no row), the held row (`perm(Q(a.m)) >= write`), the liveness row; then
   per pair of links of one predicate the **sibling row** `a.m1 == null || a.m1 != a.m2` (`permission`: "... while
   `t->left` and `t->right` point to the same node"); then per payload `m`, under `a.m != null ==>`, its block's rows
   as a hand-over of an owning leaf has them (the whole allocation, offset 0, liveness, every cell has a value), and
   per pair of payloads of one pointee type the same sibling row (an assert consumes nothing, so two members that
   share a block would pass each one's rows); then the `fold`. One node deep, as before (the fold on demand closes every open node below since S13: item 17). **Order:** no commit accepts
   a tree before these rows run over every link (with one link's rows only, a leaf and a shared subtree end in Viper's
   own `fold.failed`).
9. **The inserted `unfold`** (amends 0071 item 6; for a node reached through links: item 18, S13): for a pointer variable to any node; the guard's cell is the node's
   first link. **The written forms** (amends 0071 item 9): over a pointer variable to any node.
10. **Measures** (amends 0013 items 1, 2 and 4; 0071 item 10). A loop: as 0071, for any node instance. **A function**
    in a recursion cycle takes an instance as its measure: written, `CERASTES_DECREASES(v == NULL ||
    cerastes_owns_block(v))`, `v` a parameter whose instance the `requires` holds, alone; or implied, when it has no
    `decreases` and its `requires` holds exactly one instance written over a bare parameter (item 5's spelling; an
    instance a site's closure holds over a leaf never counts). Either way the reader puts that instance into the
    function's `decreases_` before the missing-measure rule runs, so every later layer reads one datum; a cycle whose
    functions do not all take instance measures, or all integer ones, is refused there (M8). Viper: `decreases P(p)`
    on the method, over the parameter's entry value. At each call into the cycle Silicon's check reports
    `termination` at the call ("the recursion through this call to `f` may not terminate: the tree `t` owns may not
    get smaller", a note at the measure; by item 2's noun: "the list `t` owns may not get shorter", "the nodes `t` owns
    may not get fewer", worded before Part C's code in session 3). A recursion cycle through two or more node
    predicates (the disposers of (F): `folder_dispose` takes `PL(folder)`, `items_dispose` `PL(item)`) is one cycle of
    instance measures: each call compares the callee's instance with the caller's entry instance, of another predicate
    or of its own (S59 (m)). No explicit row of 0021 item 4: such a call stands alone, and a fixed point
    before it is an internal error. The unit's rows at the call stand before the plugin's reads, so
    `predicateinstance.no.access` stays `internal` (at a call; at a method's or loop's `decreases` line with an instance
    measure it maps to `termination` since record 0074 item 20, M4.5f3 Part M). A call whose argument the function does
    not hold reports the
    fold on demand's row alone (S59 (r)); a second call on a subtree that a first call consumed reports that row and
    `termination` at the one call (the fold on demand makes a new instance, which the measure's nested fact does not
    reach): one cause, two errors at one line, as 0071 item 4's separation rows. A twin of a call on an unheld
    parameter states that the parameter is neither NULL nor the measure's own (S59 (r): otherwise it recurses on
    nothing smaller, which is a real `termination` error). A written instance measure is refused (M8) on a function in no recursion cycle (a
    form with no consumer; session 2), beside another `decreases` clause in either order, and beside another
    component (amended at Audit B, session 2).
11. **Call forms** (amends 0069 item 4; question 566; the local that the reader makes serves every pure read since record 0076 item 20). For a call whose contract holds an instance: an argument
    `v->m`, `v` item 9's variable and `m` a link, is read as a local the reader makes, initialized from `v->m` before
    the call; an expression statement `v->m = f(...)`, `m` a link, as that call assigned to such a local, then the
    store. The local is declared at the statement it rewrites (in a loop's body it is a variable that body declares,
    so the predicate loop's holder rule admits it). Every later layer sees today's forms; the statement dereferences
    `v`, so item 9's `unfold` stands first. The argument's rewriting stands wherever such a call may stand alone (the
    whole of an expression statement, the initializer of a local, the right side of an assignment to a local, a
    returned value), the local declared before the statement, as this item's first sentence reads (amended at Audit
    B, session 2: the text had said any other position stays refused). Any other argument, a store target other
    than a link of item 9's variable, a store whose call comes from a macro expansion (`v->m = ID(...)`) and an
    argument `v->m` spelled through a macro body (`f(LEFT(t))`), forms with no consumer (session 2), are refused as
    today (M8). **Through a holder** (the owner, at session 2's close: "Build in session 3"; amended before Part C's
    code): an argument `s->m`, `s` a pointer variable (a parameter, or a local whose address is not taken; unmarked)
    to a structure that is not a node, and `m` an owning member of that structure whose pointee is a node (a link leaf
    of the structure's block site, item 4), is read as such a local too, initialized from `s->m` before the call, in
    every position the first sentence names; and an expression statement `s->m = f(...)` (the owner, session 3: "Build
    both") as that call assigned to such a local, then the store `s->m = <the local>` (a store into a holder's link
    leaf from a local, built since Part A). No `unfold` stands first (a holder has no predicate: its block site
    holds `s->m`'s cell, and the closure the instance over its value). The call's rules then see today's forms, a call
    on a local whose value is the leaf and a store from a local. A holder reached through another member (`a->s->m`), a holder that is itself a
    node's member, and a call from a macro expansion stay refused (M8).
12. **Leaks** (amends 0071 item 12; beside a loop that keeps its structure: record 0077 item 6): per node predicate, item 2's texts. A payload's token inside an instance is
    accounted for by that instance's row alone; an open node's payload is a top-level token.
13. **D6: the loop place of a link leaf** (amends 0071 item 11's corrected sub-item; question Q-1). An ordinary loop
    (at Commit 3: not nested in another loop of the function, Audit LL's narrowing; widened in session 3 by the
    owner's answer at session 2's close, question 4, "Build it in session 3", against the recommendation, before the
    code: an ordinary loop nested in other loops carries the place too when every enclosing loop carries the same
    place, that is, every enclosing loop is an ordinary loop that reads the leaf, directly or through the loops it
    holds; the snapshot `eb := L` with its guard and the amount `kl := perm(...)` then stand inside the enclosing
    loop's body, right before its own loop, after the alias guards' splits, once at each entry; decision 0045 item 14
    amended for them), that loads the link leaf `L` of a `requires` block site whose structure has exactly one link
    leaf carries a liveness-only place for it: at the entry `eb := L`, the read guarded as item 12's snapshot is, and
    `kl := perm(<the liveness cell of eb's block>)`; the invariant `eb != null ==> acc(<that cell>, kl)` under the alias
    guards the derived places have; the not-lost row at the back edge. No token, no cell, no instance: the instance
    stays in the frame. Never in a predicate loop. A nested loop's amount is read with `perm` at its entry: it is what
    the enclosing loop's place holds (the whole liveness, as the enclosing loop carries the same place), and none only
    where the state holds nothing, when the load reports `lifetime` (fail closed). A loop nested in a predicate loop is
    refused (the holder rule of a predicate loop, at any depth).
14. **D7: a hand-over by block site inside a loop** (amends 0071 item 8 "Loops"; question Q-2). The refusal
    `list_site_handover_in_loop` is lifted for an argument that is a variable the innermost loop holds or its body
    declares: the fold on demand stands over the loaded leaf, and the loop is a predicate loop by item 8's trigger.
    That fold makes its own empty instance first, `if (a == null) { fold acc(P(null), write) }`, as item 6's later
    instance does, even when it is the clause list's only instance of its predicate (S59 (l): a loop that holds a
    null child and hands its node over would otherwise give the callee the child's empty instance, and the back
    edge's fold would make a new one that the measure's nested fact does not reach: a false `termination` at the
    loop). Any other argument stays refused (M8).
15. **The call row's text** (where more than one node can be open: item 17, S13). The fold on demand's block row at a call reads, in the form the loop's rows have: "calls
    `f` without owning the whole allocation `x` points to: `f` needs the list `x` owns, and cerastes folds one node
    back on demand" (item 2's text for a tree or other nodes), in place of 0071's "calls `f`, which needs the list `x`
    owns, and folding one node back needs this function to own the whole allocation `x` points to, without owning
    it".
16. **The lint** (0067; G rules, default deny). A `PL_` body with several nested units (one per link, in member
    order, over one field type for a node whose links all point to its own type) and payload clauses; a cycle among
    `PL_` predicates; the folds with one empty-instance block and one held row per link; several units right after
    one block site (one per link leaf of that site, consecutive, in member order, each with its guarded liveness
    conjunct); the later instance's null fold; the result's unit; `decreases PL(p)` on a method whose `requires` holds
    that unit; item 13's place; item 14's fold over a loaded leaf in a loop; and `is_predicate_loop`'s **call
    trigger** (a call whose callee's contract holds a node instance makes its loop a predicate loop). **The rows**
    (the liveness rows, the sibling rows, the payload rows and the guarded pair row) are `assert` rows, which record
    0067 item 3 keeps out of the lint's text rules, as 0071 item 14 kept the entry and back-edge held rows: their
    presence is checked by `viper_mutate.py` on the must-fail twins that expect each, where a twin can fail the row
    alone (session 3's lane over the payload tests: the payload rows at a written fold, a call and a loop's entry and
    back edge, and the payload's whole-allocation and liveness rows, were not killed alone: their removal left the
    reports unchanged, as at Audit AL's sibling and pair rows; measured for a written fold: with its twelve payload rows removed, Viper's own `fold` fails at the fold line
    (insufficient permission to the payload's token); for a call and a loop's edges it is a reading, not measured), and Viper's own `fold` and exhale stand behind each (Audit AL: with the sibling row or the pair row removed, the report becomes Viper's own fold or
    precondition failure, `internal`, never a verification); the per-link liveness row has no C twin (no program can
    fail it alone; Viper's own fold stands behind it). Item 13's not-lost row and item 14's own empty instance have no C twin either
    (Audit L, session 2: an ordinary loop loses the head's liveness only by a free or a hand-over, which fail earlier or
    make the loop a predicate loop; without the empty instance only a false `termination` follows): Viper's own
    invariant preservation stands behind the first. A rule the lint cannot state from the Viper text goes to
    `internal/notes/s9.md` as an admission, with its check named.

**Not built** (each rejected at its C line, pinned, with this home):
- **M4.6:** a string payload (a counted `char` block).
- **M4.8** (as 0071): a site that covers a payload or another non-node owning leaf beside a link leaf (a node with a
  payload under `cerastes_owns_block(p)`; a holder with a non-node owning sibling). A node with a payload is handed
  over folded.
- **M8:** a user's predicate with a second nested instance, mutual recursion or a second block (question 565); a cycle
  through a by-value member; a payload whose structure has an owning or marked member, an array member or a structure
  member held by value, or that is anything but one integer or one plain structure; `cerastes_owns` or
  `cerastes_reads` of a node's payload member or of a place reached through it (`cerastes_owns(e->rec)`: decision 0055
  item 3's closure reaches it, no consumer; Audit P, session 3; still ACCEPTED, sound in re-read P's probes and pinned:
  `cerastes_owns_block` and `cerastes_live` of an open node's payload member in a loop invariant, which the owner kept
  accepted in session 4, Q-s4-1); a marked owning member of a node; every form 0071 sends to M8 for a list, now for
  any node (named objects, `owning` variables, parameters and results, getters and `pure` functions, a measure beside
  another component, markers and `restrict`, the vlibc spelling, `--strict-owner`); a function's instance measure
  whose instance its `requires` does not hold, or on a function in no recursion cycle, or beside another `decreases`
  clause or component; a recursion cycle that mixes instance measures with integer ones; an
  instance in a `requires` beside a block site over the result in the `ensures` (0069 item 4, per contract: the page
  tells users to write the result as an instance); an argument or assignment target beyond item 11's two forms, and
  item 11's store whose call comes from a macro expansion and its argument spelled through a macro body; D7's
  hand-over of a variable the loop neither holds nor declares; D6 for a structure with two or more link leaves, and
  for a holder the function holds otherwise than by a `requires` site (both stay
  `lifetime` when the leaf is not null at
  the load; Audit L, session 2: a holder whose leaf is null verifies, the load's row being trivially true).

**Listed limits** (not rejected; each pinned as it behaves; fail closed; S13 lifts two of them in part: items 17 and 18): 0071's, now for every node (Q-3's
dereferences; more than one node open at a hand-over; reads inside an instance; a walk that keeps its list; D5); a
`return` inside a loop (S12); a recursive call on a subtree the function wrote and folded back, or on a subtree a call borrowed (handed over and
received back) before it, may report
`termination` (the nested fact is per snapshot: pinned if a test meets it, M4.5f3); `cerastes_owns` or `cerastes_reads` of the
object a node's payload pointer points to, written as a dereference in a contract (`cerastes_owns(*e->val)`), is not refused
at its line but fails closed: `permission` at the contract (re-read P, session 3; M8 with the other payload atoms); and so
does a call into the recursion
cycle from a loop of a function in that cycle, over a node the loop reached (Audit C, session 3: the iterative
`items_dispose` calling `folder_dispose(i->sub)`; the loop's measure is its own instance, and the nested fact from the
function's entry instance does not reach the nodes of later iterations: M4.5f3; write the walk as recursion).

**Inside the row:** a form a later part builds is refused until its part lands, with a message naming the part, and
gets no pin before then.

## Facts and the branches taken

Each probe and spike of the plan's §2, its outcome (P90 in `internal/il-inventory.md`, chapter M4.5f5; S59's
fixtures `tests/viper-smoke/memory/s59_*.vpr`, written in the emitted style of the baseline at `acb6ecc1`, with the
pinned Silicon and `--exhaleMode=2`; reports `build/m4.5f5/s1/il-analyst-report-1.md`, `-2.md`), the branch taken and
the item it revised. An outcome outside its
table stops the session and asks the owner. S59's second group ((m), (n), (p), (l) and their rows of (c)) ran beside
Part A (session 1; report `build/m4.5f5/s1/il-analyst-s59b-report-1.md`) and amends item 14.

| Row | Outcome | Branch taken | Item revised |
|---|---|---|---|
| P90 (a) the fields of (T), (F) in both orders, (E) | every owning member carries `cerastes::owning` on its field, its type a pointer to the structure as written, in both modes and both declaration orders; a forward declaration makes no second type entry | Expected | 1 (none) |
| P90 (b) the function measure and the result instance | no diagnostic from EDG or the annotation checks in either mode; the trees `eok_lor(eok_eq(t, 0), call cerastes_owns_block(t))` and `eok_land(...)` with `r != 0`; the back end refuses today, naming M4.5f5 | Expected | 5, 10 (none) |
| P90 (c) `tree_dispose(t->left)`, `t->left = tree_insert(t->left, v)` | the argument a bare `eok_points_to_field(t, left)` with no conversion node; the store an `eok_assign` of that selection and the call, in both modes | Expected | 11 (none) |
| P90 (d) `port.md` natively | clean in all 24 compilations (3 programs, C23 and C++20, clang 21 and gcc 16, `-fsyntax-only` and `-O2 -c`, `-Wall -Wextra -Werror -U__CERASTES__`) | Expected | Context (none) |
| S59 (r) recursion | (T)'s three functions as methods with `decreases PL_tree__0(p_t)` and the descend loop with `decreases PL_tree__0(v_t)` verify with no `import` (11 to 20 s); the calls on `t` itself and on a fresh node each one `termination.failed` at the call; a call on a parameter `q` with `q != NULL && q != t` that holds no unit: the fold on demand's token row alone (the first twin, without that `requires`, also recursed on `t` itself when `q == t`: three real errors, a mis-designed twin); a second call on a subtree a first call consumed: the token row and `termination.failed` at the one call | Expected (the unheld twin corrected) | 10 (a sentence on a consumed subtree) |
| S59 (t) the tree as data | a leaf folded with two empty instances verifies; `left == right != null` fails the sibling row alone, and without the row Viper's own `fold` fails; a site over a tree node at a call and a return verifies, `a == b != null` fails the pair row alone; two empty trees at a call, a return and a loop's entry and back edge verify, `a == b != null` fails the pair row alone at each; without the pair row, and without the second instance's null fold, the call fails in Viper's own precondition | Expected | 6, 8 (none) |
| S59 (c) feasibility of (r), (t) | every marker fails: 35 over (r)'s methods and loop, 32 over (t)'s contracts and loop, each link null and not (each marker in a branch on a fresh Boolean: a failed `assert false` ends its path); the controls (`r != NULL` with `r == NULL`) verify | Expected | 4, 5, 6 (none) |
| S59 (m) (F): mutual predicates, mutually recursive disposers | `PL_folder` and `PL_item` nest each other; the two disposers with implied instance measures, `folder_add` by its site and `folder_wrap` with its written fold verify with no `import`; a recursive call on the same instance and a call into the cycle on a fresh folder each one `termination.failed` alone; a missing `items_dispose(i->next)` fails at the leak row; `folder_wrap` without its written fold at the held row | Expected | none (a site states every cell's flag, as 0055: the first copy of (t)'s tree site, with the links' flags only, failed; `s59_t_site.vpr`'s verdicts are pair rows and unaffected) |
| S59 (n) a link into another cycle | `shelf` over a plain `entry` list: two instances of two predicates in one `requires`, the loop that hands each shelf's entries to their disposer, verify; a shelf freed with its entries owned fails at the back edge's leak row; `main` dropping an entry list at its end leak row | Expected | none |
| S59 (p) (E): payloads | the payload clause, `entry_push`, `entry_pop` and the dispose loop (`decreases PL(e)`) verify; each twin one error at its row: the record not freed (the back edge's and the end's token rows), never written (the cell's value row), shared by two entries (the second hand-over's payload token row), two payloads of one node sharing a block (the payload sibling row; without it Viper's own `fold` fails) | Expected (the loop, not recursion) | none |
| S59 (l) items 13 and 14 | item 13: the loop that tests `s->head` verifies with the liveness-only place, alias guard and not-lost row; freeing the head fails at the token row; a local copy of the leaf in a loop that does not load it stays `lifetime` (in the hand-written fixture; the tool, at Commit 2 already, frames such a copy as an ordinary heap place and verifies it, soundly: Audit L, session 2; the tool also reports a loop that frees or stores into the head with several rows, the first at the head's load); item 14: a holder created, filled and disposed per iteration verifies, not disposed fails at the back edge's token row; a node the loop holds handed to `node_free` by its site (after `n->next = NULL`) verifies only when the call's fold over the null leaf makes its own empty instance first (without: `termination.failed` at the loop); without the detach, the liveness row at `n = next` | Expected, with item 14's fold amended | 14 |
| S59 (c) feasibility of (m), (n), (p), (l) | every marker fails: 29, 31, 23, 4 and 19; the only silent ones are controls a contract or a guard excludes | Expected | none |

## As built (sessions 1 to 4: Step 0, Parts A, B, L, C, P and D, the owner's three items; the row's close)

- **Status line.** Items 1 to 16 are built as stated above, with each amendment the status header lists; every form
  of "Not built" is refused at its C line and pinned with its home; every "Listed limit" is pinned as it behaves. No
  wrong program that verifies is known after the audits of the four sessions (session 1: A1, A, AL and their re-reads;
  session 2: B, BL, L, LL and their re-reads; session 3: re-reads I1 and I1b, Audits C, CL, I3, P, PL and the re-reads
  C, P, PL; session 4: Audit D), each gap they found closed fail closed. Reports: `internal/pending/m4.5f5/s1/audits/`,
  `s2/audits/`, `s3/audits/`, `s4/`.
- **Commits** (branch `m4.5f5`): Step 0 `6ed079d2` (this record filed), `1372eb6f` and `00cc1cc8` (spike S59's fixtures,
  `tests/viper-smoke/memory/s59_*.vpr`), `6be069cb` (S59's second group into this record); `3c399b55` Commit 1a (the
  plumbing, behaviour-neutral); `bc02be0c` Commit 1 (Part A: trees as data); `b84b0f66` Commit 2 (Part B: recursion,
  the result instance, item 11); `d593b490` Commit 3 (Part L: items 13 to 15); `dbe90d62` the owner's item 1 (a void
  call through a function-like macro, decision 0069's reader, outside this record); `517e4d77` Commit 4 (Part C: mutual
  cycles, links into another cycle, item 11 through a holder); `e3ce20d3` the owner's item 3 (item 13 for nested
  loops); `ec9ae6dc` Commit 5 (Part P: payloads); Commit 6 (Part D), the commit that accepts this record.
- **Part D** (Commit 6, session 4): the consumers of the plan's §1 as tests: (T) `tests/memory/own_tree_bst.c` (port.md
  verbatim), (F) `own_nodes_folders.c` and (E) `own_payload_records.c` (filed in session 3 under these names, not the
  plan's `own_tree_folders.c` and `own_list_records.c`; each body is port.md's verbatim), each with its twins of the
  plan's five kinds (nine new in session 4, the rest from Parts B, C and P); 14 doc examples; the pages: Memory's "A
  structure that owns more of its own kind" (`#owning-lists`: nodes, links, payloads, the call forms through a holder,
  two examples), Annotations' function measure over nodes (`#lists-fold-unfold`, the written measure's example), the
  termination, permission and leak entries of Error messages, Verifying's implied recursive measure, and the tutorial
  chapter "A tree that owns its subtrees" (`tutorial/trees.adoc`). In `src/`: no new semantics; 36 refusal texts that
  said "a list or a tree" name any node (Audit C note 4); the two refusals of `cerastes_owns`/`cerastes_reads` of a
  payload member no longer say "no atom names it" (the owner kept `cerastes_owns_block` and `cerastes_live` of a
  payload member in a loop invariant accepted, session 4); the reader's payload agreement net and `check.cpp`'s
  payload backstop rewritten into a positive form (an integer, `bool` or pointer member; they differ from the old
  negative form only on a `void` member, which the front end and the reader refuse first); a VIR self-test case pins
  the payload's loop texts. Proofs: every existing Viper file and map byte-identical (9,922), the rejection corpus
  unchanged in tag and line, its texts changed only as listed (`internal/pending/m4.5f5/s4/d1-text-diff.txt`).
- **Audit D** (session 4) found no blocking item; its should-fix 1 added the pair that pins `cerastes_live` of a
  payload member in a loop invariant (`tests/memory/own_payload_loop_invariant_live.c` and its twin). Its should-fix 2,
  pre-existing and fail closed, is not fixed here: a recursive call that passes, in the measured position, an instance
  not nested in the measured one while the measured node is open (`tree_both(u, t->left)`) reports the right
  `termination` at the call and also an unmapped Silicon error at the method's `decreases` clause (the plugin's read of
  the caller's measure; exit status 3, never "verified"). Mapping it adds a row to every instance measure's map; it is
  left to M4.5f3 (`internal/notes/m4.5f.md`; the reproducer `internal/pending/m4.5f5/s4/probes/P3_both_swapped.c`).
- **The row in numbers:** 429 test and example files added and 13 retired (the Flips F1 to F5 and the owner's rule for
  the row, each replaced by a positive and a twin), 53 of them Viper smoke fixtures; four sessions, the plan's "four,
  likely five".

## Consequences

- A structure on any cycle of owning members is owned through its members, as a C programmer writes it; a tree is
  walked by recursion, its measure implied by its contract.
- The pair row between two node instances no longer reports two empty instances: record 0071's listed false alarm is
  lifted.
- A user's predicate keeps record 0070's shape (question 565): the new shapes are cerastes's own predicates only.

*2026-12-23, amended by 0038's S12 amendment (item 7a): question Q-4's row S12 is this amendment; "Listed limits" — "a `return` inside a loop (S12)" is lifted by its lowering's commit.*

## Amended by S13

Filed 2026-12-24, before the code (invariant 6), from the plan's §2 (`.claude/plans/s13-deeper-folds.md`, approved by the owner on 2026-12-24; his answers 1200 to 1203 and the planner's 1204 to 1207, `internal/questions.md`); read by the advisor before it was filed (his report 1: (C2) for payloads, the reason in "Why it is sound"); revised only by the tables below and by the audits (F, FL, U). Spikes and the programs they ran: `internal/pending/s13/planning/`. Item 17 is Part F
(Commit 1), item 18 Part V (Commit 2). No new category, no new tag, no `inhale`, no axiom; no row that exists today changes its condition.

17. **The fold on demand closes every open node below the one handed over** (amends items 8, 14 and 15; 0071 item 8, whose fold went one node deep).
    - **Openers.** `open_nodes(f)` counts the nodes a function can have open. For each pointer variable `v` to a node (a parameter's copy, a local, a local the reader made) that (i) an `unfold` statement of `f` names, inserted or written, or (ii) is a parameter on which `f`'s `requires` has a block site, or (iii) takes its value from a call whose
      `ensures` has a block site over the result: the number of its definitions (a parameter's entry, an initializer, an assignment), where a definition inside a loop whose body also calls `free(v)` counts nothing; at least 1. Plus one per (iv) store of a call's result into a link (`n->next = calloc(...)`), and one per distinct chain prefix of item 18 (none before
      Commit 2). It is counted over the whole body, with no flow analysis. **It has no soundness content:** too low, a hand-over reports what it reports today; too high, a guard is evaluated for nothing.
    - **Depth.** `d` = `open_nodes(f)`, at least 1, and at most 8 where every node predicate the hand-over can reach has one link, 4 where one has two, 3 where one has three, 2 where one has more (at most 15 blocks at a hand-over of nodes with up to three links). With `d` = 1 the Viper is that of items 8 and 14, byte for byte, but for the rows of (C2, payloads).
    - **Viper.** In the fold on demand over `a` with depth `d` > 1, after the block's rows: for each link in member order the fold of its empty instance (item 8's) and right after it, with `V` the link's value and `D` its flag cell, the nested block
      ```
      if (((((a != null) && (perm(V) > none)) && D) && (V != null)) && (perm(Q(V)) < write)) {
        <per block site `q` of the clause list: assert (V != null) ==> (block_of(V) != block_of(q))>
        <item 8's rows and `fold acc(Q(V), write)`, over V, with depth d - 1>
      }
      ```
      (`perm(V)` is the permission of the link's cell.) **(C1) The rows of the links stand after all of these:** per link the held row and the liveness row, then the sibling rows, the payload rows and the `fold`, as item 8 has them. A nested fold of one link can consume the instance that another link needs (one closed node under two parents of different levels:
      `programs/levels_shared.c`); a held row that stood before it would have passed, and Viper's own `fold` would have failed. **(C2) The separation rows (0071 item 4) are repeated at every level,** against the same sites: those of the callee's `requires` at a call, of the `ensures` at a return; a loop's invariant has none beside an instance. A node reached two
      links below the list that is also handed over by a block site of the same clause list (`both(s, n)`, `n` the second node of `s`: `programs/site_deep.c`) would be folded away, and the next guard would read a cell that is no longer held.
      **(C2, payloads)** At every level of a hand-over, the root included, at every depth `d` (at `d` = 1 too since S14, question 1208), behind the payload rows and their sibling rows and right before the `fold`, the same row stands for each payload `m` of the node `V` that is folded, in member order, against the same sites: `assert (V != null) ==> ((V->m != null) ==> (block_of(V->m) != block_of(q)))` (`permission`): a block that the clause list also hands over by a block site
      (`take(s, r)`, `r` the record of the list's second node) would be folded away with the node. No other site can stand beside a list (0071 item 4: an unguarded plain block site over a parameter or the result). (Audit F: the row first stood in the nested blocks only, and the record of the FIRST node, handed over beside its list while a second node was open, went from `permission` to Silicon's own failure.) Until S14 the row stood only where `d` > 1: with `d` = 1 such a record was a false `lifetime` at a call and Silicon's own failure (exit 3) at a `return`. The owner had it repaired (questions 1208 and 1415; S14's Commit Q): it is `permission` at both.
      `D` is there because a link that was never given a value is one error at that line, not five. A hand-over of the literal `NULL` gets no nested block. The empty instance that items 6 and 14 make first stands at the root only.
    - **No row's condition changes,** and with `d` = 1 no row's place. So a fold that was not justified still fails at a row in source terms, and Viper's own `fold` stands behind every row (`internal`). The order at a hand-over is unchanged: separation rows, every fold, the instances' rows, the leak rows at the end. A return's landing (0038 item 7a) has the same block.
    - **Texts.** A nested row reads as the root's does, over the longer path ("`f` returns without owning the whole allocation `s->head->next` points to"). The held row's advice stands only at the last level: "cerastes folds one node back" for `d` = 1 (0071's text), "cerastes folds <d> nodes back here" for more, each with "write `CERASTES_FOLD` for the nodes beyond"; at the
      levels above it the row ends after "owns". The block rows of a call and of a loop (item 15) say "cerastes folds the open nodes back on demand" where `d` > 1, in place of "cerastes folds one node back on demand", and "folding it back needs" in place of "folding one node back needs".
    - **A written `CERASTES_FOLD` stays one node deep** (question 1204): it closes exactly the node it names (item 8).
    - **A listed limit:** after a call that takes the list of `n` and gives it back, an open `m = n->next` is inside `n`'s list again, so a later `m->value` is `permission` at that read, and a use of the pointer itself (`m == NULL`, a copy of `m`, `m` as a plain pointer argument, also of the very call that takes the list: `peek(s, m)`) is `lifetime` (before S13 the call was refused; a written fold of `m` gives the same); `n->next->value` or a new load mends it. The read, the test `m == NULL` and `peek(s, m)` are pinned.
    - **Why it is sound.** A `fold` exchanges what the function holds for an instance of the same things; the guards decide only whether it is tried. Only nodes below the one handed over are folded, so a node that is not reachable from it stays open and is a leak where it was one. No node is folded while it is open above: the first such fold would need the instance of its own link on that path, a node also open above, whose guard found it not held. So a cycle ends at a held row at every depth, and no guard or row reads a cell that a nested fold consumed. A `fold` gives Silicon's termination plugin no nested fact (only an `unfold`
      does), so this item gives a measure no new fact.
18. **A node reached through links is opened** (amends item 9; 0071 item 6; in the condition and the `for` step of a loop that keeps its structure too: record 0077 item 10, S14).
    - **A chain** is `r->m1`, `r->m1->m2`, ...: `r` a node variable (item 9's) and `m1` a link of its node, or `r` a holder variable (item 11's) and `m1` a link leaf of its structure; every later `m` a link of the node before it. A cast to a pointer to the node's own structure, with or without `const`, is no step of its own: the VIR does not keep it, as for a variable.
    - **Which statements.** 0071 item 6's (an expression statement, a declaration, a `return`, a `check`, an `if`'s condition, a ghost statement) and, new, the condition of a `switch` (question 1203: `switch (n->value)` opens `n` too), where the statement reads or writes through a chain (`chain->x`, `*chain`) or passes one to a parameter that carries an atom, of a function
      whose contract holds no instance (`free(t->left)`; for a call whose contract holds one, item 11's local serves an argument of one link, `v->m` or `s->m`; a longer chain there stays refused).
    - **What is inserted**, before the statement: the root's own `unfold` when it is a node variable (0071 item 6's), then one `Unfold` per prefix of the chain, shortest first, each prefix once per statement, flagged `inserted`, over the instance whose argument is the chain.
    - **Viper**, no row, for the prefix with value `Vi`, cells read left to right so that no guard reads a cell that is not held: `if (r != null && perm(V1) > none && V1 != null && ... && perm(<first link cell of Vi>) == none && perm(Q(Vi)) >= write) { unfold acc(Q(Vi), write) }`. The rows of the statement are unchanged and report a null link, a missing node or an unset
      value as before.
    - **Loops** (`do { } while (0)` is none: 0071 item 6). A chain that starts at a node variable is opened anywhere the variable itself is (its own `unfold` makes the loop a predicate loop already). A chain that starts at a holder is not opened inside a loop, nor in a lemma, which may hold no `unfold` of a node (0074 item 16 (f); question 1212: a lemma that reads `s->head->value` under `cerastes_reads` atoms stays accepted). The condition of a `switch` inside a loop opens a variable, or a chain that starts at it, only when the innermost loop's
      invariant holds the instance over that variable (anywhere else a loop that is accepted today would be refused: `programs/loop_switch.c`; question 1207). So **no loop becomes a predicate loop by this item.** The reader keeps a stack of the loops around a statement with the variables whose instances each invariant holds.
    - **A listed limit** (*until S18; since then only where item 19 puts no condition: `negative/own_via_cond_limit_memory.c` and its neighbours*): a chain is read under a condition that is false (`have && n->next->value > 0`) while its link has no usable value (never written, or its node was freed). The guard stands before the whole statement and does not know the condition; the link's value is arbitrary there and may equal another list `o` that the function holds, and the guard then opens `o`. A hand-over closes it again; a written `CERASTES_UNFOLD` or `CERASTES_FOLD` that needs `o` closed is `permission`, and its text names `o`, not the link (a correct program, accepted before S13; question 1210, Audit U). Write the link when the node is made (`n->next = NULL`), or put the read into an `if` of its own (`if (have) { v = n->next->value > 0; }`). The link's flag in the guard would not help: `malloc` says nothing of its value. The condition in front of the guard: item 19 ("Amended by S18", built by its Commit 3).
    - **Why it is sound:** as 0071 item 6: an `unfold` exchanges a held instance for its body, and the guard decides only whether it happens.

**The lint** (0067; amends item 16; default deny, positive identification). A link path of any depth over an identifier; item 17's nested block in exactly its place (right behind the empty instance's fold of its link and before the held row of any link), its head built from the outer argument, the link and the pointee's predicate, its body read by the rule of the fold on demand
itself, recursively, at most 8 levels; item 18's `if` built from its path, over a root that is a variable of the method, in a loop only over a root the innermost loop holds or declares; no nested block over the literal `null`. The plain block site of another parameter or of the result may stand beside the units of a clause list (0071 item 4; `take(s, r)`), read cell by cell, and only where no member of its structure is a pointer to a structure: a holder whose unit was dropped is no such site (Audit FL). The checks of the position map's `fold.failed` and `unfold` entries read an argument of any depth. The presence of the rows stays with `viper_mutate.py`,
as in item 16.

**Not built** (each keeps today's outcome, pinned; home M8 unless said): folds or unfolds inserted for a user's predicate (question 1200); a chain that starts at a holder inside a loop or in a lemma, at a global, through a holder in a holder (`a->s->head->value`), through a conditional or a comma expression; `&n->next->value`; a chain in a loop's condition or step (refused as before when it
starts at a node variable); a node variable assigned in the statement that dereferences it (0071, "Listed limits"); a `switch` in a loop beyond item 18's; a chain read in an argument beside a list (`stack_push(s, s->head->value)`: 0076 item 20 refuses a read through an `owning` member there); a link passed to a function that takes the node by its block site as a non-null pointer
(`node_free(t->left)`: the `unfold` would stand before item 11's local); a chain of two or more links as the argument of a call whose contract holds an instance (`tree_dispose(t->left->left)`), and such a call's result stored through one (`t->left->left = f(...)`): refused as before, item 11; a contract or an invariant that reads inside a list; a hand-over deeper than item 17's cap; a written fold that goes deeper than its node (question 1204); walks that keep their structure (S14: record 0077). **Listed limit, reached by more programs:** `termination` after a write into a node that is folded back in a loop or
before a recursive call (0071's D5; `own_list_limit_loop_write_refold.c`, `own_tree_rec_limit_borrow_then_recurse.c`): a deeper fold can reach that false alarm where `permission` stood before.

| Table | Question | Expected; else |
|---|---|---|
| T-F (before Commit 1's code) | which programs have `open_nodes` ≥ 2, from the frozen base's VIR | the planning's 85 C23 programs, plus those that (ii) to (iv) add; a positive among the additions is run in Silicon before its commit |
| T-V (before Commit 2's code) | the VIR of each form of item 18 in C23 and C++20, and which loops `is_predicate_loop` names before and after | chains of `Deref(MemberAddr(...))`; no loop of the corpus, and not `programs/loop_switch.c`, becomes a predicate loop; else the advisor |

### As built (S13)

- **Status line.** Items 17 and 18 are built as stated above; every form of "Not built" keeps its outcome and is pinned; every listed limit is pinned as it behaves, but the caps for three and more links (the self-test pins their text only); the `return` half of question 1208 (exit 3 then, which a test cannot expect) was repaired by S14's Commit Q and has a test. No wrong program that verifies is known after the audits (F, FL, U and the re-reads 1 and 2, all Opus by the owner's answer 1202; one Fable read of the whole diff is owed before M4.8). Reports: `internal/pending/s13/s1/`.
- **Commits** (branch `s13`): Commit R `6d1f43fef3` (this text filed), Commit 1 `ef2ed86763` (item 17), Commit 2 `ef4b2dabc1` (item 18), Commit 3 (Part D: this section, the notes, four must-fail tests from the mutation lane).
- **What the audits changed before a commit.** (C2, payloads) stands at every level where the depth is more than one, the root included (Audit F: with the row in the nested blocks only, the first node's record beside its own block site went from `permission` to Silicon's own failure). The lint admits a plain block site beside a list only where its structure holds no pointer to a structure (Audit FL).
  A holder's chain is not opened in a lemma (question 1212). The flag cell stays out of item 18's guard (Audit U showed that it mends nothing: question 1210).
- **Tables.** T-F: 98 programs with a depth of two or more, the same in C23 and C++20: the planning's 85, less 2 (a definition beside `free(v)` in a loop counts nothing), plus 15 by openers (i) to (iii). T-V: every chain is `Deref(MemberAddr(...))` in both modes; no loop of the corpus changes its kind; four existing programs change.
- **Proofs.** An inverse transform (`internal/pending/s13/s1/tools/unnest.py`) takes the nested blocks and the inserted `if`s out of every changed file and gives the old text byte for byte, maps too (but for three doc examples whose source lost its written fold); the outputs of 5,880 rejection runs are identical; the VIR self-test has 35 lowering cases and 8 rejection cases more.
- **Time.** Of 38 changed positives one takes more than 1.18 times its old time: `own_tree_two_children.c`, 5.6 to 7.5 s (question 1209). The cost is the number of checks in the nested blocks, not the guards. The double rotation takes 48 s with no fold written (`tests/long/`).
- **Rows and their tests** (item 16; the mutation lane over Part F's must-fail tests): every kind of nested row (separation, payload separation, token, cell, value, liveness, held, sibling; the payload's flag and liveness) is killed by a must-fail test that expects it. Without a test that fails alone: the offset-0 rows (the store's check stands in front), the payload's block and cell rows (its liveness row fails with them, same category) and the `internal` rows. Levels 3 to 8 and
  the four places (a call, a return, a loop's entry and back edge) come from one recursive emitter; not every level at every place has a test of its own. Item 18 adds no check row (the mutation lane over Part V: with an inserted `unfold` over a chain dropped its positives fail with `permission`; with the guard's `perm(Q) >= write` dropped two programs end in exit 3 and none verifies; with its cell test dropped nothing changes, as Audit B found for a variable (0071 item 6)).

## Amended by S18

Filed 2026-12-27, before the code (invariant 6), from the plan's §2, "U" (`.claude/plans/s18-header-contracts-and-guarded-links.md`, approved by the owner on 2026-12-25; question 1210, his (b); his answers 1700 to 1704; the planner's 1712 and 1719, `internal/questions.md`); read by the advisor before it was filed (his report 1: no soundness content, two wordings); revised only by the tables below and by the audits (U, UL). Built by S18's Commit 3 (its session 2). It amends item 18 and takes the place of its "listed limit". No new category, no new tag, no `inhale`, no axiom; no row changes its condition.

19. **The condition of a read stands in front of the chain's inserted `unfold`.**
    - **The condition.** For each chain prefix that item 18 opens in a statement, `C` is the disjunction, over every place of the statement for which item 18 opens the prefix (it reads or writes through the prefix or a longer chain through it, or passes one to a parameter that carries an atom), of the conjunction of what the place stands under: the left operand of an enclosing `&&` (true), of an enclosing `||` (false), the condition of an enclosing `?:` (true in its second operand, false in its third), and the conditions of the `If`s that the reader's own lowering of such an expression made. A place under none of these makes `C` absent. A prefix met again merges its conditions.
    - **Where** (question 1738; Audit U, 2026-12-27, with counsel). Only in a function whose body holds a written `CERASTES_FOLD` or `CERASTES_UNFOLD` of a node predicate (`cerastes_owns_block`): in every other function no step has a condition, and the text is item 18's byte for byte. The false alarm arises only at such a statement: every other user of a list instance folds on demand first (a call, a lemma call, a `return`, a loop's entry and back edge, a walk's step), and a store, `free`, a comparison, a liveness row and a leak row take an open node as well as a closed list. A user's predicate nests no node predicate (item 2), so its fold needs none closed. A condition elsewhere would only cost: the later uses below in ordinary functions, and time (reads of a tree under six different flags: 128 s without, no verdict in 280 s with it). *One exception, by reading of `fold_depth`:* a function that already has as many nodes open on one path as the fold on demand closes (item 17's caps: 8, 4, 3, 2) can still meet the alarm at a hand-over, without a written step; as before.
    - **What qualifies.** A conjunct is kept only if it is built from integer, boolean and null constants, plain locals and parameters (scalar, automatic, not address-taken, not `volatile`, bound to no reference, captured by no lambda, not `owning`, not marked as a reference to uninitialized memory, not frozen (record 0078), not zero-filled, no compound literal, **neither written, by a ghost assignment either, nor declared anywhere from the inserted step to the end of the statement's own expression**: for an `if` or a `switch` its controlling expression, not its branches), `!`, `&&`, `||`, `==`, `!=`, `<`, `<=`, `>`, `>=` over integers, and a pointer local against `NULL`. Any other conjunct is dropped, which only weakens `C` toward item 18's text. No division, shift, call, memory read or pointer ordering: `C` is total in Viper. (*Table T-U1, 2026-12-27:*) with these go what the front end writes around them and what keeps the mathematical value: the truth value of an integer or a pointer local (`have`, `p`), `==` and `!=` of two truth values, the negation of an integer constant that stays in its type (`k > -1`), a conversion between integer types where every value of the source is one of the target (the lowering writes no `conversion` row for it either: `char`, `short`, an enumeration in `int`), and the conversion of an integer constant that the target holds (`u > 0`). A narrowing, a change of sign of a variable, a floating type: never. A ghost local is a Viper local like any other. A conjunct that is itself an `&&`, or an `||` under a negation, is split before it is judged, so that `a && n->next->value > 0 && n->next->next->value > 0` keeps `a` for both prefixes. A conjunct that only says that the chain's own root is not null (`n != NULL && n->next->value > 0`) is left out: the guard begins with `r != null`, so the two texts mean the same, and a program without another condition keeps item 18's.
    - **What is emitted.** The inserted `Unfold` of a chain prefix carries `when` (absent: item 18's text byte for byte) and the extent of its statement (how many VIR statements behind it belong to the same source statement, and a flag where the last one counts by its controlling expression only: `if (have && n->next->value > 0) { have = 0; }` keeps its `C`), so that the checker can judge the range. The lowering writes `when`, without rows, as the first conjunct of item 18's guard: `if (C && r != null && perm(V1) > none && ...) { unfold acc(Q(Vi), write) }`. `C` is a field of the `Unfold`, never a VIR `If` around it. Statement forms: all of item 18's.
    - **The checker:** `when` only on an inserted `Unfold` of a chain, in a function whose body holds a written step over a node predicate, of type `Bool`, built by the list above, none of its locals address-taken or written in the range. **The lint** (default deny): the chain guard's head admits one leading conjunct made only of the method's `v_<name>__<n>` variables, integer literals, `null`, `true`, `false` and the operators above: no field access, no `perm`, no application.
    - **Why it is sound.** As item 18: an `unfold` exchanges a held instance for its body, and the guard decides only whether that happens; `C` is read without rows from Viper locals, so it assumes nothing whatever its value.
    - **What can newly fail, in a function with such a written step.** Not a place that the step guards: by the range rule `C` has the same value at the step and at every such place. **What does: any later use of the chain's node that opens nothing itself** and found it open on every path. Known, each where `C` is false (Audit U, U-2): a written `CERASTES_FOLD` of the node, a read through a form that item 18 does not open (`(*pp)->value`, `(c ? n->next : m)->value`, a `switch` over `m->value` in a loop that does not hold `m`), a loop whose invariant, and a call or a lemma whose contract, reads the node by an atom (`cerastes_reads(s->head->value)`): `permission`; `&n->next->value`, stored or passed: `null-dereference` and `permission`; a comparison of the link with another pointer than `NULL` (`n->next == m`), in the same statement too: `pointer-comparison`; a pointer loaded from the node before a written fold of the node above it, and used behind the read: `lifetime`. A listed limit, pinned by the fold, the address, the call and the comparison forms (the loop, `lifetime` and the unopened reads were run by Audit U and its re-read, not pinned), on the page with its way out (neither a written `fold` nor a written `unfold` in the function, since cerastes places both itself; or the use under the same `if`). `free`, a callee's block site and a `return` open what they need themselves.
    - **Not built** (each keeps item 18's text, home M8): the condition for the root variable's own `unfold` (0071 item 6: an unset variable starts at `null`; the freed and the unassigned forms verify; **one form does not** (table T-R, question 1737): a variable that holds the other list itself where the flag is false, `n = o; if (have) { n = malloc(...); ... } v = have && n->value > 0;` and then a written `CERASTES_UNFOLD` of `o`: `permission` on a correct program, older than S13, also where the read goes through a link of `n`; pinned with its way out, the read in an `if` of its own), for a kept walk's head and step (0077 item 10), for the `unfold` before a hand-over (question 1421), and for a condition that reads memory or a local written in the statement, `have = have && n->next->value > 0` among them (pinned as it behaves).

| Table | Question | Expected; else |
|---|---|---|
| T-U1 (before the code) | the VIR of `a && chain`, `a \|\| chain`, `c ? chain : 0`, nested, one prefix read twice, in an `if`, a `return`, a `check`, a call argument, a `switch`; `x = 1, y = x && chain` and `int k = 1, v = k && chain;` | `C` computable where `list_derefs` runs; the comma form drops the written local; the two-declarator form keeps `k`, whose declaration is a statement of its own in front of the step (measured 2026-12-27; the plan had expected it dropped) |
| T-U2 | the 55 chain programs: which Viper changes; the pin's Viper with `C` in front in Silicon, and with `assert false` behind it; every test and doc example with a written fold or an `&chain->x` behind a read under a condition | three programs change, verdicts kept but the approved flip (question 1703: `own_via_limit_unset_link_written_unfold.c` to `verified`); verifies; fails; none relies on the opening. *Measured 2026-12-27:* as expected; after question 1738 two change (`own_via_unset_link_guarded.c` has no written step) |
| T-R | the root face: a freed node variable, an unassigned one, and a node parameter owned only under a flag | all verify; else counsel, then M8 or a question. *Measured 2026-12-27:* the first two verify; a node owned only under a flag is refused in a contract (0071 item 4); a fourth form, the variable that is the other list, is `permission`: M8 (question 1737) |

### As built (S18, session 2)

- **Status line.** Item 19 is built as stated, by S18's Commit 3 `6c152508db`: `Stmt::when`, `when_extent`, `when_head_only`, `Builder::chain_unfold_stmt`, `chain_condition`, `stmt_writes`, `holds_written_fold`, `Builder::settle_chain_conditions` (`vir.h`, `vir.cpp`); `split_condition`, `chain_when`, `WhenRange` beside `list_derefs` (`encode.cpp`); `chain_condition_rules` (`check.cpp`); `unfold_condition` (`lower.cpp`); the condition's grammar in `chain_unfold_problem` (`lint_viper.py`), with the mutant class `chain-condition`. Self-test: `selftest_cases111.inc`, 20 lowering cases and 46 rejection cases.
- **What the audits changed before the commit** (all Opus; `internal/pending/s18/s2/`). U and UL each found that the checker refused a condition on a step directly under a `case` label. U found what a condition costs in a function that needs none, which became "Where" (question 1738, with counsel). UL passed the lint. The re-read U-R of the fixes passed; from it: a test that keeps its condition through a written `unfold` alone.
- **Proofs.** Against the base `7069d73016`: 36,938 Viper files and maps, 2 differ (`own_via_unset_link_mended.c` in both modes) and the approved flip under its new path, each by the one conjunct (`uncond.py` takes it out and gives the base byte for byte); 11,734 self-test files, 6,932 refusals in lines and in raw text, 0 differ.
- **The one changed expectation:** question 1703. 46 test files are new or moved. A condition of `false` would pass the three programs that the plan named, so most new tests move a list's tail into the node behind the link, where the step must fire.
- **Left:** `internal/notes/m8.md`, "From S18 session 2" (questions 1737 and 1738 (c), the dropped conditions, time).

