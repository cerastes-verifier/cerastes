# 0070 — Recursive predicates (M4.5f2)

- **Status:** **accepted** (2026-12-07, M4.5f2 session 2: the row done; see the last "As built" section). Filed
  2026-12-06 (M4.5f2 session 1, before code: invariant 6) as **proposed**, written from the plan's §2
  (`.claude/plans/m4-5f2-recursive-predicates.md`, approved by the owner on 2026-12-06); to be revised only by P88's
  and S57's decision tables (the plan's §2; `internal/il-inventory.md`, chapter M4.5f2; fixtures
  `tests/viper-smoke/memory/s57_*.vpr`) and by the audits (AR, A1, A, AL; B, BL; C; D, DL; E; F). From its filing on,
  this record wins over the plan. Owner decisions (`internal/questions.md`, the block "The planning of M4.5f2"):
  - **549** "Follow recommendation": the `-D` route of `cerastes_old_value`'s `typeof` is a listed limit (M8).
  - **550** "Bound in the predicate": a list's length is a recursive getter of type `int`, whose `1 + …` cerastes
    checks for overflow; the bound is a **value clause** of the predicate (`nodes_count(n->next) < INT_MAX`), checked
    at a `fold` under a new error category `fold`. Value clauses are built in this narrowest form only.
  - **551** "both explicit or implied": a getter that applies itself may carry `CERASTES_DECREASES(P(p))` or no
    measure.
  - **552 and 554**: recursive `owning` fields are their own flat row, M4.5f4, right after this one; this record builds
    nothing for them and the form stays rejected, its message naming M4.5f4.
  - **553** "One row": the row has four sessions (the plan's Context).
  - Settled by the planner with the advisor, for the owner's review: `sum.c`'s accumulator and result are `long long`;
    a parameter named like its predicate is renamed (it hides the predicate inside the contract: EDG error #109 in C
    and in C++, P88 (f)); an argument
    that is not a variable goes through a local; a getter in a `check`, an atom beside an instance, two nested
    instances and fact (ii) for getters have no consumer (M8); a loop whose invariant holds an instance refuses every
    other carrier of heap memory (item 11).
- **Amends** 0069 items 1 to 8, 10 and 12; 0062 items 1, 3, 6 to 11; 0013 items 1 and 4; 0038 items 3, 5 and 6; 0039
  item 8; 0047 items 7 and 10; 0011 item 10; 0055 item 2 (its home); 0067 item 15 (a).

## Context

Record 0069 gave a predicate its narrowest meaning: one pointer parameter, a body that is exactly
`cerastes_owns_block(p)`, an instance that is never null, a getter that applies nothing, and no predicate in or beside
a loop. A linked list needs more, and it is M4's acceptance (push, pop and length over a recursive predicate) and the
consumer of VeriFast's `tutorial_solutions/stack.c`, `sum.c` and `popn.c`. This record admits, each in the narrowest
form those programs need: a predicate body with the null guard `p == NULL || (…)`, a block atom on a structure whose
pointer members point to structures, one nested instance (recursive or of another predicate), and value clauses
comparing constants with getter applications over the nested instance; an instance whose pointer may be null; a getter
that applies a getter to the nested instance, with its `ensures` and its measure written or implied; `fold` and
`unfold` in functions that hold loops and inside loops; an instance, a getter application and `cerastes_old_value` in a
loop invariant; a getter application as a measure; and the error category `fold`. Everything else a recursive
predicate could hold is rejected at its C line with a home (below, "Not built"). Facts: P88 (the IL of the new forms)
and S57 (Silicon on this record's Viper, the loops' included), in `internal/il-inventory.md`, chapter M4.5f2; the table
at the end maps each outcome to the branch it took. The owner's reference (DiVincenzo 2023, Gradual C0 on Viper and
Silicon) agrees with this design where they meet: written `fold` and `unfold`, a guarded list predicate, an instance
over the walking pointer in a loop invariant.

## Decision

1. **A read predicate's body** (amends 0069 item 1; a value clause over a callback, `p->cb != NULL`, `== NULL`, `== f`: record 0076 items 9 and 24). Its one parameter `p` points to a `bool`, an integer, an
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
   the predicate graph (an edge per nested instance) has no cycle but a self-loop (each predicate on another
   cycle is refused at its own definition, once, and so is a predicate whose body nests a refused predicate), and `check.cpp` has the same rule.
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
   null pointer constant (P88 (c); over a predicate that is not nullable, its block atom's null row, `permission`, fails). A function that folds may hold loops (item 11). **`fold P(a)`**, every row under
   `a != null ==>` when `P` is nullable, in the body's order: the block atom's rows as 0069 item 6 writes them; for
   the nested instance: held (`permission`: "folds `nodes(n)` without holding `nodes(n->next)`"), non-null when `Q`
   is not nullable, its liveness; for each value clause one row, category **`fold`**: "folds `nodes(n)` while
   `nodes_count(n->next) < INT_MAX` may not hold" (a note at the clause). Then `fold acc(P(a), write)`; Viper's
   `fold.failed` stays `internal` and is never the only check (trap 10). `unfold`: as 0069.
7. **Leaks** (0069 item 7 stands; beside a loop that keeps its structure, record 0077 item 6 adds rows). A null instance held at a function's end is reported, as VeriFast reports it;
   the ports unfold it. Every allocation is a top-level token or inside a top-level instance, since only a `fold`
   moves a token inward.
8. **Getters** (amends 0069 item 8; 0062 items 3, 6, 9 to 11; one that returns or compares a callback: record 0076 item 24).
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
    rule. **An obligation over an application's value** (an operation of the invariant that applies a getter,
    `cerastes_old_value(stack_count(s)) - i`) knows the value only through the getter's `ensures`, as a method knows
    a `pf_` function's (0062 item 6; S57 (d), D1): without a bound there it is a false alarm, never a proof; the
    ports' getters state `0 <= r && r <= INT_MAX`, which Silicon proves from the value clause.
11. **A predicate loop** (amends 0038 item 3, 0047 items 7 and 10, 0069 items 6 and 7; amended by record 0076 item 23: a list held by reference, over `&x` or `*n`, may be one of its instances; by record 0077: a loop that walks its instance's structure and keeps it) is a loop whose invariant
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
    caller's in its entry heap and the callee's at the call). The plugin checks the measure bounded below, which it knows only through the
    getter's `ensures` (S57 (d), D2): a getter used as a measure states `0 <= r`, or the loop or call reports
    `termination` (a false alarm, never a proof). Framing: the loop's rows of item 10, which stand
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

**Not built** (each rejected at its C line, pinned, with its home; `internal/notes/m4.5f.md` and `m8.md` list them):
- **M4.5f4:** an `owning` field that closes a cycle (record 0055 item 2).
- **M4.5f3:** a value parameter or a second pointer parameter of a predicate (its ports' `nodes(node, values)` and
  `lseg(first, last, count)`; its planning applies the consumer rule).
- **M8:** `?:` or any condition but the exact guard in a body; a value clause that reads a member or computes; a second
  nested instance (a tree); mutual recursion among predicates; a `static_assert` in a body; a pointer member that is
  not a pointer to a structure; an atom beside an instance in one contract; an instance over a global, a loaded pointer
  or an offset in a contract, a `fold` or an `unfold`; `unfold` of a null constant; two null instances of one
  predicate at one call or in one invariant (a false alarm at the `a != b` row); a getter application or
  `cerastes_old_value` in a `check`; `cerastes_old_value` in a `requires`, a `decreases`, a `pure` function's contract;
  a getter application inside a measure's arithmetic, or (outside `cerastes_old_value`) in an invariant that does not
  hold its instance; a getter whose value applies a function that is no getter, or a getter anywhere but on the nested
  instance; a pointer leaf read as a value; the direct form over a nullable predicate, over a predicate that nests an
  instance (no consumer: added in session 1) or applying a getter; fact (ii)
  for a getter; a call of an instance-holding function inside an expression or with a loaded argument; a predicate
  loop beside another carrier of heap memory (item 11); mutual recursion among `pure` functions and a `pure` function
  reached through its own contract (0062 item 10); an instance in a `do … while (0)` invariant; the `-D` route of
  `cerastes_old_value`'s `typeof` (question 549); and every other form that stayed rejected after M4.5f1 (a
  pointer-to-pointer parameter, a block atom off the parameter, the getter shapes of 0069 item 8, a `pure` function
  that is no getter in a measure).

## Facts and the branches taken

Each probe and spike of the plan's §2, its outcome (P88 and S57 in `internal/il-inventory.md`, chapter M4.5f2; S57's
fixtures `tests/viper-smoke/memory/s57_*.vpr`), the branch taken and the item it revised. An outcome outside its table
stops the session and asks the owner.

| Row | Outcome | Branch taken | Item revised |
|---|---|---|---|
| P88 (a) `nodes`'s body | `eok_lor(eok_eq(var n, ck_integer 0 {struct node *}), eok_land(eok_land(call owns_block(n), call nodes(n->next)), <clause>))` (C23 under a generated `eok_bool_cast`); the bracket's `eok_land` is `is_parenthesized`; `n->next` is `eok_points_to_field(var n, field next)` over the parameter, P87 (e)'s shape with a pointer-typed field; both modes | Expected | 1 |
| P88 (b) declaration order | a `CERASTES_PREDICATE` prototype, the getter naming it in its `requires` and `decreases`, then the definition: no diagnostic in either mode, clean natively; a contract-less getter prototype first and a getter with no measure are read too | Expected (the fallback not needed) | 1, 8 |
| P88 (c) `CERASTES_FOLD(nodes(NULL))` | the argument is an `enk_constant` of kind `ck_integer`, value 0, of the pointer type, with no cast node, identical for `NULL` (C `((void*)0)`, C++ `__null`), `0`, `(struct node *)NULL` and `nullptr`; the encoder's null-pointer rule identifies it | Expected: the ports write the null `fold` directly | 6 |
| P88 (d) measures | `CERASTES_DECREASES(nodes(n))` on a getter, `CERASTES_DECREASES(nodes_count(n))` on a loop and on a function: no diagnostic from EDG or the annotation checks (a control draws `spec_call_in_code` in the same run); the encoder refuses each today | Expected | 8, 12 |
| P88 (e) invariants | an instance is a top-level `eok_land` conjunct of `CERASTES_INVARIANT`; `cerastes_old_value(stack_count(s))` has the `ensures`'s tree (`indirect(cast(call old_value_(call stack_count(var s))))`, the argument a `var` where a contract has a `param`); the encoder refuses both today | Expected | 9, 10 |
| P88 (f) native builds | `port.md` whole, `-Wall -Wextra -Werror -U__CERASTES__`, clang 21.1.8 and GCC 16.0.1, C and C++20: clean. A parameter named like its predicate is EDG error #109 in C **and C++** (also in the predicate's own body): the ports rename it. `(void)head;` is no use for EDG's #550-D in C++20 (C23 silent): `stack_is_empty` and `stack.c`'s `stack_dispose` need a real read of `head` | Expected; the ports' `head` read is Parts C's and E's | Context |
| S57 (a) `stack.c` | `s57_a_stack.vpr` verified (10.0 s, 586 lines, no warning); twins one error each at the row: a pop of a possibly empty stack (`null-dereference`), a push without the bound (the `fold` row), a missing `fold nodes` (the nested held row of `fold stack`), a use of `n` after it is folded away, a kept null `nodes` (`leak`), a wrong count (`check`). The plan's literal twins "without the bound" and "without `0 < count`" report a second error in `f__wf`: the contract's `old + 1` may overflow (genuine), while `old - 1` is reported because the definition check does not use the getter's `ensures` (no fact (ii) for getters: a listed false alarm; audit C, 3) | Expected; both forms of those twins are filed | 4, 6, 8 |
| S57 (b) termination | no `import`; `decreases P_nodes(p)` on the recursive getter and the empty `decreases` of `pg_stack_count` verify; a getter applied to `p` itself fails `termination` at the application | Expected | 8 |
| S57 (c) facts in a method | `count(h) > 0 ==> h != null` before any `unfold`, and `count(h) == 1 + count(next)` after `unfold` with the value read before it, both proved; an application over an instance is not available after its `unfold` (S57 finding 2) | Expected | 8 |
| S57 (d) `popn.c`'s loops | in the emitted style (every line `loop()` writes, the invariant's and the measure's obligation lines included), `port.md`'s `popn` as written (the getters' `ensures 0 <= r`) fails on entry at the obligation line of `cerastes_old_value(stack_count(s)) - i` (**D1**: a method knows a getter's value only through its `ensures`, 0062 item 6); with the getters stating `0 <= r && r <= INT_MAX` (proved by Silicon from the value clause) `s57_d_popn.vpr` verifies (9.9 s): holders, the unit in the invariant, `old(pg)`, the measures, both back-edge leak rows, `free(s)` after the loop; six twins one error each at the row. **D2:** a getter application as a measure needs the getter's `0 <= r` (without it `termination` at the `decreases` or the recursive call) | Expected, with D1 and D2 | 10, 12 |
| S57 (e) `nodes_get_sum` | the method's `decreases (G ? pg(p) : 0)` and the recursive call after `unfold` verify (7.8 s); a call on `n` itself and a constant measure fail `termination` at the call | Expected | 12 |
| S57 (f) feasibility | 21 `assert false` fail after every contract and invariant of (a), (d), (e), null, non-null and two instances; two null instances are feasible; the unguarded liveness line makes `assert false` verify (trap 2) | Expected | 3, 4 |
| S57 (g) the warning of 0062 item 11 | printed on no fixture (29 files) | Expected: both readers stay `pf_`-only, their refusal tests kept; no Part W | 8 |

## As built (session 1: Part R, Part A1, Part A: items 1 to 7 and item 13's Part A rules)

- **Status line.** Items 1 to 7 are built for bodies without value clauses; a value clause is refused at the predicate
  naming Part B of M4.5f2, and getters and the direct form over a predicate that is nullable or nests are refused
  naming Part B (the direct form over a nullable predicate: M8, item 8).
- **The reader** (Commit 1a, behaviour-neutral, then Part A): three steps — signature (step 1: today's declaration rules,
  links, `nullable`), shape (step 2: the body; a nested `Q` is consulted through its step 1 only, so a self-loop and
  `P → Q → P` never re-enter step 2), value clauses (step 3, Part B). No placeholder: a map entry exists only once its
  step has finished, a step entered twice is an internal error. The graph check runs after every shape: each member of
  a cycle other than a self-loop, and each predicate whose nested predicate is refused, is refused at its own
  definition, once. A predicate met only as a nested callee is read. `PredicateBody::shaped` is set by step 2, and the
  checker and the lowering refuse a predicate without it (an unfilled body never reads as 0069's shape: audit A1).
  A contract clause or a `fold` that the encoder drops without a report is an internal error at the end of the run
  (the self-test hook `drop_contract_clause`, record 0011 item 13); loop invariants and `check` get the same backstop
  in Part D.
- **"Exactly this spelling"** is decided on the IL: `p == NULL`, `p == 0`, `p == nullptr` and `p == (T *)0` are one
  node (P88 (c)) and all are the guard; the right operand must be parenthesised; `NULL == p`, `!p`, an unparenthesised
  operand, the whole return value parenthesised, a guard over a global or a link are refused (a guard over a global is
  refused first by the rule that a predicate reads no global, `unsupported_expression`). Also read, harmlessly: a
  nullable body with nothing nested, a nested instance over a second link, and a recursion without the guard (an
  uninhabited predicate: no instance can ever be folded).
- **A link whose pointee's qualifiers differ from `Q`'s parameter's** is refused (M8); no program reaches the rule
  (EDG's discretionary error #167 first), so it has no pin.
- **A pointer leaf read as a value** under `cerastes_unfolding` (a getter's body, the direct form) is refused at the
  read (`unsupported_annotation`, M8; audit A, 2): with links admitted, a 0069-shape predicate over a structure with a
  link was readable.
- **Rows** (answers to the lowering's questions, Q1 to Q8): a nullable `fold` writes no null row (`block_rows`'
  `skip_null`; under the guard it checks nothing); the nested rows' texts follow the call rows', a null constant is
  spelled `NULL`; at a call and a return the order is held, non-null, liveness, then the pairs, and a nullable
  instance has no non-null row and a guarded liveness row; the pair row covers every instance of the list (two null
  instances at one call stay the M8 false alarm, and a function taking two instances that means two lists states
  `a != b`); a link leaf is written as a block atom writes a pointer leaf today. A nested `fold` row whose link has no
  value fails beside the flag row (two genuine errors at the `fold`, no flag guard).
- **Leaks of null instances** (audit A, 1): for each `ensures` instance of a nullable predicate a row `perm(P(a)) <=
  write`, category `leak`, stands at the return before the `forperm` row, since Viper holds more than `write` of
  `P(null)` and the exemption `x == a` would hide a second unit. Part D writes the same row per invariant instance at a
  back edge.
- **The lint** (record 0067; Part A's G rules): the body (the guard once, the link leaf's lines, one nested unit,
  last), the unit in a contract (per clause list, every liveness permission is exactly one unit's own, once, and no
  other permission stands beside an instance: audit AL's blocking finding), the nested held row (a null root
  unguarded only for an edge a non-nullable predicate owns), `fold` of `null`, `unfold` of `null` refused. Row presence
  and order stay with `viper_mutate.py`. Listed limits: `&& false` in an instance-holding contract is not refused
  (Silicon is the backstop); a nested predicate is matched to its link by member count; a held row is not tied to its
  `fold`.
- **Mutation** (`viper_mutate.py`, record 0067 item 16) over Part A's twins: the rows a twin can isolate are killed;
  the survivors are a held instance's non-null and liveness rows (implied by the held row), guards that a twin's
  non-null argument makes `true`, and rows after a path's first failing row (`internal/pending/m4.5f2/s1/partA-mutate-owed.md`).

## As built (session 1 continued: Part B, items 1's value clauses, 6's `fold` row, 8 and 14)

- **Session.** Part B ran in session 1 after Commit 1 (the plan had it in session 2), with a new baseline at Commit 1.
- **Value clauses** (item 1): the reader's step 3 runs after every shape and the graph check; each clause is encoded as
  a contract's comparison and read back positively: a comparison whose operands are integer constants (an
  enumerator is refused: audit B, 1) or `g(p->m)` applications of a getter whose `requires` is exactly one instance of
  the nested predicate, with at least one application; a conversion that cannot fail is allowed, one with an
  obligation is refused (so `u < -1` on an `unsigned` getter, which item 1's text expected to compare with the
  converted constant, is refused: M8). A clause names its constants by value in messages (`INT_MAX` reads
  `2147483647`). A clause over a refused getter refuses its predicate too (two reports: the getter's and the
  predicate's). The checker requires the same: one parameter, a `requires` of exactly that one instance.
- **Getters** (item 8): a getter over a nullable or nesting predicate is read; its value may test the instance pointer
  only as `p == NULL`/`p != NULL`, read the object, or apply a getter on the nested instance; the measure is written
  (`CERASTES_DECREASES(P(p))`) or implied, and becomes the Viper `decreases P(p)` exactly when the getter applies
  itself, an empty `decreases` otherwise (the checker and the lint refuse its absence: without the line Silicon checks
  nothing); the getter's `ensures` is a conjunction of comparisons of `r` and integer constants. Inside the getter the
  application's guard is the body's (`unfolded_guard`), never the contract's; `pg_…__wf` assumes the block's pure
  lines, the leaves' ranges and the value clauses under `p != null ==>` for a nullable predicate, and writes a
  `null-dereference` row for a read or an application where `p` may be null. A getter keeps no keep fact: a contract
  that needs a getter's value unchanged across a call says so (`nodes_head(n) == cerastes_old_value(nodes_head(n))`).
- **A getter whose `ensures` fails** has no definitional axiom in Silicon, so every caller that needs its value fails
  too (genuine errors); the twins of an unproved `ensures` hold only the getter.
- **Silicon's warning** "Could not resolve expression … during the axiomatisation of function `pg_…`" appears for a
  getter whose body has a branch no instance reaches (a clause that contradicts the getter's `ensures`, two
  contradictory clauses, an inverted guard: audit B, 3); both readers accept it for `pf_` only (record 0062 item 11),
  so such a program is exit 3, never "verified" (a listed limit; S57 (g) found the warning on no correct fixture, so
  Part W did not run). A predicate whose recursion has no guard is uninhabited: a getter over it may promise anything,
  and a function requiring its instance verifies vacuously, but no caller can ever hold the instance.
- **The category `fold`** (item 14): the driver keeps no list of categories (the map's column passes through); the
  category is in the lowering, `DRIVER_CATEGORIES` and the pinned set, `tests/README.md`, record 0011 (item 10's
  table and its dated note), `internal/encoding.md` and the pages; the count is now twenty-two.
- **A pin of this row's own** (`pred_rec_reject_getter_over_nested.c`, written in Commit 1 to pin getters that Part B
  builds) had its two lifted cases retired in place in Commit 2: the owner's answer to question Q-B1.
- **Listed limits** (fail closed): the lint refuses the guard a getter with an extra `requires` conjunct or a value
  parameter gets (`(p != null) && (p == p)`; no test has the form; `check.sh` only); `cerastes_old_value` in a
  predicate body is refused as `spec_call_in_code`.

## As built (session 2: Part D, items 9 to 13)

- **Session.** Part D ran in session 2 (the plan had it in session 3), from a baseline at `690e0012` (the vlibc pin moved
  back to 1636715 at the owner's word, the session's first commit). The VIR the reader builds was written down before
  code (`build/m4.5f2/s2/vir-part-d.md`): no new `Expr` or `Stmt` kind, six shared accessors in `vir.h`
  (`loop_instances`, `stmt_holds_fold`, `is_predicate_loop`, `loop_holders`, `instance_before`, `loop_used_locals`) so
  that the reader, the checker and the lowering decide "predicate loop" and "candidate pointer variable" with one code.
- **The reader** (positive identification). An instance in an invariant: a top-level `&&` conjunct of a `while` or `for`
  invariant over a bare pointer variable (unmarked, address not taken, not owning) of the predicate parameter's type,
  at most one per variable per loop. A getter application in an invariant: each instance argument a variable over
  which an earlier instance of the same loop's invariants stands, in reading order (else `unsupported_annotation` at
  the argument). A measure `g(a)`: a whole component; for a loop over an instance of its invariants, for a function
  over a bare parameter whose instance the `requires` holds. `cerastes_old_value` in an invariant: its arguments are
  the formals (Viper's `old` freezes the heap, not locals), each a parameter the function never assigns (settled after
  the body) whose instance the `requires` holds. `fold` and `unfold` may stand anywhere in a function with loops.
- **A predicate loop's refusals** (`unsupported_statement` at the loop keyword, in both modes; home M8; `check.cpp`'s
  `predicate_loop_rules` backstops each, the lowering raises an internal error): a `do ... while (cond)` of predicate
  shape (no consumer: item 10 names `while` and `for`); a permission or block atom in the function's `requires`
  (stricter than "a place the loop would carry": fail closed, no consumer); a permission atom in the loop's
  invariants; an owner (an `owning` local or a structure local with an `owning` member anywhere in the function, an
  `owning` global or a structure global with an `owning` member anywhere in the program, settled at the end of the
  run); a pointer variable declared before the loop and used in it that is not an instance's argument; and (audit D,
  item 1: no consumer, so refused rather than recorded) any address-taken local of the function, wherever declared (a
  structure or array local, a parameter whose address is taken, a compound literal), and, in the program's entry
  function, any global of the program. So a predicate loop carries nothing but its holders; **item 11's "the places
  left are cells of open scopes" is amended accordingly**. Each rule of the reader is a superset of what the
  lowering would carry, the checker states the same rules on the VIR, and the lowering's carriers are internal errors.
- **An instance in a `do ... while (0)` invariant** keeps today's refusal (`call_in_annotation`, home M8).
- **The lowering.** Each invariant instance is its own Viper `invariant` line, the unit of item 3, before every user
  line (Silicon's checks of it map to `internal`); the user clause is lowered without its instance conjuncts. The rows
  of item 10 stand before the loop and at the back edge; the back-edge rows are reported at the loop body's closing
  brace with a note at the invariant conjunct. A holder that the loop assigns keeps the structure's shape invariant
  (without it the loop head lost the shape). Order at the back edge: the unit rows, the framing rows of the
  invariant's getter applications (`perm(P(a)) > none`, under the application's evaluation guard), the token row
  (exemption `false`; written for every predicate loop), then per read predicate in program order the `perm(P(a)) <=
  write` row of each nullable instance and the `forperm` row with the exemption `x == a` over the invariant's
  instances. An application's value is `(G ? pg(a) : d)` with `G` the earlier instances in view; a measure is
  `decreases (G ? pg(a) : 0)`; an old value is `old((G ? pg(p) : d))` over the formals with every `requires` instance
  in view. `writes_in` records nothing for a `fold` or an `unfold`. A read of memory in a predicate loop's invariant or
  measure has no place to frame it and is a `permission` row at the read on entry.
- **Against S57** (`popn.c` of `port.md` emitted and compared line by line with `s57_d_popn.vpr` and `s57_e_sum.vpr`):
  the same lines, except that the framing row is under the application's evaluation guard, the `forperm` rows follow
  the program's predicate order, and the nullable dispose loop gains its `perm <= write` row (owed by audit A item 1).
- **The silent-drop backstop** (record 0011 item 13) covers loop invariants, loop measures and `check` clauses (hooks
  `drop_invariant_clause`, `drop_check_clause`).
- **The lint** (item 13; record 0067; whole-line positive identification, default deny): the unit of an instance in
  an `invariant` (its own line, nullable or not, one per pointer per loop, its two Silicon checks mapped `internal`);
  in a loop that holds an instance, every `acc`, `.lv`, `.tok` or `perm` conjunct of its invariants is a unit's own; a
  `while` the lint cannot read, in a method that names a predicate, is refused; a predicate loop's closing run at the
  back edge: exactly one token row with the exemption `false`, per declared predicate exactly one `forperm` row with
  `false` or `x == a` over exactly that loop's instances, one `perm(P(a)) <= write` row per nullable instance right before
  its predicate's row, nothing after the first row but rows, the loop's message and category `leak` on each (**0067
  item 15 (a) amended**); a `pg_` application in an `invariant` over an instance of the same loop written before it,
  under `old(...)` over the formals with a `requires` instance as its guard, and alone in a `decreases` as `G ? pg(a) :
  0` (a method's over a bare formal with the `__wf` row `prior ==> G`, a loop's over its unit); the framing rows `[prior
  ==>] perm(P(a)) > none` before the loop and at the end of the body. **The leak-row presence rule** (the owner's answer
  of 2026-12-07, outside item 13's list): in a file that declares `field tok` or a predicate, every bodied method other
  than a `__wf` has exactly one `label l_end` at its body's top level, after it the token row once, one `forperm` row per
  declared predicate and one `perm(P(a)) <= write` row per nullable `ensures` instance; an end row carrying a loop's
  message is refused. Audit DL (`build/m4.5f2/s2/auditor-report-DL.md`): the rules as built held against 160 hand-made
  variants and the corpus (103 mutants); it found the back-edge rows of an ordinary loop not required (also through a
  hand-written inner loop inside a predicate loop): built after Commit 4, in its own commit. Listed limits:
  the entry and back-edge held, non-null, liveness and pair rows are no lint rule (Silicon's own invariant checks back
  them, with the category `internal`; `viper_mutate.py` keeps their presence); the framing rows' prior is any heap-free
  condition (Silicon's own precondition check of the getter stands behind it); the order of rows across declared
  predicates is not read; a getter's `__wf` `requires` over a global (`len(GB_g()) == 1 && ...`) is refused (no test has
  a global and a getter).
- **Listed false alarms** (fail closed): an obligation over a getter's value in an invariant needs the getter's
  `0 <= r && r <= INT_MAX` (S57 D1); a getter measure needs the getter's `0 <= r` (D2; `termination`); two null
  instances of one predicate in one invariant (the pair row, `permission`).
- **A listed limit (fail closed; audit D, item 2):** when the function holds two or more instances of one predicate and
  a unit row of a loop fails (a user error), Silicon goes on under the failed row's assumption, a disjunction over the
  instances it holds, which it cannot use for the invariant's own check: the run reports the user's `permission` row
  and an `internal` error (exit 3), never "verified". An ending assert does not help (the surviving path assumes the
  same). The same class stands at a call's and a `fold`'s held row (session 1's rows, unchanged: changing them would
  change committed Viper). **Lifted by record 0071 item 13** (M4.5f4's Commit T, question Q-S2-1): Silicon is
  started with `--exhaleMode=2` for every Viper file that declares a predicate, by the driver, the harness and the
  mutation tool alike; the user's row is then the only report (S58 (e)(i)), and an unfold through a pointer of
  unknown alias verifies. No emitted Viper changed.
- **Audits** (`build/m4.5f2/s2/auditor-report-D*.md`, git-ignored, kept until the row closes). Audit D (snapshot
  `d51f3982`): no blocking finding; 90 feasibility runs (a false `check` at the start and end of every loop body and after
  every loop of the positive tests, both modes) all reported; the leak rows met every drop it probed (a raw `malloc`,
  `continue`, `break`, `return`, a fold in a `switch`, an ordinary loop calling an allocating function). Should-fix 1
  (cells and globals carried) refused as above; 2 listed above; 3 and 4 (self-test cases for `writes_in`'s silence and
  for the backstop texts) added. Re-read (`6a654750`): no blocking; the reader missed two rules whose facts are
  completed after the loop is read (a `static` local's implicit atoms, an `owning` local declared after the loop), so
  they are judged in the settle steps now (second re-read, `bbf8affe`: clean). The two-chunk limit has no test (it
  exits 3); the self-test's `cur_forall_` half of the instance-position backstop is unreachable (`expr()` refuses an
  instance in a quantifier body first) and kept.

## As built (session 2 continued: the lint's follow-up, Part E, Part F; the row's close)

- **The lint's follow-up** (after Commit 4; audit DL's blocking-by-criterion finding): an ordinary loop that calls a
  method whose `ensures` hands back an instance or an allocation (the lint mirrors `loop_may_allocate` and the row
  conditions of `lower.cpp`) must hold its back-edge rows in its own block, the token row first, one `forperm` row per
  declared predicate with the exemption `false`, the loop's messages and category `leak`, one position; after any
  loop's rows only `assert` lines and snapshots; a `while` the lint cannot read beside such a call is refused. A unit's
  leaves are compared in the printer's spelling (audit DL note 2). A framing row's prior may hold the `(G ? pg(a) :
  d)` application of an instance whose own framing row stands earlier in the same run (a correct emission the first
  rule refused). Listed limits: a loop whose only carrier is a written `owns_block` site is not required to hold its
  token row (its text cannot tell it from a loop that needs none; `viper_mutate.py` keeps it); a future callee whose
  `ensures` mentions `.tok` without handing back a block would be refused (fail closed). Audit DL's re-read
  (`c7ae7f98`): its finding closed (the three mutants and their variants refused by the new rule's own messages), no
  regression (its 163 mutants re-swept; the corpora 138 of 138 refused); two admissions left, each hand-edited Viper
  that lints clean and then verifies a must-fail test, fail closed for cerastes's own output: (B) a loop whose
  invariant carries a written block site's token and that calls no granting method is not required to hold its
  back-edge rows (the limit above; it reaches `pred_loop_dispose_drop_node.c` through a hand-written inner loop), and
  (A) the token row's exemption may name any pointer, at a method's end and at a back edge (code unchanged since
  before this row). Both are in `internal/notes/s9.md` with the auditor's closing recipes.
- **Part E** (Commit 5): the ports of VeriFast's `sum.c` and `popn.c` from `port.md`; `popn.c`'s invariant is
  VeriFast's own (`0 <= i` is not needed: audit E); VeriFast's testsuite verifies `stack.c`, `sum.c` and `popn.c` with
  `-disable_overflow_check`, and its run on `sum.c` and `popn.c` without it reports an arithmetic underflow in the
  sum (audit E ran it), so the ports' `long long` sum is a stated adaptation.
- **Part F** (Commit 6): M4's acceptance test `tests/memory/list_push_pop_length.c` (push, pop and a recursive length
  `list_length` whose `ensures` is `r == nodes_count(n)`, with five twins); the tutorial chapter "Predicates and a
  linked list" (13 examples); the Annotations, Memory, Error messages and Verifying pages. A promise
  `cerastes_old_value(g(p)) - 1` is checked for overflow in the contract's definition check, where the getter's own
  `ensures` is not known (no fact (ii) for a getter, a listed false alarm): the `requires` states the lower bound
  (`0 < nodes_count(n)`), as the tutorial says. Audit F (`build/m4.5f2/s2/auditor-report-F.md`): no blocking finding; 144 runs, every twin and example as stated in both modes, the chapter's 13 console blocks as the tool prints them; its wording fixes are in the pages.
- **The full check** (2026-12-07, the box, long tier, on the finished tree without the lint's follow-up): green,
  21,106 tests passed, 0 failed, 12 skipped; the lint's follow-up and its twin got targeted runs after audit DL's
  re-read.
- **Status:** accepted (2026-12-07), the row M4.5f2 done in two sessions of the planned four.

## Consequences

- A linked list is a resource: `nodes(n)` holds the list from `n` to its end, `stack(s)` the header and its list; a
  length is a getter defined by induction on the instance, its bound a value clause checked at each `fold`.
- Every obligation of a recursive instance (held, non-null where not nullable, live, distinct; folded with its block
  atom, its nested instance and its value clauses; not leaked; at a loop's entry and back edge) is an explicit row in
  source terms; Viper's own `fold`, `unfold`, pre- and postcondition, invariant and termination checks are the
  `internal` backstop, except a getter's `ensures` and termination, which Silicon proves and the map reports.
- A loop that holds an instance carries nothing else of the heap (item 11), so no cell is held twice.
- Programs accepted before M4.5f2 keep their Viper and maps byte for byte; a predicate of 0069's shape keeps its Viper.
