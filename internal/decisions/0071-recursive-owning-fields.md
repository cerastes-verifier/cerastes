# 0071 — Recursive owning fields (M4.5f4)

- **Status:** **accepted** (2026-12-08, M4.5f4 session 3: the row done; see "As built" at the end). Filed 2026-12-07
  (M4.5f4 session 1, before code: invariant 6), written from the plan's §2
  (`.claude/plans/m4-5f4-recursive-owning-fields.md`, approved by the owner on 2026-12-07); to be revised only by P89's
  and S58's decision tables (below, "Facts and the branches taken"; `internal/il-inventory.md`, chapter M4.5f4;
  S58's fixtures, written under `build/m4.5f4/s1/s58/` and filed as `tests/viper-smoke/memory/s58_*.vpr` with Commit T)
  and by the audits (T; A1, A, AL; B, BL; C, CL; D). From its filing
  on, this record wins over the plan. Owner decisions (`internal/questions.md`, the block "The planning of M4.5f4"):
  - **Q-S2-1** (inline: "M4.5f4 and if it's too large a row of its own"): the two-chunk limit of record 0070 is fixed
    here (item 13), by Silicon's `--exhaleMode=2` for a Viper file that declares a predicate, spiked first (S58 (e)).
  - **Q-S2-2** ("Follow recommendation"): the lint's two open admissions are built in S9, not here.
  - **555** "Loop inside stack_dispose too": a predicate loop may stand beside `requires` block sites over parameters
    (item 11).
  - **556** "Both": `fold` and `unfold` are inserted by cerastes (one node deep, at a hand-over) and may be written
    (items 6, 8, 9).
  - **557** "Implied or written": the measure of a loop over such a list (item 10).
  - **558 to 560**: trees, structures that own each other and a node with an owned payload are wanted, as the new flat
    row **M4.5f5** right after this one; here they stay rejected, naming M4.5f5.
  - **561** "Build both as first approved": the fold on demand at a loop's entry and back edge (item 8) and item 11's
    relaxation over a user's predicate too.
  - **563** (M4.5f4 session 1, the owner, "Build it"): S58 found that a node whose owning member holds NULL cannot be
    handed over (the fold's nested row needs the null instance, which nothing made); the fold also folds the null
    instance below the node (item 8). Fail closed either way.
  - Settled by the planner with the advisor and after a cold read, for the owner's review: the design below; the
    narrowest forms and their homes ("Not built"); the listed limits; Part T's reach (only Viper files that declare a
    predicate).
- **Amends** 0055 items 2 to 4 and 11; 0069 items 4, 6 and 7; 0070 items 2, 4, 6, 7 and 10 to 13 and its listed
  two-chunk limit; 0013 items 1 and 3; 0038 item 10, 0047 item 4 and 0054 items 2 and 4 (a guarded block site over a
  list node in an invariant and a measure is an instance, not a site); 0067 item 15. No new category, no new tag.

## Context

Record 0055 made `owning` a property of a structure's pointer member: every atom that owns the structure closes over
its owning leaves with `L == NULL || owns_block(L)`, recursively, which needs the owning-field graph to be acyclic
(0055 item 2). So `struct node { CERASTES_OWNING struct node *next; int value; };`, the way a C programmer states that
a node owns the rest of its list, has been rejected at the field, its closure never ending. Record 0070 built
recursive predicates the user writes (`nodes(n)`), with `fold`, `unfold`, loops and measures over them. This record
joins the two: the rest of a list owned through a field is one instance of a predicate cerastes writes itself (the
**list predicate**), nullable and self-nested, on 0070's machinery. Its consumer is a stack with a header (`struct
stack { CERASTES_OWNING struct node *head; };`, create, push, pop, dispose with its loop, `main`; the plan's §1 and
`internal/pending/m4.5f4/planning/port.md`), written with no annotation but its contracts and its loop's invariant
`n == NULL || cerastes_owns_block(n)`. cerastes unfolds a node before a statement that dereferences it and folds one
node back at a hand-over; deeper, the user writes the `fold`. Facts: P89 (the IL of the new forms) and S58 (Silicon
on this record's Viper, written by hand in the emitted style), in `internal/il-inventory.md`, chapter M4.5f4; the
table at the end maps each outcome to the branch taken.

## Decision

1. **The field** (amends 0055 item 2). A structure `S` is a **list node** when it has exactly one `owning` member,
   that member's pointee is `S` itself, and every other member is one a read predicate's pointee may hold (0070 item
   1). Its `owning` member is accepted. Every other cycle stays `unsupported_annotation` at the field that closes
   it, naming M4.5f5 (a second owning member of `S`, a payload included; a cycle through another structure or a
   by-value member), with `check.cpp`'s backstop narrowed to match. A structure whose only owning member points to
   itself but which is not a list node because of another member (a pointer that is not a pointer to a structure,
   an array, a structure by value) is refused at that owning member, `unsupported_annotation`, naming M8, the home
   record 0070 gives such a member of a predicate's pointee; a non-owning link (`prev`) is accepted.
2. **The list predicate** (0070 item 2). When `struct_info` accepts a list node, the reader adds a predicate
   `Function` with no C definition: one parameter `p` of type `S *`, the block atom on it, `pbody` shaped, nullable,
   its nested instance itself over the owning member, no value clause; its position is the member's. It is added
   before any routine is encoded. Its Viper name has a prefix of its own, so the lint tells it from a user's
   predicate by name. Messages never show a name: an instance over `a` reads "the list `a` owns".
3. **What may hold a list.** A **list leaf** is an owning leaf whose pointee is a list node. Refused, each at its
   declaration or clause with home M8, in the reader with `check.cpp`'s backstop: every named object and every
   `owning` variable, parameter or function of §1's list, a `predicate` over such a structure (as today), a copy of
   one. So no code that walks owners by name ever meets a list leaf: each of the seven unbounded traversals of
   `owning.md` section 2 gets a guard that is an internal error.
4. **The closure** (amends 0055 item 3, 0069 item 4, 0070 item 4). For a list leaf `L` the clause after the atom
   that covers it is the **list instance over `L`**, in 0070 item 3's unit for a nullable predicate, and nothing
   below it is closed. It is admitted only where the source is an unguarded plain `cerastes_owns_block` site whose
   pointer is a parameter or, in an `ensures`, the result, in the contract of a function with a body; any other
   source that covers a list leaf is `unsupported_annotation` at the atom (M8), and so is a block site the user
   writes on a list leaf itself (0055 item 3's merging is not built for it: the site already includes its list).
   - Such an instance stands beside the block sites of its clause list: 0069 item 4's "every atom is an instance"
     is amended for it only, in the reader and in `check.cpp`'s `instance_rules`. A user's instance beside an atom
     and a permission atom beside a list instance stay refused, and so does a marker or `restrict` on a parameter or
     the result of such a contract (0069 item 4's rule, stated in the reader for the closure too). Why it is not
     0069's vacuity: the unit's liveness cell and the site's are two cells at `write`, so the blocks differ, and S58
     (c) shows each contract feasible.
   - **Rows at a call and a return**, after the rows of the block sites (0056 item 12's order): **a separation
     row** per list instance against every block site of its clause list, `a != null ==> block_of(a) !=
     block_of(q)` (`permission`), so that Silicon's own check never fails first; item 8's fold on demand; held
     (`permission`: "the call needs the list `s->head` owns, which this function does not hold"); the guarded
     liveness; `a != b` per pair of list instances, strict. The separation rows stand before the fold, which would
     otherwise consume a block a site of the same clause list covers (Audit A, SF1: a node handed over both as the
     list of `s` and as a block site failed inside Silicon); a node handed over twice is their C must-fail test. A leaf
     that is unset or not held at the hand-over fails its separation row too, beside the fold's own rows (one cause,
     two or three errors at one line; the re-read of Audit A, S2, accepted).
   - A pointer is keyed by its root and member path, never by `index` alone (`predicates.md` section 12, trap 3).
     Calls of such a function stand alone (0069 item 4's rule).
5. **The instance written as a site** (amends 0070 items 4, 6, 10 and 12). Over a pointer variable `v` to a list
   node, `v == NULL || cerastes_owns_block(v)`, in exactly this spelling (P88 (c)'s spellings of the null constant),
   is the list instance over `v`: as a top-level conjunct of a `requires` or `ensures` over a bare pointer parameter
   (0070 item 4 as built: no atom beside it), and of a `while` or `for` invariant over a pointer variable (0070 item
   10 as built). The conversion happens when the clause is read, before the atom rules. Over the result: M4.5f5. A
   bare `cerastes_owns_block(p)` over a list node in a contract is item 4's site (the node and the list its `next`
   owns).
6. **Access: the inserted `unfold`** (through a chain of links, and in a `switch`'s condition: record 0073 item 18, S13; in the condition and the `for` step of a loop that keeps its structure: record 0077 item 10, S14; before the rows of a `return`: the last bullet, S14). Before a statement (an expression statement, a declaration with an
   initializer, a `return`, a `check`, the condition of an `if`) the reader inserts, for each pointer variable `v`
   to a list node (a local or a parameter, unmarked, address not taken) that the statement's own expressions
   dereference (`v->m`, `*v`, `free(v)`, `v` as the argument of a parameter that carries an atom in the callee's
   contract), an `Unfold` statement over the list instance of `v`, flagged `inserted`.
   A dereference in a loop's condition or step: `unsupported_statement` at the loop (M8).
   - The statement kinds as built (session 2): an expression statement (a comma or conditional expression statement
     too, and `assert`), a declaration with an initializer (each declarator, C and C++), a `return`, a `check`, the
     condition of an `if` (an `else if` too), a statement in a `switch` body, a `for` initialization (the `unfold`
     stands before the loop); compound assignments, `++` and `--` dereference. A `do { } while (0)` is not a loop
     (`vir::LoopForm::DoOnce`, record 0014): the statements in it get their `unfold`s and it is lowered straight-line (Audit B, SF2).
   - It is a VIR statement, so `stmt_holds_fold`, `is_predicate_loop`, `writes_in`, `stmt_touches` and the checker's
     `fold` rules see it as they see a written one.
   - Viper: `if (v != null && perm(<the value cell of v's owning member>) == none && perm(P(v)) >= write) { unfold
     acc(P(v), write) }`, with no row (S58 (d): the cell-tested guard; the owning member's cell is held exactly when
     the node is open, in either position of the member). `unfold.failed` stays `internal`; an `unfold` through a
     pointer of unknown alias needs item 13 (S58 (d)).
   - Why it is sound: an `unfold` exchanges a held instance for its body; the guard decides only whether it happens;
     every later row stands unchanged. Audit B measured it (session 2): with the cell test, the null test or the
     instance test dropped, with the `unfold` always run and never run, no method that must fail came to verify; the
     cell test is kept as S58 (d) chose it (it keeps a path where a node's cells and its instance are both held, which
     no execution reaches), and no test depends on it; the instance test keeps errors in source terms.
   - **Before the rows of a `return`** (question 1421, the owner's (b), 2026-12-25; S14 session 2). For each block site
     `cerastes_owns_block(p)` of the function's `ensures` whose pointee is a node (record 0073 item 1), `p` a parameter (its value on
     entry) or the result (such a site is unguarded, item 4; any other that reaches the lowering is an internal error), the lowering writes the same guarded
     exchange over `p`, `if (p != null && perm(<the first link cell of p>) == none && perm(P(p)) >= write) { unfold
     acc(P(p), write) }`, with no row (`unfold.failed` is `internal`). It stands wherever the function returns, at each
     `return` (in its landing when the `return` stands in a loop, record 0038 item 7a) and at the end of the body: after the
     scope exits and after a kept walk's step and give-back (record 0077 items 5 and 7), and before the first row of the
     `ensures`' block sites; with several such sites one after the other, in the order of the `ensures`. The site asks for the node open and for
     the list behind it closed; a function that holds the closed list `p` owns (a walk gave it back, or a call took it and
     returned it) hands back what its `ensures` asks. No row is added, dropped or changed: what is missing after the exchange
     is reported by the rows that stood there. It is no VIR statement: `check_program` and the placement of give-backs do not see it. A site over a structure
     that is no node (a stack that holds a list) has no such line: item 8 closes its lists.
7. **Stores to the owning member** (amends 0055 item 4). For a list leaf the value rule's row is `x != null ==>
   ((offset_of(x) == 0 && <the token of x's block at write>) || perm(P(x)) >= write)`: "owning field `n->next`
   receives a pointer that is neither the start of a block the function holds nor a list it holds". No other row of
   `owning.md` section 11 is reached with a folded block (named owners are refused; `free` and a callee's atom get
   item 6's `unfold` first). A store through an alias of the member (`struct node **pp = &s->head; *pp = m;`)
   gets no value row, as 0055 item 4 has it for every owning field; the hand-over's rows report it.
8. **Hand-over: `fold` on demand** (amends 0070 items 4 and 10; every open node below the one handed over: record 0073 item 17, S13). Before the held row of a list instance over `a`,
   at a call, a return, a loop's entry and a back edge: `if (perm(P(a)) < write) { <the rows of 0070 item 6's fold>
   ; fold acc(P(a), write) }`. The rows speak of the hand-over ("`stack_push` returns without owning the node
   `s->head` points to"; "… while `n->value` has no value"; "… without holding the list `n->next` owns: cerastes
   folds one node back, write `CERASTES_FOLD` for the nodes beyond"). One node deep: the nested row is a plain held
   row. With `a` null the fold has no row, so a null instance is made wherever a hand-over needs one.
   - **The null instance below the node** (question 563). Before the nested row, when `a`'s owning member is held
     and holds NULL, the fold folds the null instance first (`fold acc(P(null), write)`, which has no row and holds
     nothing), so a node whose `next` was stored NULL can be handed over. A written `fold` (item 9) takes the same
     step: it is the same fold. Inside the fold on demand, after the block's rows and before the nested held row:
     `if (a != null && perm(<a's owning cell>) > none && <a's owning value> == null) { fold acc(P(null), write) }`,
     with no row (`tests/viper-smoke/memory/s58_a_null_leaf_nowrite*.vpr`, step A3: verifies; without the fold it
     fails at the nested row, `s58_a_null_leaf_noguard_fail.vpr`; `s58_a_null_leaf.vpr` and `_preheld.vpr` carry
     the first guard below). Each fold makes its own null instance: Viper allows more than `write` of `P(null)`, which holds
     nothing, and item 12's leak row `x == null || …` tolerates any number. (A first guard also asked `perm(P(null))
     < write`; it let one null instance serve two hand-overs at one call, so `both(s, n)` over an empty stack and a
     node failed or not by the order of its sites: removed before Commit 1.)
   - **Loops.** A statement that calls a function whose contract holds a list instance, and a loop whose invariants
     hold one, count as holding a `fold` in `stmt_holds_fold`. So every loop that holds such a call or such a loop,
     at any depth, is a predicate loop for the reader, the checker and the lowering alike (holders only, both
     back-edge leak rows), and no fold on demand runs in an ordinary loop, except on the path of a `return` inside it,
     which leaves the loop (Audit C, N2). A `return` leaves its loops and meets the function's end rows. The
     trigger does not read a loop's own condition: a call whose contract holds a list instance stands alone (0069 item
     4's rule), so no condition or step holds one (Audit C, N1).
9. **Written `fold` and `unfold`** (question 556; amends 0070 item 6). `CERASTES_UNFOLD(cerastes_owns_block(v))` and
   `CERASTES_FOLD(cerastes_owns_block(v))`, `v` a pointer variable to a list node under 0070 item 6's argument rule
   (no null constant). They are 0070's statements over the list instance, with its rows ("unfolds the list `v`
   owns, which this function does not hold"; the written fold's nested row: "folds the list `n` owns without holding
   the list `n->next` owns"). Any other `cerastes_owns_block` argument of a `fold` or `unfold`:
   `unsupported_annotation` at the annotation, home M8 (as built: a null constant, `0`, `nullptr`, `(void *)0`; a node
   through a load, `n->next`, `*pp`; a global; `n + 0`; a cast; a conditional expression; an address-taken variable; a
   pointer to a structure that is not a list node, the stack's included). The annotation check
   `fold_callee_not_predicate` admits exactly the callee `cerastes_owns_block` of `<cerastes.h>` with one argument.
10. **The measure** (question 557; amends 0013 items 1 and 3, 0070 item 12; a loop that keeps its structure has the same: record 0077 item 3). A `while` or `for` loop with no
    `decreases` whose invariants hold exactly one list instance takes it as its measure; `CERASTES_DECREASES(v ==
    NULL || cerastes_owns_block(v))`, that same instance, alone, is the written form. Viper: `decreases P(v)` on the
    loop. `termination.failed` maps to `termination` at the clause, or at the loop keyword when implied ("the list
    `n` owns may not get shorter in this loop"). The unit's rows at the entry and the back edge stand before the
    plugin's reads, so `predicateinstance.no.access` is never the only check and stays `internal` (at a
    `decreases` line with an instance measure it maps to `termination` since record 0074 item 20, M4.5f3 Part M). As
    built (session 2): a written list measure whose instance no invariant of the loop holds is refused at the clause,
    `unsupported_annotation`, home M8 (deviation D2); a written list measure on a `do ... while` meets 0070's refusal of
    that loop; with two list instances and no `decreases`, `missing_decreases` stands. `invariant_holds_instance`
    (the encoder) is not taught the converted spelling: its only caller is a getter's measure, and a getter over a list
    is refused at its contract (item 3); a written list measure is checked against what the invariant's conversion
    built.
11. **A predicate loop beside `requires` sites** (amends 0070 item 11; questions 555 and 561; amended by record 0076 item 23: beside `cerastes_owns(*n) && P(*n)` too). A predicate loop,
    over a list or a user's predicate, may stand in a function whose `requires` atoms are all block sites over
    pointer parameters whose closures hold nothing but list instances. Nothing of them is carried: the loop uses no
    pointer variable but its holders, so the sites stay in the frame, as a block that an `unfold` gave does today
    (`held_keys` builds no place for a site on a formal, and an unused pointer variable is a holder:
    `lower.cpp:23003`, `:23496`). Any other `requires` atom (a permission atom, a range, a site through a load or a
    global, a `static` local's implicit atom) is refused as before, in `predicate_loop_ok`, in
    `settle_predicate_loops` and in `check.cpp`'s `predicate_loop_rules`; the owner rules there are keyed on named
    objects and stand.
    - An ordinary loop that uses a pointer to a list holder without a node dereference or such a call is lowered as
      today (the pointer's heap place holds its object's cells; the list stays in the frame). Corrected in session 2
      (the il-analyst's diagnosis): this holds for a loop that does not LOAD the list leaf; a load of `s->head` inside
      such a loop needs the head node's liveness, which stays in the frame beside the list instance (a list leaf's
      closure builds no load place), so the read reports `lifetime`: a listed limit (D6), home M4.5f5.
    - Only a LIST instance in a loop's invariants makes the loop a predicate loop by item 8's trigger (question Q-C3
      of session 2): record 0070's programs keep their Viper.
12. **Leaks** (amends 0069 item 7, 0070 items 7 and 11; beside a loop that keeps its structure, record 0077 item 6 adds rows). For a list predicate the row at a function's end and at a
    back edge is `forperm x: Ref [P(x)] :: x == null || E`, `E` as 0070 has it; an `ensures` instance over a leaf is
    exempt by the leaf's value, read at the return where its site's rows have passed: after the separation rows a
    snapshot `e := (perm(<the leaf's cell>) > none) ? <the leaf> : null`, and at the end `forperm x: Ref [P(x)] :: x
    == null || x == e` (S58 (a); the guarded read keeps a lost cell from being a second error). There is no `perm(P(a)) <=
    write` row: a null instance holds nothing. `leak`: "`f` may return while it still owns a list of `struct node`,
    which its `ensures` does not hand back".
13. **Silicon's exhale mode** (Q-S2-1; amends 0070's listed limit). Silicon is started with `--exhaleMode=2` for a
    Viper file that declares a predicate (a user's or a list's), by the driver, by `run_tests.py`'s `silicon_command`
    and by `viper_mutate.py` alike (the harness's rule: the three pass the same options). Greedy first; a consume
    that fails is tried again with Silicon's more complete exhale. No Viper changes. A user error at a held row then
    reports that row alone. *For every file: measured and dropped* (question 2349, the owner, 2026-12-30): it cures one time-out
    and no false alarm, and two pinned false alarms report one error more.
14. **The lint** (G rules, default deny; 0067). Every G rule of 0069 and 0070 reads the list predicate's prefix as
    it reads `P_`, except that the leak-row presence rule expects `x == null` and no `<= write` row for it. New: the
    list predicate's declaration; the unit over a loaded leaf right after its site, with its rows and the
    separation rows; the guarded inserted `unfold`; the fold on demand; the value rule's second disjunct;
    `decreases P(x)` on a `while` whose invariant holds that unit; a `requires` block site beside a predicate loop.
    The entry and back-edge held rows stay with `viper_mutate.py`, as in 0070. As built (session 2): a guarded
    `unfold`, a written `fold`/`unfold` or a fold on demand inside a loop stands over a holder of that loop's
    invariant or over a variable the loop's body declares (an allocating loop's own node; Audit CL, S1); a fold on
    demand on the path of a `return` inside an ordinary loop does not make the loop a predicate loop (re-read A-2,
    S3); every other fold on demand in a loop does (item 8 "Loops"; Audit CL, B1). The content of a token row's
    exemption is not checked by the lint (S9's admission (A), `internal/notes/s9.md`).
    Added by S14 session 2 (question 1421): the guarded `unfold` before the rows of a `return` (item 6, last bullet):
    over a formal or the result only, by that pointer's node predicate, directly before the first block row of the
    tail of a `return` or of a body's end (in a landing too: record 0038 item 9a(4)), never inside a `while`.

**Not built** (each rejected at its C line, pinned, with this home; `internal/notes/m4.5f.md` and `m8.md` list them):
- **M4.5f5:** a node with two owning members of its own type (a tree); structures that own each other
  (`reject_owning_field_mutual.c`); a node with another owning member (an owned payload); a list instance over the
  result (`r == NULL || cerastes_owns_block(r)`); a function's measure over a list (recursion).
- **M8:** a named object of a structure that holds a list (a local, a by-value parameter or result, a global, a
  `static` local, a compound literal) and a copy of one; `owning` on a variable, a parameter or a function whose
  pointee is a list node or holds a list; a marker or `restrict` on a parameter or result of a contract that holds a
  list instance (0069 item 4's rule); a list member covered by anything but item 4's site (an `owns`, a guarded or
  marked site, a site through a load or a global, a written site of an invariant, a bodiless contract) and a block
  site written on the list member itself; a dereference of a node variable in a loop's condition or step; a getter
  or a `pure` function over such a list; a list measure beside another component; a predicate loop beside any
  other `requires` atom than item 11's; `--strict-owner` on such a program as the rules as built say (amended in
  session 3, Audit D SF1: since `owning` on a variable whose pointee holds a list is refused, `--strict-owner`'s p4
  and p6 rules refuse a new node kept in a plain local and the `free` of one, as in the consumer, and accept a node
  stored straight into an owning member and freed through a parameter whose contract takes its block; pins
  `negative/own_list_strict_owner.c`, `own_list_strict_owner_direct.c` and its twin);
  a marked (`ref_to_uninit`) owning member whose pointee is a list node or holds a list (Audit A, SF2). Added in
  session 2: a written `fold`/`unfold` whose argument is not a pointer variable to a list node (item 9); a written
  list measure whose instance no invariant holds (D2); the vlibc spelling `cerastes_owns_vlibc_block` over a list node
  or holder, as a site or in `v == NULL || ...` (items 4 and 5 admit only the plain spelling; Audit C, SF1); a call
  inside a loop that hands over a block site whose closure holds a list, a stack's or a node's (its fold on demand would stand over a loaded
  leaf; the re-read of Audit CL, SF1; D7).
- **M4.8:** a written clause on a non-list owning member beside a site that also covers a list, and a non-list
  owning sibling of a list leaf under any site (merging closures: Audit A, SF3, and deviation D8 of session 1).

**Listed limits** (not rejected; each pinned as it behaves; fail closed; record 0073 items 17 and 18, S13, lift a dereference through a chain of links, the `switch`'s condition (in a loop only over what its invariant holds) and, up to a cap, the second open node at a hand-over): a dereference that item 6 does not name
(through a loaded pointer, `s->head->value`; in a `switch`'s condition; through a pointer expression that is not a
bare variable, `(c ? n : m)->value`, `free(c ? h : h)`, a comma expression: session 2's decision O2; through a node
variable whose address is taken, or a global) gets no `unfold`: the ordinary error at the read (`permission`; at a
`free`, `invalid-free`), which a local, or a written `unfold` before the statement, mends; `&v->m` gets no `unfold`
either and reports `null-dereference` at the `&` (the node's block is folded), then `permission` at the access through
the pointer it formed (Audit B, SF4); a node variable assigned in the statement that dereferences it (`if ((m =
n->next) != NULL && m->value > 0)`) is unfolded before the statement, over its old value, so the read reports
`permission`: the assignment in a statement of its own mends it (Audit B, SF3; home M8); more than one node
open at a hand-over is `permission` until a written `fold` closes it; two empty lists at one call or one return (the pair row's
false alarm, as for 0070); a marked (`ref_to_uninit`) owning member that points to a list holder declared after it (the list node defined
later) is refused only at the first site that covers it, not at the member, so a program that never covers it
(body-only use: `malloc`, stores, `free`) is accepted (the re-read of the S1 fix probed seven such programs: every
wrong one fails; home M8, where the member is refused in every order); a contract or invariant read inside a list it
holds: below the first node of a site, and (amended in session 3, Audit D SF3) any node of a list written `v == NULL
|| cerastes_owns_block(v)`, the first one included (`permission` at the read, and at an
`ensures` a `postcondition` too; the read is lowered as the default value, record 0037, so a `requires` that
compares it with `0` holds for any caller, while the `permission` error still stands); a loop that walks a list
and keeps it reports `leak` at its back edge (it needs segments: M4.5f3); a loop body that writes a value into a node
and then folds it back (written or on demand) reports `termination` at the measure (Silicon's termination plugin
keeps no nested fact across such a fold, `internal/pending/m4.5f4/planning/silicon.md` section 6 item 3; a body that
only reads verifies; deviation D5, home M4.5f3); an ordinary loop that loads a list leaf (`s->head`) reports
`lifetime` at the load (item 11's corrected sub-item; D6, home M4.5f5); a `return` inside a loop that does not carry
what the function's `ensures` hands back (a `requires` site kept in the frame, a list) reports `permission` at the
`return`: not particular to lists (a site over `int *q` behaves alike on the Commit 2 build), so a `return` after the
loop mends it (deviation D4, home M8); the pair row's false alarm also stands between a list instance and a user's
instance in one loop invariant.

**Inside the row:** a form that Part B or Part C builds is refused until its part lands, with a message that names the
part, and gets no pin before then (M4.5f2's question Q-B1). A predicate loop in a program that declares a list
predicate is such a form (its back edge needs item 12's list row, Part C): `check.cpp` refuses it at the loop,
`unsupported_expression` (the tag every `check_program` refusal carries), naming Part C (Audit A, SF4). So is a
loop that holds an `unfold` cerastes inserted (session 2, decision O1): the encoder refuses it at the loop keyword,
`unsupported_statement` (exit 2, not an internal inconsistency), naming Part C. Until Part C lands, a loop that only
allocates, in a program that declares a list predicate, is an internal inconsistency at its back edge (exit 3: the
list leak row, item 12, is Part C's; Audit BL, N5). Part C (Commit 3, session 2) lifts all three: such loops are
built, and every refusal that named Part C is lifted or re-pointed to its home (a written block site of an invariant
over a list holder: M8).

## Facts and the branches taken

Each probe and spike of the plan's §2, its outcome (P89 and S58 in `internal/il-inventory.md`, chapter M4.5f4; S58's
fixtures `tests/viper-smoke/memory/s58_*.vpr`), the branch taken and the item it revised. An outcome outside its table
stops the session and asks the owner.

| Row | Outcome | Branch taken | Item revised |
|---|---|---|---|
| P89 (a) the `owning` member, both positions | the attribute on the field, its pointee the enclosing structure, in both positions and modes; `cerastes verify` refuses it today | Expected | 1 (none) |
| P89 (b) written `fold`/`unfold` over `cerastes_owns_block` | EDG accepts both; only `fold_callee_not_predicate` fires | Expected: F4 is the annotation check alone | 9 (none) |
| P89 (c) the written measure on a `while` | no diagnostic; the `decreases` hangs on the `stmk_while` like the invariant | Expected | 10 (none) |
| P89 (d) `port.md` natively | clean under clang 21 and gcc 16, C23 and C++20; but `port.md`'s loops put `CERASTES_INVARIANT` after the `while` condition, EDG #3605; moved before the loop (as `tests/memory/pred_loop_popn.c:106-108`) it is clean; `-std=c11` under clang fails in `include/cerastes.h:134` (a variadic macro without a named parameter; not the program's; not chased) | the idiom changed: the tests and the pages write the attributes before the loop | Context (none) |
| S58 (m) the dispose loop and its measure | verifies with no `import` (3.8 to 4.7 s); the two twins one `termination.failed` each at the `decreases`; the list open at the entry and at the back edge verify (`silicon.md` section 6 item 3's refold not observed); the end row `x == null \|\| …` accepts the loop's null instance | Expected | 8, 10, 12 (none) |
| S58 (a) the consumer whole | verifies, no warning, 5.9 s; each twin one error at its row; two nodes opened and handed over with a written `fold` verifies | Expected | 2 to 8, 11, 12 (item 12's snapshot text) |
| S58 (c) feasibility | 19 of 23 markers of (a) and 5 of 5 of (m) fail; the 4 silent ones are infeasible by the contract, among them "the leaf's block is the site's block" at a `requires`; a leaf in its site's block fails at two caller rows (the site's range row and the fold's cell row), the others at one each | Expected | 4 (none) |
| S58 (d) the `unfold` guard | no second path under either guard; the same cost (user CPU within 5%); an unfold through a pointer of unknown alias is `unfold.failed` greedy and verifies under item 13 | the cell-tested guard | 6 (the cell named) |
| S58 (e) `--exhaleMode=2` | (i) each of the three rows reports the user's error alone; `n = c ? a : b` verifies; (ii) 408 files (948 runs): every outcome unchanged, no VIR self-test case loses an `internal` entry (F3 empty; `tests/long` holds no predicate), user CPU 1.007 times (wall times disturbed by a foreign load) | Expected: Part T is built | 13 (none) |
| S58, a node whose owning member holds NULL, handed over | the fold's nested row fails (no null instance) | built (question 563) | 8 |

## As built (sessions 1 to 3: Parts T, A, B, C and D; the row's close)

- **Status line.** Items 1 to 14 are built as stated above, with the sentences each item marks "as built"; every form
  of "Not built" is refused at its C line and pinned with its home; every "Listed limit" is pinned as it behaves. No
  wrong program that verifies is known after the audits of the three sessions (session 1: T, A1, A, AL and the
  re-reads A-2 to A-4; session 2: B, BL, C, CL and the re-reads C-2, CL-2, D7; session 3: D and its re-read), each gap
  they found closed fail closed. Reports: `internal/pending/m4.5f4/s1/audits/`, `s2/audits/`, `s3/`.
- **Commits** (branch `m4.5f4`; the owner rebased it onto his documentation commit `8eba8a84` after session 2, so
  session 2's own hashes `df80d0ce` and `8409b2c3` are `63a474aa` and `87df5d1e`): session 1 `16ea096a` (this record
  filed), `c998d04b` Commit T (item 13), `c699e8e6` Commit 1a (the VIR's `inserted` flag and list-predicate kind, a
  loud branch at every survey site), `e4c2db14` Commit 1 (items 1 to 5, 7, 8, 12); session 2 `63a474aa` Commit 2
  (items 6, 9), `87df5d1e` Commit 3 (items 5, 8, 10, 11, 12 at loops); session 3 `be227354` Commit 4 (Part D).
- **Part D** (Commit 4): the consumer of the plan's §1, `tests/memory/own_list_stack.c`
  (`internal/pending/m4.5f4/planning/port.md` with its two invariants written before the `while`, P89 (d)), and five
  twins (a pop of a possibly empty stack, a pop that drops the rest, a dispose without its loop, a use after dispose,
  a cycle `n->next = n`); 14 doc examples; the pages: Memory's "A structure that owns more of its own kind"
  (`#owning-lists`), Annotations' "fold, unfold and decreases over a list" (`#lists-fold-unfold`) and item 11 in
  "Predicates in loops", the permission, uninitialized, leak and termination entries of Error messages, Verifying's
  implied list measure, and the tutorial's "The same stack with owning fields". No change to `src/`, `scripts/` or
  `include/` in session 3: the regeneration was byte-identical (9,290 files), the VIR self-test and the rejection
  corpus unchanged. Audit D and its re-read found no blocking item; their findings amended this record's "Not built"
  (`--strict-owner`) and "Listed limits" (reads inside a list) and added ten pins (`own_list_reject_permission_beside_
  site.c`, `own_list_strict_owner*.c`, `own_list_limit_{comma_deref,global_deref,invariant_reads_first,
  contract_reads_first}.c`, `own_list_reject_restrict.c`).
- **Found by the doc examples** (session 3), each a refusal this record already states, now on the Memory page: a
  function that takes a list written `rest == NULL || cerastes_owns_block(rest)` and hands back a new node by
  `cerastes_owns_block(r)` is refused (record 0069 item 4, item 5 above); so is a `cerastes_owns`, `reads`, `live` or
  range beside a block site that covers a list (item 4). A tree's insert will want the first: M4.5f5's planning.
- **Deviations and decisions of the row** (each fail closed; `internal/questions.md`, the blocks "M4.5f4 session 1"
  to "session 3"): D8 of session 1 (a written clause on a non-list owning sibling of a list leaf: refused at the atom,
  M4.8); session 2's O1, O2/D1, D2 to D7 (in items 9 to 11, "Not built" and "Listed limits"); session 3: none in the
  code (the fold on demand's call row keeps its wording, carried to M4.5f5).
- **Open owner questions at the close** (the handoff's §8, the default followed): Q-1 (D6), Q-2 (D7), Q-3 (O2, D3),
  Q-4 (D4).
- **The full check** at the row's last code commit `be227354`: green on the box (long tier), 22,110 tests passed,
  0 failed, 12 skipped; the VIR self-test 4,265 cases and 963 rejection cases, 0 problems; the lint 9,342 files clean.
- **Status:** accepted (2026-12-08), the row M4.5f4 done in the three sessions planned.

## Consequences

- A list owned through its `next` field is a resource cerastes names itself: the rest of the list behind an owning
  member is one instance of the list predicate, folded and unfolded by cerastes one node deep, written by the user
  beyond that.
- Every obligation of such an instance (held, live, distinct, separate from the sites beside it; folded with its block
  and its nested instance; not leaked; at a loop's entry and back edge; its measure) is an explicit row in source
  terms; Viper's own `fold`, `unfold`, exhale and termination checks are the `internal` backstop.
- Silicon runs with `--exhaleMode=2` on every Viper file that declares a predicate, from the driver, the harness and the
  mutation tool alike (item 13).
- Programs accepted before M4.5f4 keep their Viper and maps byte for byte.

*2026-12-23, amended by 0038's S12 amendment (items 7a and 9a): item 8, "Loops" — the fold on demand on the path of a `return` inside an ordinary loop stands in the `return`'s landing, outside every loop; no fold on demand runs in an ordinary loop. Item 14, "As built" — the lint's exception for it goes with the lowering's commit. "Listed limits" — deviation D4 (a `return` inside a loop that does not carry what the `ensures` hands back) is lifted by that commit.*
