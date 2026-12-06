# M4.5f2 Recursive predicates (sessions 1 to 4): plan

Planned 2026-12-06 for the orchestrator's ensemble, approved by the owner the same day.

## Context

M4.5f1 is closed: a predicate that owns one allocation verifies end to end (record 0069). The next row of M4
(`plan.md`, "The order of what is left", row 1) is M4.5f2: recursive predicates, so that a linked list verifies
(M4's acceptance: push, pop, length with a recursive predicate), with the ports of VeriFast's
`tutorial_solutions/stack.c`, `sum.c` and `popn.c` and the tutorial chapter "Predicates and a linked list". Today a
predicate's body is exactly `return cerastes_owns_block(p);`, an instance is never null, a getter applies nothing,
and predicates and loops do not meet.

**Settled with the owner at this planning** (questions 549 to 554, `internal/questions.md`; every option of every
question was fail closed):
- 549 (the handoff's): "Follow recommendation": the `-D` route of `cerastes_old_value`'s `typeof` is a listed limit, M8.
- 550 "Bound in the predicate": a list's length is a recursive getter of type `int`, whose `1 + …` cerastes checks for
  overflow; the bound is a **value clause** of the predicate (`nodes_count(n->next) < INT_MAX`), checked at a `fold`
  under a **new error category `fold`**. Value clauses are built in this narrowest form only.
- 551 "both explicit or implied": a getter that applies itself may carry `CERASTES_DECREASES(P(p))` or no measure.
- 552 and 554: recursive `owning` fields are **their own flat row, M4.5f4, right after this one** (planned on the
  predicate code as built; 2 sessions, likely 3). This row builds nothing for it; the form stays rejected, its
  message naming M4.5f4.
- 553 "One row, three sessions", asked as "3, likely 4" against the row's 1 (2). **This plan has four:** the cold
  read sized Part D (predicates in loops) at a whole session, as M4.5f1's Commit 2 was, so the pages, the tutorial
  and the close are session 4 ("Against depth", rule 3: reported, not discovered).

**Settled by the planner with the advisor, for the owner's review:** `sum.c`'s accumulator and result are `long long`
(as for `cell.c`'s `+=`, VeriFast should accept its sum only with overflow checking off: the port's header
confirms it); a parameter named like its predicate is renamed (in C it hides the predicate inside the contract);
an argument that is not a variable goes through a local; a getter in a `check`, an atom beside an instance, two
nested instances and fact (ii) for getters have no consumer (M8); a loop whose invariant holds an instance
refuses every other carrier of heap memory (item 11).

**The owner's reference** (DiVincenzo 2023, Gradual C0 on Viper and Silicon; `internal/notes/references.md`) agrees
with this design where they meet (written `fold` and `unfold`, a guarded list predicate, an instance over the
walking pointer in a loop invariant). What it adds is for later rows: a traversal that keeps its list needs a
segment predicate and lemmas (M4.5f3), and inferring folds is heuristic (M4.5f4).

Record **0070 (Recursive predicates)** is filed by session 1 from §2 before code (invariant 6); from then on the
record wins over this plan. Surveys behind this plan, verbatim: `internal/pending/m4.5f2/planning/` (`code.md`: the
predicate and getter code as built and its traps; `loops.md`; `silicon.md`; `pins.md`; `cold-read.md`; `port.md`:
the hand-port all three ports are cut from). "The traps" below are `code.md`'s section 2.

## 0. Start (session 1)

- **The owner's command:** `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.5f2 -b m4.5f2 main`,
  then `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f2 && claude --agent orchestrator --model opus --effort xhigh`,
  first message `M4.5f2, session 1, from Step 0 (.claude/plans/m4-5f2-recursive-predicates.md)`. Later sessions:
  the same worktree, `M4.5f2, session <n>, from Part <X>` as the handoff says.
- **Worktree** `.claude/worktrees/m4.5f2`, branch `m4.5f2`; no submodules and no build yet (Step 0). Session
  directory `build/m4.5f2/s<n>` (state log, `<role>-state.md`, `<role>-report-<k>.md`).
- **Read at start (about 95 KB):** this plan (41); `internal/handoff.md` (13); `code.md` section 2 (5) and
  `loops.md`'s "Decisions for the plan" (1); record 0069 items 3 to 8 and 10 (9); record 0062 items 6, 8 (to
  "(iii)") and 9 to 11 (12); record 0038 item 3 (5); record 0047 item 10 (5). Nothing else at start.
- **Tests** on this workstation; the full check the fastest way (handoff §4: the box lane stands at `35aeaa50`, so
  the bundle is `35aeaa50..m4.5f2`). **Builds:** `flock build/m4.5f2/build.lock cmake --build build/cmake`.
- **Machine limit (handoff §4): 12 concurrent verifier runs in all.** Shares, stated in every briefing:
  test-mutator 6, il-analyst 3, edg-backend 1; the auditor 4, and only while no `run_tests.py` or `viper_mutate.py`
  run is active; batches through `xargs -P` or `--jobs` only.
- **Advisor checkpoints:** after P88 and S57 (before record 0070 is filed); before Commits 1, 2 and 4; before each
  close.

## 1. Scope, with each form's consumer

| Form built | Consumer |
|---|---|
| A predicate body with the null guard `p == NULL \|\| (…)`; a block atom on a structure with pointer-to-structure members; one nested instance `Q(p->m)` (recursive or of another predicate) | `stack.c` (`nodes`, `stack`) |
| A value clause in a body: a comparison of constants and getter applications over the nested instance; the category `fold` | `stack.c`'s `count` (question 550) |
| An instance whose pointer may be null, in `requires`, `ensures`, `fold`, `unfold`; a null constant as a `fold`'s argument | `stack.c:29` `close nodes(0, 0)`; `sum.c`'s `nodes_get_sum` |
| A getter that applies a getter (itself or another) to the nested instance's argument; a getter's `ensures`; its measure, written or implied | `stack.c` (`nodes_count`, `stack_count`); question 551 |
| `fold`/`unfold` in a function that holds a loop, and in a loop body; an instance, a getter application and `cerastes_old_value` in a loop invariant | `popn.c:105` and `:119`; M4.5f3's `push_all.c`, `reverse.c` |
| A getter application as a loop's or a function's measure | `sum.c`'s and `popn.c`'s dispose loop and `nodes_get_sum` |
| The linked-list pair tests and the tutorial chapter | M4's acceptance; `plan.md`, "Docs" |

**Not built: each rejected at its C line, pinned, with this home** (the notes files get them at the planning's close):
- **M4.5f4:** an `owning` field that closes a cycle (record 0055 item 2).
- **M4.5f3:** a value parameter or a second pointer parameter of a predicate (its ports' `nodes(node, values)` and
  `lseg(first, last, count)`; its planning applies the consumer rule).
- **M8:** `?:` or any condition but the exact guard in a body (`pred_reject_body_condition.c`,
  `pred_reject_body_recursive.c`'s inner guard); a value clause that reads a member or computes; a second nested
  instance (a tree); mutual recursion among predicates; a `static_assert` in a body; a pointer member that is not a
  pointer to a structure; an atom beside an instance in one contract; an instance over a global, a loaded pointer
  or an offset in a contract, a `fold` or an `unfold`; `unfold` of a null constant; two null instances of one
  predicate at one call or in one invariant (a false alarm at the `a != b` row); a getter application or
  `cerastes_old_value` in a `check`; `cerastes_old_value` in a `requires`, a `decreases`, a `pure` function's
  contract; a getter application inside a measure's arithmetic, or (outside `cerastes_old_value`) in an invariant
  that does not hold its instance; a getter whose value applies a function that is no getter, or a getter anywhere
  but on the nested instance; a pointer leaf read as a value; the direct form over a nullable predicate or applying a
  getter; fact (ii) for a getter; a call of an instance-holding function inside an expression or with a loaded
  argument; a predicate loop beside another carrier of heap memory (item 11); mutual recursion among `pure` functions
  and a `pure` function reached through its own contract (0062 item 10); an instance in a `do … while (0)` invariant;
  and every other form that `pins.md` marks STAYS (a pointer-to-pointer parameter, a block atom off the parameter,
  the getter shapes of 0069 item 8, a `pure` function that is no getter in a measure).

**Flips (pre-approved; no other `expect:` line changes, else stop and ask). Each lands in the commit that lifts it.
A lifted pin is retired (its file deleted) and replaced by new tests, never re-expected in place: a positive needs
`native-ok` and an `error` twin (`run_tests.py --check-headers`), and F1's two files would not verify as they
stand (`use()` ends holding its instance: a `leak`).**
- F1 (Commit 1): `tests/memory/negative/pred_reject_pointer_member_block.c` and the doc example
  `doc/modules/ROOT/examples/memory/predicate_list_node_rejected.c` are retired; a new example of a list-node
  predicate takes its place on the Memory page, with the paragraph "What a predicate over heap objects cannot do
  yet", in that commit.
- F2 (Commit 2): `tests/memory/negative/pred_get_reject_getter_ensures.c` is retired (an unproved `ensures` is now a
  `postcondition` error at the getter's `return`, in a new test).
- F3 (Commit 4): `pred_reject_fold_in_loop_function.c` and `pred_reject_instance_in_invariant.c` are retired; in
  `pred_get_reject_old_value_forms.c` the case at L45 (`in_invariant`) is retired **in place**: its `expect:` line
  becomes a comment line and its function comment lines of the same count, so no other `@ L<n>` moves.
- F4 (Commit R, messages only; every `expect:` line unchanged): the other files of `pins.md` (30 test files; the doc
  example `annotations/predicate_in_range_rejected.c` with the Annotations page's list `predicates-not-yet`) and
  the texts in `encode.cpp` and `check.cpp`, the comment at `lower.cpp:30964`, `lint_viper.py:5019` with
  `test_lint_viper.py:22750`: each staying form names its home of the list above (M4.5f4 for the two owning-field
  pins, `encode.cpp:32951` and `check.cpp:500`); a text for a lifted form waits for the commit that lifts it.
- F5 (a class `pins.md` could not grep, since it searched for "M4.5f2"): the VIR self-test `rc` cases and the lint's
  self-test cases that assert a refusal this plan lifts. Their owners list them at Step 0 by rule (`check.cpp`:
  `fold_loop_rule`, `predicate_rules`, `instance_node`'s and `instance_argument`'s positions, `apply`'s getter
  positions, `old_value_node`, the case `pred_writes_in_unreachable`; the lint: a `pg_` `ensures` or non-empty
  `decreases`, `pg_` in an `invariant` or a `decreases`, a predicate body's lines, `fold` of `null`, a leak row's
  exemption); each is retired or made a positive case in the commit that lifts its rule and named in the status.
- `<cerastes.h>` does not change, so no golden changes.

## 2. Record 0070: Recursive predicates (rule text; revised only by P88's and S57's tables and by the audits)

Amends 0069 items 1 to 8, 10 and 12; 0062 items 1, 3, 6 to 11; 0013 items 1 and 4; 0038 items 3, 5 and 6; 0039 item
8; 0047 items 7 and 10; 0011 item 10; 0055 item 2 (its home); 0067 item 15 (a). New category **`fold`**; no new tag;
facts P88, S57.

1. **A read predicate's body** (amends 0069 item 1). Its one parameter `p` points to a `bool`, an integer, an
   enumeration, or a structure whose members are those or **pointers to a structure** (links). The body is `return
   B;` or `return p == NULL || (B);` (**the guard**, in exactly this spelling, the one a guarded atom has today:
   `tests/memory/framed_guarded.c`; the predicate is then **nullable**). `B` is `cerastes_owns_block(p)`, then at
   most one **nested instance** `Q(p->m)` (`m` a link whose pointee is `Q`'s parameter's pointee; `Q` the predicate
   itself or a read predicate whose body does not reach it), then **value clauses**, each `e1 op e2` with `op` a
   comparison and each operand an integer constant or `g(p->m)`, `g` a getter whose `requires` is exactly one instance
   of `Q` and `p->m` the nested instance's argument. A clause is lowered as a contract's comparison is, with C's
   conversions (`u < -1` on an `unsigned` getter compares with the converted constant); it holds no operation that
   has an obligation, so a predicate has no definition check. Every rule is positive identification: any other body
   is tag `predicate` at the predicate, once, naming §1's home. **Reading** (traps 6 and 7): the signatures of every
   read predicate and getter are read first, the bodies second; no placeholder is ever read as "already reported";
   the predicate graph (an edge per nested instance) has no cycle but a self-loop, and `check.cpp` has the same rule.
2. **VIR.** `Function::predicate` carries its body as data (nullable, the nested instance's callee and member path,
   the value clauses); `predicate_decl`, `fold_stmt` and `pg_…__wf` are driven by it, never by the parameter's type
   (trap 1). An instance's argument is a `Formal` or the result (contract), a local (`fold`, `unfold`, invariant), the
   null constant (`fold`), or the body's own link (in a body; under an unfolding). `check.cpp` backstops every
   position rule of items 1 to 12.
3. **Viper.** **The unit of an instance `Q(a)`, wherever it stands** (a contract, a body, an invariant): for a
   predicate that is not nullable `a != null && acc(Q(a), write) && acc(lvloc(block_of(a)).lv, write)` (0069 item
   4's line); for a nullable one `acc(Q(a), write) && (a != null ==> acc(lvloc(block_of(a)).lv, write))` (never an
   unguarded liveness `acc`: two null instances would hold one cell twice, an infeasible state: trap 2). The
   predicate: 0069 item 3's lines (a link leaf as an ordinary block atom writes a pointer leaf:
   `tests/memory/heap_block_then_load.c`), then the nested unit, then each value clause over `pg_…(leaf)`; all under
   `p != null ==>` when nullable. A predicate of 0069's shape keeps its Viper byte for byte.
4. **An instance in a contract** (amends 0069 item 4): the unit. Rows at a call and a return: held; non-null (not
   for a nullable predicate); liveness (`a != null ==>` for a nullable one); `a != b` per pair, strict. `f__wf`: `a
   != null` only when not nullable. The rest of item 4 stands (bodied functions only, no atom beside, one instance
   per pointer per list, calls stand alone, arguments constants or variables).
5. **Liveness** (amends 0069 item 5): the liveness cell of a block that an instance holds is beside that instance:
   at top level, or inside the body that nests it. After an `unfold` the holder has the nested unit at top level,
   so a null test, a copy and a `free` of the link find their liveness (0028 items 3a and 16).
6. **`fold` and `unfold`** (amends 0069 item 6). The argument is a pointer variable as before; a `fold`'s may be a
   null pointer constant (P88 (c)). A function that folds may hold loops (item 11). **`fold P(a)`**, every row under
   `a != null ==>` when `P` is nullable, in the body's order: the block atom's rows as 0069 item 6 writes them; for
   the nested instance: held (`permission`: "folds `nodes(n)` without holding `nodes(n->next)`"), non-null when `Q`
   is not nullable, its liveness; for each value clause one row, category **`fold`**: "folds `nodes(n)` while
   `nodes_count(n->next) < INT_MAX` may not hold" (a note at the clause). Then `fold acc(P(a), write)`; Viper's
   `fold.failed` stays `internal` and is never the only check (trap 10). `unfold`: as 0069.
7. **Leaks** (0069 item 7 stands). A null instance held at a function's end is reported, as VeriFast reports it;
   the ports unfold it. Every allocation is a top-level token or inside a top-level instance, since only a `fold`
   moves a token inward.
8. **Getters** (amends 0069 item 8; 0062 items 3, 6, 9 to 11).
   - **`E`** may also hold `p == NULL` and `p != NULL` over an instance parameter, and applications `g(p->m)`: `Q(p->m)`
     is the nested instance of the unfolded predicate's body and `g` a getter whose `requires` is exactly one instance
     of `Q`, the getter itself included. A link is read only as that argument. Among getters the only cycle is a
     self-application (0062 item 10, whose graph has no edge for a `requires` instance or a value clause: item 1's
     rule covers those).
   - **Measure** (question 551): a getter that applies itself carries `CERASTES_DECREASES(P(p))`, exactly the instance
     its body unfolds and nothing else, or no measure; a measure on any other getter is `unsupported_annotation`
     (today four sites refuse the form: `encode.cpp:8544`, `:8100`, `:8104`, `:10436`). The Viper function has
     `decreases P_…(p)` exactly when its body applies it, an empty `decreases` otherwise; `missing_decreases` never
     fires for a getter. Silicon's termination plugin proves it (the nested instance is smaller; no `import`:
     `silicon.md` section 1); `termination.failed` maps to `termination` at the application. **Invariant 2:** the
     reader makes a non-decreasing getter unwritable in C, so the must-fail tests are the rejection pins (a getter
     applied to `p` itself) and a `.vpr` twin of S57 (b).
   - **`ensures(r, C)`**: `C` a conjunction of comparisons of `r` and integer constants. Viper `ensures` lines, proved
     by Silicon; `postcondition.violated` maps to `postcondition` at the getter's `return` (0062 item 11's row).
   - **The Viper function:** `unfolding acc(P(p), wildcard) in V`; under a nullable `P` each leaf read and each
     application over the nested instance is written `(p != null ? X : d)` (0062 item 6's `ite` form), and each
     application of the function itself begins a line (the map is keyed by line). **Its guard is the body's guard,
     never `instance_in_view`'s** (trap 3: that guard is false there and the function would silently be 0).
   - **`pg_…__wf`** assumes, under the body's guard and never unconditionally, the block atom's pure lines, each
     leaf's range and the body's value clauses over the same `hva_` ghosts `E` uses; its rows: a leaf read or a nested
     application where `p` may be null (`null-dereference`: "reads `n->next` under `nodes(n)`, which holds no object
     when `n` is null"), fact (i) for each ghost, `E`'s own obligations. No fact (ii) (a listed limit).
   - **Positions** (amends 0069 item 8): an application also stands in a getter's `E` and a predicate's value clause
     (the nested form only), in a loop invariant (item 10) and as a measure (item 12). The direct form (0069 item 9)
     is refused over a nullable predicate and still applies nothing.
   - **Why it is sound** (audit B reads this): `P` is a least fixed point, so a held instance has finite depth; a
     getter's value is defined by induction on it, the plugin checking the step; a value clause applies a getter
     only to the strictly nested instance; `pg_…__wf` assumes only what holds wherever the function is applied.
   - **The accepted warning** (0062 item 11): S57 (g) decides whether the readers change.
9. **`cerastes_old_value` in a loop invariant** (amends 0069 item 10): `e` as in an `ensures`; each argument is a
   parameter the function never assigns (0065 item 14's rule), **and the function's `requires` holds an instance of
   each predicate the getter requires over that parameter** (checked by the reader: `unsupported_annotation`
   otherwise, so the guard is never false and no framing row is owed). Viper: `old((G ? pg(args) : d))`. The
   invariant itself need hold no instance.
10. **An instance in a loop invariant** (amends 0038 item 5, 0069 item 4): a top-level `&&` conjunct of a
    `CERASTES_INVARIANT` of a `while` or `for` loop; its argument a pointer variable (a parameter or a local, unmarked,
    address not taken; the loop may assign it), the argument of at most one instance of that loop. Viper: the unit.
    Rows before the loop and at the back edge: per instance held, non-null and liveness as item 4, and `a != b` per
    pair, strict (`permission`: "this loop's invariant needs `stack(s)`, which the function does not hold when the
    loop begins" / "… when an iteration ends"), so Silicon's own invariant checks never fail first. A getter
    application in an invariant's own state is over an instance of the same invariant written before it; its
    framing row (`perm(P(a)) > none`) stands at both places, its value is `(G ? pg(a) : d)`; any other such
    application keeps today's `unsupported_annotation` at the application. Item 9's old values are not under this
    rule.
11. **A predicate loop** (amends 0038 item 3, 0047 items 7 and 10, 0069 items 6 and 7) is a loop whose invariant
    holds an instance, or that holds a `fold` or an `unfold` anywhere inside it (condition, body, step, nested loops).
    In it:
    - each pointer variable that 0047 item 10 would give a heap place (as `loop_places` decides today: used
      anywhere in the loop, its invariants and measure included, and declared outside it) is the argument of an
      instance of the invariant, and is a **holder** (case splits only, as an owning local is: `lower.cpp:23125`):
      its block's liveness is the unit's, not a snapshot (an entry snapshot would count it twice, and a loop that
      frees its entry block could never pass its back-edge row: `loops.md`). Any other such variable:
      `unsupported_statement` at the loop, M8.
    - **no other carrier of heap memory:** a predicate loop that would carry a parameter atom's place or range (0038
      item 3, 0060 item 11) or a loop owner (0052 item 3, 0054: an `owning` local, an owner in memory) is
      `unsupported_statement` at the loop, M8, with `check.cpp`'s backstop: such a carrier can hold the liveness
      cell or the token of a block that an instance also holds. The places left are cells of open scopes, which are
      never an instance's (a predicate folds only over a block with a free token). `writes_in` records nothing
      for a `fold` or an `unfold`, here and where `need_lb` reads a whole body (`lower.cpp:22449`): neither writes.
    - both leak rows stand at the back edge: the token row (0047 item 7; an `unfold` brings a token to top level) and,
      per read predicate, `forperm x: Ref [P(x)] :: E`, `E` the disjunction of `x == a` over the invariant's instances
      of `P`, or `false`.
    - cells that an `unfold` before the loop gave are reached only through a refused variable; unused, they stay in
      the frame (`stack_dispose`'s `free(s)`).
    Any other loop is lowered as today, byte for byte (an instance held outside it stays in the frame; a call in
    its body that needs it fails at its held row, 0069's listed limit); a `fold` or `unfold` outside every loop no
    longer refuses the function.
12. **A getter application as a measure** (amends 0013 item 1, 0062 item 1, 0038 item 6, 0039 item 8): a component
    of a loop's or a function's `decreases` may be `g(a)` alone: for a loop, over an instance of its invariant; for a
    function, over an instance of its `requires` with `a` a bare parameter. Viper: `(G ? pg(a) : 0)` in the
    `decreases` of the `while` or the method (the plugin reads a loop's at the top and the end of the body, the
    caller's in its entry heap and the callee's at the call). Framing: the loop's rows of item 10, which stand
    before the plugin's check; `f__wf`'s `prior ==> G`; at a call the callee's instance rows stand first.
13. **The lint** (G rules, default deny, every captured name and number looked up; record 0067): the predicate body
    of item 3 (the guard once, the link leaf's lines, one nested unit, the value clauses); the unit in a `requires`,
    an `ensures` and an `invariant`; `fold` over `null`; the rows of items 4, 6, 10 and 11; a `pg_` function's
    `ensures` lines, `decreases P_…(x)` exactly when its body applies it, the guarded body with a self-application
    per line, its `__wf` assumptions under the guard; `pg_` applications in an `invariant` (after their unit) and
    alone in a `decreases`; a predicate's value clause; the back-edge exemption over the loop's instance variables
    (**0067 item 15 (a) amended**); `old((G ? pg : d))` in an `invariant`. No new token: item 17's allow-list is
    unchanged.
14. **The category `fold`** (amends 0011 item 10): "a `fold` may not satisfy a value clause of its predicate",
    reported at the `fold`. In the commit that adds it: `vir.h`, `lower.cpp`, `DRIVER_CATEGORIES` and the pinned
    set (`scripts/run_tests.py`, `scripts/test_run_tests.py`), `tests/README.md`'s row, record 0011's row,
    `internal/encoding.md`, the Error messages page's `== fold` section with its example (`check_doc_examples.py`
    rule h, a source rule) and the count "twenty-one" on the Error messages and Verifying pages, or the full
    check is red.

**P88** (edg-backend, 60 minutes; both modes; results to `internal/il-inventory.md`, chapter M4.5f2):

| Probe | Expected, then build | Otherwise |
|---|---|---|
| (a) `nodes`'s body of `port.md` | `eok_lor` of the null test and an `eok_land` chain; `n->next` as P87 (e) | stop and ask |
| (b) declaration order: a `predicate` prototype, the getter, the predicate's definition | read in both modes, no diagnostic: the ports' idiom | a contract-less getter prototype first; else stop and ask |
| (c) `CERASTES_FOLD(nodes(NULL))` | a null pointer constant under its conversion, identifiable in both modes | the ports use a local; a null argument stays rejected (M8) |
| (d) `CERASTES_DECREASES(nodes(n))` on a getter; `CERASTES_DECREASES(nodes_count(n))` on a loop and a function | accepted by the front end | stop and ask |
| (e) an instance and `cerastes_old_value(stack_count(s))` in a `CERASTES_INVARIANT` | the shapes an `ensures` has (0069 item 11's excusal covers the attribute) | stop and ask |
| (f) `port.md` whole under clang and gcc, `-Wall -Wextra -Werror`; a parameter named like its predicate (the Adaptation's reason: recorded) | clean | change the idiom; else stop and ask |

**S57** (il-analyst, 150 minutes, 3 runs at once; hand-written Viper **in exactly the emitted style of items 3 to
12, the `(p != null ? … : d)` guards included**, under `build/m4.5f2/s1/s57/`; each positive with failing twins;
test-mutator files them as `tests/viper-smoke/memory/s57_*.vpr`):

| Fixture | Expected, then build | Otherwise |
|---|---|---|
| (a) `stack.c` whole: the two predicates, the getters with `ensures` and `decreases P_nodes(n)`, their `__wf` methods, every function with its rows and `f__wf`; twins: `pop` without `0 < count`, `push` without the bound (the `fold` row), a missing `fold nodes`, a use of `n` after it is folded away, a kept `nodes`, a wrong count | verifies; each twin one error at its row; no warning line; no file over 120 s | stop and ask |
| (b) termination: no `import`; a getter applied to `n` itself fails `termination.failed`; `pg_stack_count`'s empty `decreases` passes | as written | stop and ask |
| (c) in a method: `count(h) > 0 ==> h != null` before any `unfold`; `count(h) == 1 + count(next)` after `unfold` | both proved | stop and ask |
| (d) `popn.c`'s two loops by items 9 to 12 (holders, units, `old(pg)`, `decreases pg`, the back-edge rows, `free(s)` after the loop); twins: no instance in the invariant, the last `unfold` left out (`leak`), a traversal that drops its nodes (the token row), a measure that does not decrease | verifies; each twin one error at its row | stop and ask (the loop design has no fallback) |
| (e) `nodes_get_sum`: the method's `decreases pg`, the recursive call after `unfold`; twin: a call on `n` itself | verifies; the twin fails `termination` | stop and ask |
| (f) feasibility: `assert false` fails after each contract and invariant of (a), (d), (e), null and non-null; two null instances are feasible; the unguarded liveness line makes `assert false` pass (trap 2's fixture) | as written | stop and ask |
| (g) the warning of 0062 item 11 over every fixture | on no correct fixture: both readers stay `pf_`-only, their refusal tests kept | on a correct fixture: **Part W** before Commit 2 (the auditor traces the argument in the pinned Silicon, 60 minutes; then the readers take `pg_`, with their tests and 0062 item 11's wording); untraceable: stop and ask |

## 3. Session 1: Step 0, Part R, Part A

Hours from the start: Step 0 and the spikes to 3.5; record 0070 filed by 4; Commit R by 4.5; Commit 1a by 6; audits A
and AL done by 9; the full check from 9.5.

**Step 0.** edg-backend: the submodules with `--reference`, `silver` inside Silicon, `scripts/bootstrap.sh`
(handoff §4); the baseline into `build/m4.5f2/s1/base` (`scripts/regen_vpr.py`, the VIR self-test,
`scripts/rejections.py`); then P88. il-analyst: S57, once bootstrap has built the Silicon jar. test-mutator and
lint-owner: F5's lists; test-mutator pre-registers Part A's tests from §2. The orchestrator drafts record 0070
and files it when both tables are in (advisor first).

**Part R: Commit R.** F4: edg-backend the texts in `encode.cpp`, il-analyst those in `check.cpp` and `lower.cpp`,
lint-owner the lint's with its test, test-mutator the `Pins:` lines and the doc example's comment, the
orchestrator the Annotations page's sentence. Proof: `rejections.py --base` shows message changes only; the VIR
self-test 0 problems; the regeneration identical; `test_lint_viper.py`. **Audit AR** (15 minutes): the `src/` diff
changes texts only.

**Part A: recursive bodies without value clauses (items 1 to 7 less the clauses).**
- **A1, loud plumbing, behaviour-neutral** (il-analyst, the one holder of `lower.cpp`; edg-backend the two-phase
  reader): the VIR body as data, the checker's rules, the lowered nodes; every site of the traps 1, 2, 5, 6, 7, 10
  and 11 gets its explicit branch, an internal error until its step. **Audit A1** (30 minutes: the branches against
  the traps). **Commit 1a. Split point.**
- A2: the reader of item 1 (guard, links, the nested instance; a value clause still refused, naming Part B) and the
  Viper predicate. A3: the unit in contracts, calls, returns, `f__wf` (items 3 to 5). A4: `fold`/`unfold` rows from
  the body, the null constant. Each step with self-test cases and a byte-identical regeneration.
- test-mutator: about 45 files (`tests/memory/pred_rec_*.c`, twins and pins in `negative/`): `nodes` and `stack`
  without a count (create, push, a guarded pop, dispose of an empty stack); each row of items 4 and 6 with a twin
  failing for that reason at that line; a null and a non-null argument at each contract; one pin per "not built" form
  that Part A's reader decides; F1 with the Memory page's new example (the orchestrator its paragraph).
- lint-owner: item 13's rules for Part A's shapes, with twins.
- **Pages:** each lifting commit strikes what it lifts from the Annotations page's list `predicates-not-yet` and
  the Memory page's "cannot do yet" paragraph (the orchestrator).
- **Proofs** (each part's, before its commit): `vprdiff` against the base (no existing file changes);
  `rejections.py --base` (only the Flips); the VIR self-test; both lint commands 0 refused; `run_tests.py
  --check-headers`; `scripts/format.sh --check`; `check_doc_examples.py` when a page or example changed;
  `viper_mutate.py` on the new must-fail tests (record 0067 item 16).
- **Audit A** (one full round, 90 minutes; a fix gets a 30-minute re-read): the unit against vacuity (null, two
  instances, an instance and the block that nests it); the reader's positive identification (the guard, the nested
  argument, the graph) and that no placeholder drops a clause; `fold` rows complete against Viper's own `fold`;
  liveness after `unfold` on the ports' paths; item 7's sentence. **Audit AL** (60 minutes, in parallel):
  hand-written Viper that passes item 13's rules while Silicon reads what the encoder never writes. **Commit 1.
  Split point.** What is not committed when the full check starts is kept as `refs/tmp/f2-s1-wt`.

**The full check and the close** (every session): `CERASTES_LONG=1 scripts/check.sh` once, after the last code
change; red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; still red: the owner at
once. Cleanup and documents: `.claude/agents/orchestrator.md`, "Closing the session".

## 4. Session 2: Part B, Part C

A new baseline at session 1's tip. Read this plan, the handoff, record 0070, 0062 items 6 and 9 to 11.

**Part B: Commit 2, recursive getters and value clauses (item 1's clauses, item 6's `fold` row, items 8 and 14).**
- il-analyst: B1 the nested application with the body's guard, the guarded reads, `pg_…__wf`'s assumptions and
  rows; B2 the measure and the `ensures` with their map rows; B3 the value clause in the predicate, the `fold` row
  and the category in `vir.h` and `lower.cpp`.
- edg-backend: the getter's reader (the application on the nested instance, the measure written or implied at its
  four sites, the `ensures`), the value clause's reader, the driver's side of the category, `internal/encoding.md`.
- test-mutator: about 50 files (`tests/memory/pred_rec_get_*.c` and twins): a wrong value, a getter over the wrong
  instance, a read on the null path, an unproved `ensures`, both spellings of the measure, the `fold` row's twins,
  pins; the category's harness side (`DRIVER_CATEGORIES`, the pinned set, `tests/README.md`) and the page's example;
  F2. lint-owner: item 13's `pg_` and value-clause rules. The orchestrator: record 0011's row, the page's `== fold`
  section and the two counts, in this commit.
- **Audit B** (90 minutes): item 8's soundness paragraph against the code (the guard never false where the value is
  used; the assumptions under the guard; a measure on every self-application; a value clause only on the nested
  instance); the `fold` row against Viper's `fold`; Part W if S57 (g) asked for it. **Audit BL** (45 minutes, in
  parallel): the lint's new rules. Proofs as Part A's, and `scripts/test_run_tests.py`. **Commit 2. Split point.**

**Part C: Commit 3, `stack.c`.** test-mutator: `tests/memory/verifast/stack.c` from `port.md` in the ports' format
(`tests/memory/verifast/cell.c`: header, Adaptation, Left out, Line map), twins in `tests/memory/negative/stack_*.c`
(a pop of a possibly empty stack, a push without the bound, a missing `fold`, a leaked node, a wrong count, a use
after `stack_dispose`). **Audit C** (30 minutes): each twin fails for its stated reason only. **Commit 3. Split
point.** With time left, Part D's D1.

## 5. Session 3: Part D, Part E

**Part D: Commit 4, predicates in loops and measures (items 9 to 12).**
- il-analyst: D1 loud plumbing, behaviour-neutral (`writes_in`, the holder branch, the invariant's unit, the
  lowering's internal errors of `loops.md` section 2); D2 item 10's rows and item 11's rule and leak rows; D3
  applications and `cerastes_old_value` in invariants; D4 measures. edg-backend: the refusals of `loops.md` section 2
  lifted in the reader, the predicate loop's two refusals, the measure's reader.
- test-mutator: about 45 files (`tests/memory/pred_loop_*.c` and twins): each row of items 9 to 12 with its twin
  (entry, back edge, the pair row, both leak rows, the framing, a measure that does not decrease, an assigned
  parameter under `cerastes_old_value`), each refused carrier, a loop that folds with no instance in its invariant,
  a `fold` in a nested loop, pins; F3. lint-owner: item 13's loop rules.
- **Audit D** (90 minutes): no liveness cell or token twice in a loop (holders and the refused carriers against the
  units); every allocation an iteration can drop meets a leak row; the rows at entry and back edge against
  Silicon's own invariant checks; the entry state under `old`; the measure's framing at each of its places;
  `writes_in`'s silence, in an ordinary loop of a function that folds too. **Audit DL** (45 minutes, in
  parallel). Proofs as Part A's. **Commit 4. Split point.**

**Part E: Commit 5, `sum.c` and `popn.c`.** test-mutator: both ports from `port.md` (`popn.c` is `sum.c` with
`stack_popn`), twins (`popn` with `n` above the count, the invariant without its instance, the dispose loop
without its last `unfold`, a sum recursing on its own argument, a sum's bound that does not follow). **Audit E**
(30 minutes). **Commit 5. Split point.** With time left, Part F.

## 6. Session 4: Part F, the row's close

**Part F: Commit 6, the pages, the tutorial, the acceptance tests.**
- test-mutator: `tests/memory/list_push_pop_length.c` with a recursive `list_length` that returns `nodes_count(n)`,
  and its twins (M4's acceptance); about 12 tutorial examples.
- The orchestrator (every example a test): `tutorial/lists.adoc` "Predicates and a linked list" after "Arrays and
  quantifiers" (a cell again; the list predicate and its guard; the length, its bound and its measure; push and
  pop; a loop that disposes; a recursion over the list; what each mistake reports) with `nav.adoc` and the index;
  `annotations.adoc` (predicate bodies, value clauses, recursive getters, instances in invariants, measures);
  `error-messages.adoc` (the texts of `permission`, `leak`, `null-dereference`, `termination` new here);
  `memory.adoc` (lists; the limits of §1); `verifying.adoc`. `scripts/build_docs.sh`, `check_doc_examples.py` and
  `--html build/doc`. **Audit F** (30 minutes): the examples and the acceptance twins.
- **The row's close:** record 0070 accepted with its As built sections; `plan.md`'s row to Done;
  `internal/notes/m4.5f.md` for M4.5f4 and M4.5f3; `internal/notes/m8.md`; the full check; the close.

## 7. Ensemble

The orchestrator (Opus at `xhigh`: record 0070, the pages, every commit, each briefing at spawn), the
soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents with disjoint files:
- **edg-backend:** `src/backend`, `src/driver`, the build, `scripts/bootstrap.sh`; P88; baselines, regenerations and
  `rejections.py`; `internal/encoding.md`, `internal/il-inventory.md`.
- **il-analyst:** `src/vir`, `src/viper` (one holder of `lower.cpp`); S57 (under `build/`); the self-test cases.
- **test-mutator:** `tests/`, the doc examples, the harness, pins, twins, the ports; `viper_mutate.py` runs.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py` and its tests.
Agents never call the advisor, write each report to `build/m4.5f2/s<n>/<role>-report-<k>.md` too, keep to their
share of the 12 verifier runs, are replaced from their state file when their context runs low, and stop every
process they start. Every front-end and lint rule is briefed as positive identification from its first round.

## 8. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, VIR self-test, `rejections.py`) | Step 0; each session's start | recorded |
| P88's probes; S57's fixtures | Step 0 | §2's tables |
| the proofs of §3 (Part A's list) | before each of Commits R to 5 | as §3 says |
| the lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`) | before Commits R, 1, 2, 4 | pass |
| `scripts/test_run_tests.py` | Part B (the category) | pass |
| new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written (question 160) |
| `viper_mutate.py` on the new must-fail tests | Parts A, B, D, in a background lane | each new check row killed |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | Commits 1 and 2 (the changed pages), Part F | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 9. Questions and stop rules

Settled before the session: 549 to 554 (Context). A question goes to the advisor first; one that blocks a commit
or a part goes to the owner at once (the question dialog, a push notification first). **Stop and ask:** an outcome
outside P88's or S57's tables; an `expect:` line outside §1's Flips that would change; an existing program's Viper
or map that changes; a wrong program that verifies and has no fix inside the item; a fixture or test over 120 s
that no narrowing brings down. A form the work turns up that is not in §1 is pinned at once with M8 as its home and
listed as a deviation.

## 10. Acceptance

Session 1: Commits R, 1a and 1 (or its snapshot); the full check green; the cleanup reported per machine; the
status entry (60 lines at most, the start-up reading measured, sessions used against 4) and the handoff (250 lines
at most). Session 2: Commits 2 and 3 (`stack.c`). Session 3: Commits 4 and 5 (`sum.c`, `popn.c`). Session 4:
Commit 6; record 0070 accepted; the row closed in `plan.md`. A fifth session is reported the moment it is foreseen.
