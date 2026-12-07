# M4.5f4 Recursive owning fields (sessions 1 to 3): plan

Planned 2026-12-07 for the orchestrator's ensemble, approved by the owner the same day.

## Context

M4.5f2 is closed: a linked list verifies over a recursive predicate the user writes (record 0070). The next row of
M4 (`plan.md`, "The order of what is left", row 2) is M4.5f4: `struct node { CERASTES_OWNING struct node *next; int
value; };`, a list whose ownership is stated on the field. Record 0055 item 2 rejects it today, because the closure
`L == NULL || owns_block(L)` per level never ends. This row makes the rest of the list ONE instance of a predicate
that cerastes writes itself, on record 0070's machinery.

**Settled with the owner at this planning** (the question dialog, 2026-12-07; `internal/questions.md`, the block "The
planning of M4.5f4"; every option of every question was fail closed):
- **Q-S2-1** (the handoff's, inline): the two-chunk limit is fixed "in M4.5f4, and if it's too large a row of its
  own". Sized here as small: Part T, Silicon's `--exhaleMode=2` for Viper files that declare a predicate, spiked first.
- **Q-S2-2** (inline): "Follow recommendation": the lint's two open admissions are built in S9.
- **555** the consumer is a stack with a header, and the loop that frees the nodes may stand "inside `stack_dispose`
  too": record 0070 item 11's refusal of a `requires` atom is relaxed for block sites over parameters.
- **556** "Both": `fold` and `unfold` are inserted by cerastes (one node deep at a hand-over: a call, a return, a
  loop's entry, a back edge) and may be written.
- **557** "Implied or written": the measure of a loop over such a list.
- **558 to 560** trees, mutual ownership cycles and a node with an owned payload are wanted, as **a new flat row
  M4.5f5 right after this one**, planned at its own planning on the code this row lands. Here they stay rejected.
- **561** the cold read found no consumer for the fold at a loop's entry and back edge, nor for 555's relaxation
  over a user's predicate; asked again, the owner: "Build both as first approved".

**Sessions: three** (the row said 2 (3); a fourth is reported the moment it is foreseen). The lint was about half of
M4.5f2's diff and gains eight default-deny shapes here.

Record **0071 (Recursive owning fields)**, or the next free number if another session has taken 0071 by then, is
filed by session 1 from §2 before code (invariant 6); from then on the record wins over this plan. Surveys behind this plan, verbatim: `internal/pending/m4.5f4/planning/` (`predicates.md`:
the predicate code as built and its traps; `owning.md`: the owning-field code as built, its unbounded traversals and
its top-level-token rows; `silicon.md`: instance measures, exhale modes, the two-chunk limit, sizes; `port.md`: the
consumer program; `cold-read.md`: a fresh agent's attack on this plan's draft: its blocking item and its should-fix
items are taken; of its consumer-rule items the owner kept two (561), item 6 lost two triggers, and the pair rows
among list instances stay, since they are 0070's rows as built).

## 0. Start (session 1)

- **The owner's command:** `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.5f4 -b m4.5f4 main`,
  then `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4 && claude --agent orchestrator --model opus --effort xhigh`,
  first message `M4.5f4, session 1, from Step 0 (.claude/plans/m4-5f4-recursive-owning-fields.md)`. Later sessions:
  the same worktree, `M4.5f4, session <n>, from Part <X>` as the handoff says.
- **Worktree** `.claude/worktrees/m4.5f4`, branch `m4.5f4`; no submodules and no build yet (Step 0). Session
  directory `build/m4.5f4/s<n>` (state log, `<role>-state.md`, `<role>-report-<k>.md`).
- **Read at start (about 102 KB):** this plan; `internal/handoff.md`; record 0070 items 3 to 7 and 10 to 12 and its
  "As built (session 2: Part D…)" section (17 KB); record 0055 items 2 to 4 and 11 (16 KB); record 0069 items 4 to 7
  (6 KB); `predicates.md` sections 4 and 12, `owning.md` sections 2 and 11, `silicon.md` section 6 (13 KB). Nothing
  else at start.
- **Tests** on this workstation; the full check the fastest way (handoff §4: the box's lane stands at `267f2bd5`, so
  the bundle is `267f2bd5..m4.5f4`). **Builds:** `flock build/m4.5f4/build.lock cmake --build build/cmake`.
- **Machine limit (handoff §4): 12 concurrent verifier runs in all.** Shares, stated in every briefing: test-mutator
  6, il-analyst 3, edg-backend 1, lint-owner 1; the auditor 4, and only while no `run_tests.py` or `viper_mutate.py`
  run is active; batches through `xargs -P` or `--jobs` only.
- **Advisor checkpoints:** after P89 and S58 (before record 0071 is filed); before Commits 1, 2 and 3; before each
  close. **Audits early:** Fable's weekly limit stopped an audit in M4.5f2 session 2; start each round as soon as its
  snapshot exists, and keep the full check for a wait.

## 1. Scope, with each form's consumer

**The consumer** (`port.md`; the owner's answer 555): `struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };` with `create_stack` (`ensures(r, cerastes_owns_block(r) &&
r->head == NULL)`), `stack_push` (`requires(cerastes_owns_block(s))`, `ensures(cerastes_owns_block(s) && s->head !=
NULL)`), `stack_pop` (`requires(cerastes_owns_block(s) && s->head != NULL)`, `ensures(r, cerastes_owns_block(s))`),
`stack_dispose` (its loop inside it), the helper `nodes_dispose(struct node *n)` and `main`. No annotation but the
contracts and the loop's invariant `n == NULL || cerastes_owns_block(n)`.

| Form built | Consumer |
|---|---|
| An `owning` member whose pointee is its own structure (a **list node**); the **list predicate** cerastes writes for it | the owner's form (questions 552, 554) |
| The closure of an unguarded `owns_block` site over a parameter or the result: a **list instance** over the loaded member, beside the site | every function of the consumer (`struct stack`'s `head`); the Memory page's first example (a node's `next`) |
| `v == NULL \|\| cerastes_owns_block(v)` as the list instance: in a loop invariant over a variable; in a `requires` or `ensures` over a parameter | the dispose loop; `nodes_dispose`; the Memory page's borrowing example |
| `fold` on demand at a hand-over (a call, a return, a loop's entry, a back edge), one node deep; the value rule of a store that accepts a held list | `create_stack`, `stack_push`'s return and its two stores; the loop places by question 561 |
| `unfold` inserted before a statement that dereferences a node variable | `stack_pop`, the dispose loop |
| `CERASTES_FOLD(cerastes_owns_block(v))`, `CERASTES_UNFOLD(cerastes_owns_block(v))` | question 556; a tutorial example two nodes deep |
| The list as a loop's measure, implied or written | the dispose loop; question 557 |
| A predicate loop (over a list or a user's predicate) in a function whose `requires` holds block sites over parameters | `stack_dispose` (question 555); a user's predicate by question 561 |
| `--exhaleMode=2` for a Viper file that declares a predicate (the driver, the harness, the mutation tool) | Q-S2-1; the inserted `unfold` through a pointer of unknown alias |
| The pages, a tutorial section, the consumer as a test | invariant 8; record 0049 item 4 |

**Not built: each rejected at its C line, pinned, with this home** (the notes files have them from this planning):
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
  other `requires` atom than item 11's; `--strict-owner` on such a program (one pin of what the rules as built say).
- **Not rejected, listed limits (each pinned as it behaves):** a dereference that item 6 does not name (through a
  loaded pointer, `s->head->value`; in a `switch`'s condition; `&v->m`) gets no `unfold`: the ordinary `permission`
  error at the read, which a local, or a written `unfold` before the statement, mends; more than one node open at a
  hand-over is `permission` until a written `fold` closes it; two empty lists at one call (the pair row's false
  alarm, as for 0070); a contract or invariant read below the first node (`permission`); a loop that walks a list
  and keeps it reports `leak` at its back edge (it needs segments: M4.5f3).
- **Inside the row:** a form that Part B or Part C builds is refused until its part lands, with a message that
  names the part, and gets no pin before then (M4.5f2's question Q-B1).

**Flips (pre-approved; no other `expect:` line changes, else stop and ask). A lifted pin is retired and replaced by
new tests, never re-expected in place.**
- F1 (Commit 1): `tests/memory/negative/reject_owning_field_recursive.c` is retired; the VIR self-test case
  `owning_field_cycle_self` (`src/viper/selftest_cases23.inc:193`) becomes a positive case; `memory.adoc:2389` ("as
  long as no structure owns itself"), `memory.adoc:2849` and `annotations.adoc:537` are rewritten in that commit.
- F2 (Commit 1, messages only; every `expect:` line unchanged): `reject_owning_field_mutual.c`'s message and
  `Pins:` line, `encode.cpp:34697-34700` and `check.cpp:514-532` name M4.5f5 and keep the words "makes the struct own
  itself" (the self-test case `owning_field_cycle_pair` matches them); record 0055's three mentions of M4.5f2 (items
  2 and 11, Consequences) get a dated amendment line.
- F3 (Commit T): a VIR self-test case of the two-chunk class whose pinned report loses its `internal` entry under
  the option is re-expected by its owner and named in the status. Any other outcome that changes is a stop.
- F4 (Commit 2): the annotation check `fold_callee_not_predicate` admits the callee `cerastes_owns_block`; its three
  pins in `tests/annotations/negative/` name a user function and do not change (checked).
- F5: the lint's self-test cases that assert a refusal this plan lifts (`decreases P_…` on a `while`, an `if` around
  an `unfold`, a unit beside a block atom, a leak row's exemption). Their owner lists them at Step 0 by rule; each is
  retired or made positive in the commit that lifts its rule and named in the status.
- F6 (Commit 3): the VIR self-test case `pl_carrier_requires_block_atom` (`selftest_cases52.inc:788`) is split by
  its owner into item 11's admitted form and a refused one (a site through a load).
- No change: the pins `reject_atom_in_loop_measure.c` and `reject_owns_block_measure.c` (no list node) and the three
  carrier pins of a predicate loop (they hold an `owns`, a range and an instance; the test-mutator confirms at Step
  0). `<cerastes.h>` does not change, so no golden changes.

## 2. Record 0071: Recursive owning fields (rule text; revised only by P89's and S58's tables and by the audits)

Amends 0055 items 2 to 4 and 11; 0069 items 4, 6 and 7; 0070 items 2, 4, 6, 7 and 10 to 13 and its listed two-chunk
limit; 0013 items 1 and 3; 0038 item 10, 0047 item 4 and 0054 items 2 and 4 (a guarded block site over a list node
in an invariant and a measure is an instance, not a site); 0067 item 15. No new category, no new tag; facts P89, S58.

1. **The field** (amends 0055 item 2). A structure `S` is a **list node** when it has exactly one `owning` member,
   that member's pointee is `S` itself, and every other member is one a read predicate's pointee may hold (0070 item
   1). Its `owning` member is accepted. Every other cycle stays `unsupported_annotation` at the field that closes
   it, naming M4.5f5 (a second owning member of `S`, a payload included; a cycle through another structure or a
   by-value member), with `check.cpp`'s backstop narrowed to match.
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
   - **Rows at a call and a return**, after the rows of the block sites (0056 item 12's order): item 8's fold on
     demand; held (`permission`: "the call needs the list `s->head` owns, which this function does not hold"); the
     guarded liveness; `a != b` per pair of list instances, strict; and **a separation row** per list instance
     against every block site of its clause list, `a != null ==> block_of(a) != block_of(q)` (`permission`), so
     that Silicon's own check never fails first. In C the fold's own rows fail before a separation row can, so its
     must-fail evidence is S58 (c) and `viper_mutate.py`.
   - A pointer is keyed by its root and member path, never by `index` alone (`predicates.md` section 12, trap 3).
     Calls of such a function stand alone (0069 item 4's rule).
5. **The instance written as a site** (amends 0070 items 4, 6, 10 and 12). Over a pointer variable `v` to a list
   node, `v == NULL || cerastes_owns_block(v)`, in exactly this spelling (P88 (c)'s spellings of the null constant),
   is the list instance over `v`: as a top-level conjunct of a `requires` or `ensures` over a bare pointer parameter
   (0070 item 4 as built: no atom beside it), and of a `while` or `for` invariant over a pointer variable (0070 item
   10 as built). The conversion happens when the clause is read, before the atom rules. Over the result: M4.5f5. A
   bare `cerastes_owns_block(p)` over a list node in a contract is item 4's site (the node and the list its `next`
   owns).
6. **Access: the inserted `unfold`.** Before a statement (an expression statement, a declaration with an
   initializer, a `return`, a `check`, the condition of an `if`) the reader inserts, for each pointer variable `v`
   to a list node (a local or a parameter, unmarked, address not taken) that the statement's own expressions
   dereference (`v->m`, `*v`, `free(v)`, `v` as the argument of a parameter that carries an atom in the callee's
   contract), an `Unfold` statement over the list instance of `v`, flagged `inserted`.
   A dereference in a loop's condition or step: `unsupported_statement` at the loop (M8).
   - It is a VIR statement, so `stmt_holds_fold`, `is_predicate_loop`, `writes_in`, `stmt_touches` and the checker's
     `fold` rules see it as they see a written one.
   - Viper: `if (v != null && <no cell of *v is held> && perm(P(v)) >= write) { unfold acc(P(v), write) }`, with no
     row; S58 (d) picks the guard. `unfold.failed` stays `internal`.
   - Why it is sound: an `unfold` exchanges a held instance for its body; the guard decides only whether it happens;
     every later row stands unchanged.
7. **Stores to the owning member** (amends 0055 item 4). For a list leaf the value rule's row is `x != null ==>
   ((offset_of(x) == 0 && <the token of x's block at write>) || perm(P(x)) >= write)`: "owning field `n->next`
   receives a pointer that is neither the start of a block the function holds nor a list it holds". No other row of
   `owning.md` section 11 is reached with a folded block (named owners are refused; `free` and a callee's atom get
   item 6's `unfold` first).
8. **Hand-over: `fold` on demand** (amends 0070 items 4 and 10). Before the held row of a list instance over `a`,
   at a call, a return, a loop's entry and a back edge: `if (perm(P(a)) < write) { <the rows of 0070 item 6's fold>
   ; fold acc(P(a), write) }`. The rows speak of the hand-over ("`stack_push` returns without owning the node
   `s->head` points to"; "… while `n->value` has no value"; "… without holding the list `n->next` owns: cerastes
   folds one node back, write `CERASTES_FOLD` for the nodes beyond"). One node deep: the nested row is a plain held
   row. With `a` null the fold has no row, so a null instance is made wherever a hand-over needs one. At a call and
   at a loop's entry the fold is a statement before the call or the loop (a row cannot change the state; such calls
   stand alone), after the block sites' rows, whose cells it reads; S58 (a) and (m) fix the order.
   - **Loops.** A statement that calls a function whose contract holds a list instance, and a loop whose invariants
     hold one, count as holding a `fold` in `stmt_holds_fold`. So every loop that holds such a call or such a loop,
     at any depth, is a predicate loop for the reader, the checker and the lowering alike (holders only, both
     back-edge leak rows), and no fold on demand runs in an ordinary loop. A `return` leaves its loops and meets the
     function's end rows.
9. **Written `fold` and `unfold`** (question 556; amends 0070 item 6). `CERASTES_UNFOLD(cerastes_owns_block(v))` and
   `CERASTES_FOLD(cerastes_owns_block(v))`, `v` a pointer variable to a list node under 0070 item 6's argument rule
   (no null constant). They are 0070's statements over the list instance, with its rows ("unfolds the list `v`
   owns, which this function does not hold"). Any other `cerastes_owns_block` argument of a `fold` or `unfold`:
   `unsupported_annotation`.
10. **The measure** (question 557; amends 0013 items 1 and 3, 0070 item 12). A `while` or `for` loop with no
    `decreases` whose invariants hold exactly one list instance takes it as its measure; `CERASTES_DECREASES(v ==
    NULL || cerastes_owns_block(v))`, that same instance, alone, is the written form. Viper: `decreases P(v)` on the
    loop. `termination.failed` maps to `termination` at the clause, or at the loop keyword when implied ("the list
    `n` owns may not get shorter in this loop"). The unit's rows at the entry and the back edge stand before the
    plugin's reads, so `predicateinstance.no.access` is never the only check and stays `internal`.
11. **A predicate loop beside `requires` sites** (amends 0070 item 11; questions 555 and 561). A predicate loop,
    over a list or a user's predicate, may stand in a function whose `requires` atoms are all block sites over
    pointer parameters whose closures hold nothing but list instances. Nothing of them is carried: the loop uses no
    pointer variable but its holders, so the sites stay in the frame, as a block that an `unfold` gave does today
    (`held_keys` builds no place for a site on a formal, and an unused pointer variable is a holder:
    `lower.cpp:23003`, `:23496`). Any other `requires` atom (a permission atom, a range, a site through a load or a
    global, a `static` local's implicit atom) is refused as before, in `predicate_loop_ok`, in
    `settle_predicate_loops` and in `check.cpp`'s `predicate_loop_rules`; the owner rules there are keyed on named
    objects and stand.
    - An ordinary loop that uses a pointer to a list holder without a node dereference or such a call is lowered as
      today (the pointer's heap place holds its object's cells; the list stays in the frame).
12. **Leaks** (amends 0069 item 7, 0070 items 7 and 11). For a list predicate the row at a function's end and at a
    back edge is `forperm x: Ref [P(x)] :: x == null || E`, `E` as 0070 has it; an `ensures` instance over a leaf is
    exempt by the leaf's value, read at the return where its site's rows have passed. There is no `perm(P(a)) <=
    write` row: a null instance holds nothing. `leak`: "`f` may return while it still owns a list of `struct node`,
    which its `ensures` does not hand back".
13. **Silicon's exhale mode** (Q-S2-1; amends 0070's listed limit). Silicon is started with `--exhaleMode=2` for a
    Viper file that declares a predicate (a user's or a list's), by the driver, by `run_tests.py`'s `silicon_command`
    and by `viper_mutate.py` alike (the harness's rule: the three pass the same options). Greedy first; a consume
    that fails is tried again with Silicon's more complete exhale. No Viper changes. A user error at a held row then
    reports that row alone.
14. **The lint** (G rules, default deny; 0067). Every G rule of 0069 and 0070 reads the list predicate's prefix as
    it reads `P_`, except that the leak-row presence rule expects `x == null` and no `<= write` row for it. New: the
    list predicate's declaration; the unit over a loaded leaf right after its site, with its rows and the
    separation rows; the guarded inserted `unfold`; the fold on demand; the value rule's second disjunct;
    `decreases P(x)` on a `while` whose invariant holds that unit; a `requires` block site beside a predicate loop.
    The entry and back-edge held rows stay with `viper_mutate.py`, as in 0070.

**P89** (edg-backend, 45 minutes; both modes; results to `internal/il-inventory.md`, chapter M4.5f4):

| Probe | Expected, then build | Otherwise |
|---|---|---|
| (a) the list node's `owning` member, in both positions | the attribute on the member, its type a pointer to the enclosing structure (as P74 (b)) | stop and ask |
| (b) `CERASTES_UNFOLD(cerastes_owns_block(n));` and `CERASTES_FOLD(…)` | EDG accepts both; only cerastes's `fold_callee_not_predicate` fires today | stop and ask |
| (c) `CERASTES_DECREASES(n == NULL \|\| cerastes_owns_block(n))` on a `while` | no diagnostic from EDG or the annotation checks; the invariant's tree | stop and ask (the owner chose a written form) |
| (d) `port.md` under clang and gcc, `-Wall -Wextra -Werror -U__CERASTES__`, C and C++ | clean | change the idiom; else stop and ask |

**S58** (il-analyst, 180 minutes, 3 runs at once; hand-written Viper in exactly the emitted style of items 2 to 12,
under `build/m4.5f4/s1/s58/`; test-mutator files them as `tests/viper-smoke/memory/s58_*.vpr`). **(m) first.**

| Fixture | Expected, then build | Otherwise |
|---|---|---|
| (m) the dispose loop in cerastes's loop shape (`while (true)` and `goto`): the unit in the invariant, the guarded `unfold`, `free`, the back-edge rows, `decreases P(n)`; a variant whose list is open at the loop's entry and one whose list is open at the back edge (the folds on demand there); twins: a body that never opens the list, a body that leaves `n` in place | verifies with no `import`; each twin `termination.failed` at the `decreases`. Recorded either way, not a stop: a body that folds the next node again (`silicon.md` section 6, item 3) | stop and ask (the measure has no fallback) |
| (a) the consumer whole: the predicate, units beside sites, the separation rows, the folds on demand (a statement before a call), the guarded unfolds, the value rule, the leak rows, `stack_dispose` with its `requires` site framed around the loop; twins: a pop that drops the rest, a `free(s)` that drops the list, a store of a pointer that is neither, a use after dispose, two nodes opened and handed over (and the same with a written `fold`, which verifies) | verifies; each twin one error at its row; no warning; no file over 120 s | stop and ask |
| (c) feasibility: `assert false` fails after every contract and invariant of (a) and (m), the leaf null and not; a leaf in its site's block, a node whose `next` is itself, a second site's block inside the list and two instances over one list each fail at a row of a caller | as written | stop and ask |
| (d) the `unfold` guard: with and without the cell test, on `stack_pop`'s repeated dereferences and on a pointer of unknown alias | the cell-tested guard: no second path, (a) under 120 s | the plain guard if it is the cheaper one; over 120 s: stop and ask |
| (e) `--exhaleMode=2`, as a spike under `build/` (Part T's three changes, uncommitted): (i) an unheld parameter at a loop's entry row, at a call's held row and at a fold's nested row, each with two instances held (audit D item 2; `selftest_cases52.inc:604-627`) report the user's `permission` error alone; `n = c ? a : b` before a loop over `n` verifies; (ii) once each: every test whose source or `.vpr` declares a predicate and whose `expect:` reaches Silicon (the ports' twins `cell_*`, `stack_*`, `sum_*`, `popn_*` included), every doc example that declares one, the `s56_*` and `s57_*` fixtures, the VIR self-test | (i) as written; (ii) every outcome as it stands (F3's cases apart), the total time within 1.25 times | (i) fails: Part T is not built, the limit stays listed and becomes the row S12 (the owner's answer), and an unfold through an unknown alias is a listed exit 3. (ii) any other outcome differs: stop and ask |

## 3. Session 1: Step 0, Part T, Part A

Hours from the start: Step 0 and the spikes to 3.5; record 0071 filed by 4; Commit T by 4.5; Commit 1a by 6; audits A
and AL done by 9.5; the full check from 10.

**Step 0.** edg-backend: the submodules with `--reference`, `silver` inside Silicon, `scripts/bootstrap.sh` (handoff
§4); the baseline into `build/m4.5f4/s1/base` (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`);
P89; then S58 (e)'s spike build. il-analyst: S58 once the Silicon jar is built. test-mutator and lint-owner: F5's
lists and the confirmations of §1's "No change"; test-mutator pre-registers Part A's tests from §2. The
orchestrator drafts record 0071 and files it when both tables are in (advisor first).

**Part T: Commit T, the exhale mode (item 13).** edg-backend: the driver's option, keyed on the lowered program
declaring a predicate, with a driver self-test case. test-mutator: the same key in `silicon_command` and in
`viper_mutate.py`'s `run_silicon`, with `scripts/test_run_tests.py` cases; the three shapes of S58 (e)(i) and the
aliasing positive as tests (`tests/memory/pred_two_chunks_*.c`); F3. The orchestrator: record 0070's limit amended,
`m8.md`'s entry struck. **Audit T** (30 minutes): S58 (e)'s evidence; the three command lines agree; no file without
a predicate gets the option. **Split point.**

**Part A: the field, the list predicate, contracts (items 1 to 5, 7, 8 and 12).** The reader lifts the field's
refusal last: until then every step is reached only by the VIR self-test, so Part A can be committed after any step
(a 30-minute audit of that diff), and each such commit is a split point.
- **A1, loud plumbing, behaviour-neutral** (il-analyst, the one holder of `lower.cpp`; edg-backend the reader): the
  `inserted` flag and the list-predicate kind in the VIR; an explicit branch, an internal error until its step, at
  every site of `predicates.md` section 12 (traps 1 to 9 and 11) and at the seven traversals of `owning.md` section
  2. **Audit A1** (30 minutes: the branches against both lists). **Commit 1a. Split point.**
- A2 (edg-backend): items 2 to 5 in the declaration rules, `close_leaf`, `close_source` and the contract reader
  (the marker rule included); then item 1 in `struct_info`. It also probes `owning.md` section 11's item 4 (one
  written clause beside two owning members, one of them a list leaf): a missing clause is pinned for M4.8; a wrong
  program that verifies is a stop.
- A3 (il-analyst): `check.cpp`'s `instance_rules`, `instance_argument` and the cycle backstop; the unit and the
  rows of item 4 in `instance_node`, `instance_call_rows`, `instance_returns`, `pf_lines`; item 8 at a call and a
  return, **with its call trigger in `stmt_holds_fold` in the same step** (no commit holds the fold without it);
  item 7 in `leaf_value_rule` and `cell_write`; item 12 in `predicate_leak_rows`. Each step with self-test cases
  and a byte-identical regeneration.
- test-mutator: about 50 files (`tests/memory/own_list_*.c`, twins and pins in `negative/`): `create_stack`,
  `stack_push`, an emptiness test, a node-rooted reader and a release of an empty stack; a `main` here keeps its
  stack empty or hands it to a caller (no list can be freed before Parts B and C); each row of items 4, 7, 8 and 12
  with a twin failing for that reason at that line; a null and a non-null list at each contract; a loop that calls
  `stack_push` (refused: a predicate loop that uses `s`); one pin per refused form of items 1, 3, 4 and 5 and per
  listed limit of §1 that Part A decides; F1 and F2. lint-owner: item 14's rules for these shapes, with twins.
- **Pages** (the orchestrator, in Commit 1): F1's three sentences.
- **Proofs** (each part's, before its commit): `vprdiff` against the base (no existing file changes);
  `rejections.py --base` (only the Flips); the VIR self-test; both lint commands 0 refused; `run_tests.py
  --check-headers`; `scripts/format.sh --check` (a new `src/` file before the commit that adds it);
  `check_doc_examples.py` when a page or example changed; `viper_mutate.py` on the new must-fail tests.
- **Audit A** (one full round, 90 minutes; a fix gets a 30-minute re-read): the unit beside its site against
  vacuity, with S58 (c); that no source but item 4's reaches a list leaf and no traversal meets one; the rows
  complete against Viper's own exhale and `fold`; that the null exemption hides no token; that no fold on demand
  can run in an ordinary loop; the value rule. **Audit AL** (60 minutes, in parallel): hand-written Viper that
  passes item 14's rules while Silicon reads what the encoder never writes. **Commit 1. Split point.**

**The full check and the close** (every session): `CERASTES_LONG=1 scripts/check.sh` once, after the last code
change; red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; still red: the owner at
once. Cleanup and documents: `.claude/agents/orchestrator.md`, "Closing the session".

## 4. Session 2: Part B, Part C

A new baseline at session 1's tip. Read this plan, the handoff, record 0071.

**Part B: Commit 2, the inserted `unfold` and the written forms (items 6 and 9).** edg-backend: the reader's
insertion rule and its refusals, the annotation check (F4), the written spelling in `fold_statement`. il-analyst: the
guarded `unfold` in `fold_stmt`, the checker's rules for the flag. test-mutator: about 40 files: `stack_pop`, a
reader two nodes deep with and without the written `fold`, each statement kind of item 6, a dereference through a
load (the listed `permission` error), a `free` that drops the rest, pins. lint-owner: the guarded `unfold`. **Audit
B** (90 minutes): every rule keyed on a `fold` statement sees the inserted one; the guard cannot skip an `unfold`
and then verify; no statement kind dereferences a node without the rule or a refusal. **Audit BL** (45 minutes).
**Split point.**

**Part C: Commit 3, loops and the measure (items 10 and 11, item 8 at a loop's entry and back edge).** edg-backend:
the invariant's instance, the measure implied and written, `predicate_loop_ok` and `settle_predicate_loops` for item
11. il-analyst: the loop trigger in `stmt_holds_fold` and the folds in `loop_unit_rows`, in one step;
`check.cpp`'s `predicate_loop_rules`; `decreases P(v)`; the list leak rows at the back edge; S58 (a)'s
`stack_dispose` emitted and compared line by line (a place built for a `requires` site is a defect of the step,
fixed under item 11's rule). test-mutator: about 45 files: both dispose forms, the measure in both spellings with
S58 (m)'s twins, a list open at the loop's entry and at its back edge (folded on demand; two nodes open:
`permission`), a list loop inside an ordinary-looking outer loop (the outer one is a predicate loop), an ordinary
loop that only reads the header (verifies) with a twin, a walk that keeps its list (the listed `leak`), a user's
predicate loop beside a `requires` block site (verifies) with a twin, each refused `requires` atom; F6. lint-owner:
the measure, the folds at a loop, the `requires` site beside a predicate loop. **Audit C** (120 minutes): no cell or
token twice with the sites in the frame, for a list and for a user's predicate; every fold a loop can hold meets
a leak row, nested loops included; the plugin's reads framed at every place; the two spellings one meaning.
**Audit CL** (45 minutes). **Split point.** With time left, Part D.

## 5. Session 3: Part D, the row's close

**Part D: Commit 4, the consumer, the pages, the tutorial.**
- test-mutator: `tests/memory/own_list_stack.c` from `port.md`, with twins (a pop of a possibly empty stack, a pop
  that drops the rest, a dispose without its loop, a use after dispose, a cycle `n->next = n`); about 10 doc
  examples.
- The orchestrator (every example a test): `memory.adoc`, "Owning fields" gains "A structure that owns more of its
  own kind" (what the list is, the two spellings, what cerastes folds and how far, the limits of §1);
  `annotations.adoc` (`fold`, `unfold` and `decreases` over a list; the cycle sentence); `error-messages.adoc` (the
  new texts); `tutorial/lists.adoc` gains "The same stack with owning fields" before "What is next";
  `scripts/build_docs.sh`, `check_doc_examples.py` and `--html build/doc`. **Audit D** (30 minutes).
- **The row's close:** record 0071 accepted with its As built sections; `plan.md`'s row to Done;
  `internal/notes/m4.5f.md` for M4.5f5 and M4.5f3; `internal/notes/m8.md`; the full check; the close.

## 6. Ensemble

The orchestrator (Opus at `xhigh`: record 0071, the pages, every commit, each briefing at spawn), the
soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents with disjoint files:
- **edg-backend:** `src/backend`, `src/driver`, the build; P89; baselines, regenerations and `rejections.py`;
  `internal/encoding.md`, `internal/il-inventory.md`.
- **il-analyst:** `src/vir`, `src/viper` (one holder of `lower.cpp`); S58 (under `build/`); the self-test cases.
- **test-mutator:** `tests/`, the doc examples, the harness (`run_tests.py`, `viper_mutate.py` and their tests),
  pins, twins; `viper_mutate.py` runs.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py` and its tests.
Agents never call the advisor, write each report to `build/m4.5f4/s<n>/<role>-report-<k>.md` too, keep to their
share of the 12 verifier runs, are replaced from their state file when their context runs low (a fix goes to a
fresh agent), and stop every process they start. Every reader and lint rule is briefed as positive identification.

## 7. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, VIR self-test, `rejections.py`) | Step 0; each session's start | recorded |
| P89's probes; S58's fixtures; S58 (e)(ii)'s run | Step 0 | §2's tables |
| the proofs of §3 (Part A's list) | before each of Commits T to 4 | as §3 says |
| `scripts/test_run_tests.py` | Part T | pass |
| the lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`) | before Commits 1, 2, 3 | pass |
| new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written (question 160) |
| `viper_mutate.py` on the new must-fail tests | Parts A, B, C, in a background lane | each new check row killed |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | Commit 1 (the changed pages), Part D | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 8. Questions and stop rules

Settled before the session: Q-S2-1, Q-S2-2, 555 to 561 (Context). A question goes to the advisor first; one that
blocks a commit or a part goes to the owner at once (the question dialog, a push notification first). **Stop and
ask:** an outcome outside P89's or S58's tables; an `expect:` line outside §1's Flips that would change; an
existing program's Viper or map that changes; a wrong program that verifies and has no fix inside the item; a
fixture or test over 120 s that no narrowing brings down. A form the work turns up that is not in §1 is pinned at
once with M8 as its home and listed as a deviation.

## 9. Acceptance

Session 1: Commits T, 1a and 1; the full check green; the cleanup reported per machine; the status entry (60 lines
at most, the start-up reading measured, sessions used against 3) and the handoff (250 lines at most). Session 2:
Commits 2 and 3. Session 3: Commit 4; record 0071 accepted; the row closed in `plan.md`, M4.5f5's notes written. A
fourth session is reported the moment it is foreseen.
