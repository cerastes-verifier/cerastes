# 0038 — Loops and jumps over memory (M4.5b1c1)

- **Status:** accepted for M4.5b1c1 (2026-10-29), written before code (invariant 6) and revised after P59, S28, audit
  round 1 (Opus, on the design: five blocking items, B1 a loop condition's checks as invariant clauses, B2 no case split
  for a pointer the loop assigns, B3 the range of an uninitialized cell, B4 a `return` inside a loop, B5 a method
  measure's reads; eight should-fix items and six notes; the blocking items and the should-fix items of the parts this
  session keeps are taken, the others go with the cut parts) and audit round 2 (on the code: one blocking item, a
  guarded parameter place not separated from a cell, and two should-fix items, all taken). Owner decisions (M4.5b1c
  planning and this session, 2026-10-29; plan `.claude/plans/m4-5b1c1-loops.md`):
  - **b1c is three sessions:** b1c1 (this record) loops and jumps; b1c2 sequencing on objects and the call placement
    of 0028 item 13, `return &local;` rejected like the compilers (handoff question 65), `c ? owns(*p) : reads(*p)`
    path-precise (question 67); b1c3 `T**`, `[[cerastes::owning]]` on parameters, `*result` as a value, `swap.c` and
    the aliasing trap.
  - **Owning results move to M4.5d2:** `[[cerastes::owning]]` on functions (target `r`), `owns_block`, `owns(*result)`
    and an `ensures` atom with no `requires` partner. `owns_block` needs the heap token and a whole-block quantified
    permission (0028 item 6), and nothing can create such a block before `malloc`.
  - **Loop frames are "every place held"** (choosing among readings of the 2026-10-28 hybrid rule, 0032's status): a
    loop that touches memory carries every cell in scope and the place of every pointer parameter the function never
    reassigns, with the permission held at entry; a place keeps its value only when no write in the loop can reach it
    (a write through a pointer of its type, or a call whose contract owns a cell of its type, havocs every place of that
    type); written `owns`/`reads`/`live` in `CERASTES_INVARIANT` are needed only for pointers the function reassigns.
  - **S28 F3 / audit B4:** a `return` (or an outward `goto` that leaves a cell's scope) inside a loop gives the loop the
    automatic invariant whenever the function holds a place; b1b reported a false `permission` there.
  - **S28 F1, F2:** the range row is guarded by the cell's flag and the flag snapshot is taken only when held (item 3);
    after a loop that first initializes an outer cell, a read needs the cell's value in the invariant (the flag is only
    known to stay true).
  - **Cuts** (the plan's stop rules, taken at the record's revision): function measures that read memory (item 8) move
    to b1c2, and written atoms in `CERASTES_INVARIANT` (item 5) to b1c3; both stay rejected.
- **Milestone:** M4.5b1c1 (2026-10-29).
- **Implements:** record 0028 items 4 (scope exits at every way out) and 8–9 (frames from permissions) for loops and
  jumps; the automatic half of 0032's hybrid rule.
- **Amends:** 0012 item 8 and 0014 item 4 (conditions that touch memory; scope exits on jump paths), 0019 item 4 (flag
  snapshots for cells), 0028 item 4, 0029 item 1 (target `r` registered in M4.5d2), 0032 items 4, 8 and 10, 0037 items
  1, 5 and 15.

## Context

Record 0032 rejected every loop that uses a pointer, `&`, `*` or a cell, every `return` inside a loop while a cell is
in scope, and every `break`, `continue` or `goto` that leaves a block declaring a cell (item 10), because a Viper loop
body sees only its invariant: a cell used there would fail its permission check, and a jump's scope exit was not
written. Record 0037 added pointer parameters with contracts, whose places a loop must also be able to reach. This
record gives loops their permissions and jumps their scope exits. Facts: P59 (the IL of memory in loop annotations) and
S28 (Silicon's loops with permissions, frames at out-edges, scope exits at jumps, measures that read the heap), in
`internal/il-inventory.md`, "M4.5b1c1".

## Decision

1. **Scope.**

   | | b1c1 (this record) | b1c2 | b1c3 | M4.5d2 |
   |---|---|---|---|---|
   | Statements | loops over memory; `break`, `continue`, `goto`, `return` out of a cell's scope | writes to cells inside expressions | — | — |
   | Annotations | automatic loop invariants; memory in invariants and loop measures | a function's `decreases(*p)` (item 8) | `owns`/`reads`/`live` in `CERASTES_INVARIANT` (item 5); `[[cerastes::owning]]` on parameters; `*result` as a value | `[[cerastes::owning]]` on functions; `owns_block`; `owns(*result)`; `ensures` atoms with no partner |
   | Checks | iteration checks of permissions; invariant and measure framing; scope exits at jumps | `unsequenced` (0028 item 12); 0028 item 13's placement; `return &local;` (question 65); question 67 | `T**` | — |

   Amends 0037 item 15's "lifted by" column: a memory call beside another access, or two in one full expression, and a
   heap read in a function's `decreases` → b1c2; `*result` as a value → b1c3; an atom on `*result` and an `ensures`
   atom with no `requires` partner → M4.5d2. Amends 0029 item 1's registration phasing: target `p` in b1c3, `r` in
   M4.5d2. Everything outside b1c1 stays rejected with a diagnostic naming the session that lifts it (item 10).

2. **Loops over memory** (lifts 0032 item 10's loop row). Every loop form (`while`, `for`, `do`) may use pointers, `&`,
   `*` and cells in its condition, body and step, and cells, `*q`, `&x` in its invariants and measure (item 6). A cell
   declared in a loop body is allocated when the body's block is entered, so each iteration has a new block (0032 item
   4, C23 6.2.4p6), and its scope exit is at the body's closing brace (0032 item 8).
   - **A condition that touches memory** (a pointer node, a cell, `&`, `*`) is lowered in 0020 item 7's top-test shape:
     `while (true)` with the condition, its checks as asserts and the exit test at the top of the body (after item 3's
     case splits), as for a condition with a side effect (audit B1: Viper refuses `perm` in an invariant, so a
     permission or liveness check cannot be an invariant clause, and a pointer `?:` there is a branch). The invariants
     and the measure stay where C evaluates the condition (0014 item 4). No invariant or measure clause ever holds `perm`.
   - **`do … while (0)`** stays straight-line code (0014 item 5): its invariants are asserted once like a `check`, in
     code mode (0032 item 4), and atoms there are rejected (item 10).

3. **The automatic invariant** (owner: "every place held"; amended by record 0076 item 23: a predicate loop does not carry a list's cell that it does not name).
   - **When.** A loop **touches memory** when its condition, body, step, invariants or measure hold a pointer-typed
     node, a cell, `&`, `*` or a store; and also when the function holds a place (item 3's places are not empty) and
     the loop's body holds a `return` or a `goto` to a label outside the loop (S28 F3, audit B4: their scope exits and
     the `ensures` permission checks of 0037 item 10 run inside the Viper loop body, which sees only the invariant; for a `return` amended by S12, item 7a below: they no longer do).
     A loop that does not touch memory gets no automatic invariant: the frame keeps every place with its value (S28 P1:
     Silicon merges the frame back at every out-edge), nothing in the loop reaches one, and the Viper of every program
     accepted before b1c1 is unchanged (`cell_across_loop.c`).
   - **Places.** Every cell of every open block at the loop (`fn_.scopes`: a cell declared later in an enclosing block
     is allocated at that block's entry, 0032 item 4; `&param` copies included), and, for each pointer parameter the
     function never assigns, the places its `requires` atoms name through the formal: the value and flag cells of
     `owns(*p)` and `reads(*p)`, and one liveness cell `lvloc(block_of(p))` per parameter with an atom. A parameter the
     function assigns and a pointer local give no automatic place: what they point to is reached through the automatic
     places, or not at all in b1c1 (a written atom, item 5, is b1c3's).
   - **Entry.** Right before the Viper loop (after a `for` loop's init): the case splits `if (p_i == q) { }` for each
     automatic parameter place `p_i` against every other pointer parameter `q` with an atom of its field, an assigned
     one included (its atom's formal may alias an automatic place's), and `if (lvloc(block_of(p_i)) ==
     lvloc(block_of(q))) { }` for the liveness cells likewise, and each parameter place against each cell (`p_i == x` for
     a cell of its field, the liveness cells for a cell of any field; audit round 2, B1) (S28 P3, and found end to end:
     Silicon must branch before the snapshots, or it refuses their exhale); then the snapshots, ghost
     `Perm` locals `kv := perm(x.v_T)`, `kd := perm(x.d_T)`, `kl := perm(lvloc(block_of(x)).lv)` (`perm` of a null
     receiver is `none`: the audit's e-runs), the flag snapshot `ds := false; if (kd > none) { ds := x.d_T }` and the
     value snapshot `if (kv > none) { vs := x.v_T }` (S28 F2).
   - **Conjuncts,** before the user's invariants, each an `internal` row: `acc(x.v_T, kv) && acc(x.d_T, kd)` and the
     liveness `acc(lvloc(block_of(x)).lv, kl)`; for parameter place `i` of a field, the guard `p_i != null && AND_{j<i}
     p_i != p_j` over the earlier parameter places **of the same field (cell suffix)**, and for its liveness cell
     `p_i != null && AND_{j<i} (p_j != null ==> lvloc(block_of(p_i)) != lvloc(block_of(p_j)))` over the earlier
     parameters with an atom **of any pointee type** (one block's places share a liveness cell). Cells are fresh blocks:
     they never coincide with each other, nor with a parameter's place while the function holds part of it; on a path
     where it holds none (an atom whose guard is false, `c == 0 || owns(*p)`), Silicon cannot tell `p` from a cell, so
     the guards also hold `p_i != x` for every cell `x` of the field and `lvloc(block_of(p_i)) != lvloc(block_of(x))` for
     every cell (audit round 2, B1: without them a correct program exited 3; when `p_i` designates a cell, the cell's own
     conjunct holds it). The loop takes everything the function holds of
     each place; the frame keeps nothing of it.
   - **Values** (for a parameter place, each value, range and flag conjunct is under its value guard: the re-audit of
     round 2 found a cell written by name breaking a parameter's kept value on the path where `p` is that cell). A place
     keeps its value, `kv > none ==> x.v_T == vs`, when no write in the loop can reach it; otherwise
     only `none < kv && kv < write ==> x.v_T == vs` (a place held at less than `write` cannot be written: audit N3) and
     its range, `kv > none && kd > none && x.d_T ==> lo_T <= x.v_T <= hi_T` (no range for `bool`; guarded by the flag,
     S28 F1 / audit B3: `alloc_T` leaves an uninitialized cell's value unconstrained). A write can reach a place when
     the loop's condition, body, step or nested statements (nested loops, switch bodies, `do … while (0)` bodies) hold
     a store to the cell by name, a store through a pointer whose pointee has the place's **cell field** (VIR's suffix:
     qualifiers ignored, `long` and `long long` one field, an enumeration its own), or a call of a function whose
     `requires` has an `owns` atom on a pointer of that field (`const` pointees included: Viper havocs what a callee
     owns). The owner's rule: such a write havocs every place of the field; a sharper rule needs each pointer's
     provenance. The flag: `kd > none && ds ==> x.d_T` (0019 item 4's device, for cells: a flag only becomes true).
   - Every automatic conjunct holds by construction on entry and is preserved whenever item 4's checks pass; a failure
     of one is a cerastes bug (exit 3).

4. **Iteration checks** (0028 item 11: Silicon's own invariant checks never fail first).
   - **At the back edge** (the end of the Viper loop body: after the body, the `continue` label, a `for` loop's step and
     a `do` loop's exit test), for each automatic place, under its guard, one atomic check that the loop still holds what
     it held on entry: `perm(x.v_T) >= kv && perm(x.d_T) >= kd && perm(lvloc(block_of(x)).lv) >= kl`, category
     `permission`, "an iteration of this loop ends without the permission to `x` that it began with" (`*p` for a
     parameter's place), reported at the body's closing brace, or at the loop statement when the body has no position.
     A callee in the body that keeps an outer cell fails here, unless a later use in the same iteration fails first
     (S28 P2: the explicit check is the first and only error on its path).
   - On entry nothing can fail: the snapshots are what is held.
   - On a `break`, `return` or outward `goto` path Silicon checks no invariant (S28): a cell a callee kept there is
     reported at its own later scope exit or use, as without a loop.
   - Silicon's `invariant.not.established` and `invariant.not.preserved` stay `internal` rows on the automatic conjuncts.

5. **Written atoms in `CERASTES_INVARIANT`: cut to b1c3** (plan cut 2). `owns(*q)`, `reads(*q)`, `live(q)` in an
   invariant stay rejected (`unsupported_annotation`, naming M4.5b1c3). S28 P8 and the audit fixed what b1c3 needs:
   the guard `NOTAUTO(q)` by `Ref` for the value and flag and by liveness cell (`lvloc(block_of(q)) != L_i`) for the
   liveness, its own flag and range reads chain-guarded, case splits of `q` against every automatic place at the loop
   head, amounts and checks as a call's and a return's (0037 items 6, 8, 10) with `WF` and bounds as `permission` rows
   at the back edge, pairwise separation of two written atoms, and the place a reassigned `q` designates when the loop
   ends (P8's tie). Without them, a pointer whose place is not automatic is reported at its access, by the access's own
   check (owner's rule; 0032 item 6).

6. **Memory in invariants and measures.** An invariant or a loop measure may read a cell by name, `*q`, take `&x`,
   compare pointers with `==`/`!=` and use NULL. It is lowered in contract mode: `==` is identity in the model (0037
   item 12) and a pointer use has no liveness check. A cell or `*q` read keeps 0019's flag obligation, as an invariant
   (or measure) obligation clause, category `uninitialized`, "this loop invariant reads `x` before it is given a value":
   an invariant that states a cell's value states that it holds one, and that fact holds after the loop (found end to
   end: without it the owner's consequence below could not hold; audit N1 had proposed no flag check). `&x` in any
   annotation of a variable the code never takes the address of is rejected (`unsupported_expression`; P59: the front
   end does not flag it address-taken, so it is no cell, and b1a's lowering exited 3 on it; this also corrects 0032
   item 4's `check(&x != &y)` example, which holds only when the code takes both addresses).
   - **Framing.** Each heap read of an invariant or a measure must have, on its path, an automatic place of its field
     with a positive amount (`q == x_i && kv_i > none`; a cell read by name: `kv_x > none`). Right after the entry
     snapshots, and at the back edge after item 4's checks, lowering asserts it explicitly in evaluation order (`prior &&
     guard ==> OR_i D_i`, as 0037 item 7's `f__wf`), category `permission`, "this loop invariant reads `*q`, which this
     loop does not hold" (the function may hold it, through a parameter it reassigns, re-audit note 3; "… reads `x`,
     whose object a callee kept"; "this loop measure …"). S28 P4–P5: without it Silicon's own
     reason comes first.
   - In the invariant and the measure each heap read is guarded by its own `ite` chain over the disjuncts `D_i` (0037
     item 7's form; S28 P5: Silicon refuses a read under a disjunction and accepts the chain), so Silicon's
     well-formedness checks pass on every path; where the explicit check fails, the error is reported there.
   - A loop measure that reads memory is Silicon's loop `decreases` over the guarded reads (S28 P4).
   - **A pointer the loop assigns** is havocked at the loop head, and Silicon does not branch on a disjunction the
     invariant gives (`p == &x || p == &y`; audit B2). At the top of the body (before a top-test condition) and after the
     loop, lowering writes 0037 item 3's case splits `if (p == X) { }` for each pointer variable the loop assigns,
     against each automatic place of its field.

7. **Jumps out of a cell's scope** (lifts 0032 item 10's jump rows; amends 0014 item 4 and 0032 item 8). At a `break`,
   `continue`, outward `goto` (0015) or `return`, lowering writes 0032 item 8's scope exit for every block the jump
   leaves that holds cells, innermost first, cells in reverse declaration order, reported at the jump (`lifetime`, "the
   address of `x` may still be in use when its lifetime ends"). In the IL a `continue` leaves the loop body's block and
   every block inside it, a switch body's included (P59); a `break` out of a `switch` lands before the switch body's
   own scope exit (as since b1a), which runs once at the label, so the jump exits only the blocks nested inside the
   body. A `return` exits every open block (0032 item 8); inside a loop its rows
   stand in a landing after the loop (S12, item 7a below). S28 P7: the exit at the jump is the first and only failure of
   its path, innermost cell first.

8. **A function's measure that reads memory: cut to b1c2** (plan cut 1). `decreases(*p)` stays rejected
   (`unsupported_expression`, naming M4.5b1c2). S28 P6 and audit B5 fixed what b1c2 needs: Silicon reads the callee's
   measure in the current heap and the caller's in its entry heap (`old` must not be emitted); it never checks a
   method measure's well-formedness, so `f__wf`'s framing check (pre-state, 0037 item 7) is the only one and covers
   non-recursive functions; the method's `decreases` reads are chain-guarded, and 0021 item 4's explicit check follows
   the call's permission checks and case splits.

9. **The lint** (`lint_viper.py`; amends 0037 item 14): a `Perm` **local** is assigned only `perm(…)`, `none`, `write`
   or a conditional of those, never `wildcard`, and never inside a loop whose invariant uses it as an amount (audit
   S8: a havocked amount could exceed `write` and make the body vacuous); `acc` with such an amount is allowed in a
   loop invariant; `perm` stays refused in invariants (Viper refuses it); `inhale` and `assume` stay refused outside
   tagged lines.
   **Amended by record 0075 item 9 (M4.6 session 7, question 657):** the liveness, value and flag snapshots of a
   formal's or the entry's place in a loop that carries a held group are `perm(…)` minus one conditional term per
   carried group, `((lvloc(block_of(X)) == lvloc(G)) ? S : none)` (`X` the place's pointer, `G` and `S` the group's
   block and share, in the order of the groups' rows); the lint admits exactly that form there.
   **Amended by record 0075 item 9 (M4.6 session 9, question 668):** the amount a call lends from a parameter's own
   place beside held groups is the same `perm(…)` less the same terms (all the function's groups for a liveness cell,
   those of the cell's field for a value or flag cell, with the cell's range test); the lint admits exactly that form
   in a lend amount and reads it as the plain `perm(…)` for every other rule (`lint_held_lends`).
   **Amended by record 0086 items 1 to 4 and 11 (S19):** a call's lent amount is a `Perm` local of its own, assigned once before the rows that read it, and so is each step of a minimum over two cells or more and each cap;
   the lint admits exactly item 11's forms.

10. **Still rejected** (fail closed; each pinned by a test):

    | Construct | Diagnostic | Lifted by |
    |---|---|---|
    | a write to a cell inside an expression; a memory call beside another cell access, or two in one full expression | `unsupported_expression` | b1c2 |
    | a heap read in a function's `decreases` | `unsupported_expression` | b1c2 |
    | `owns`/`reads`/`live` in a loop invariant, a `do … while (0)` invariant included | `unsupported_annotation` | b1c3 |
    | `T**`, the address of a pointer local; `*result` as a value | `unsupported_type`, `unsupported_expression` | b1c3 |
    | `owns(*result)`; an `ensures` atom with no `requires` partner | `unsupported_annotation` | M4.5d2 |
    | an atom in a loop measure | `unsupported_annotation` | — |
    | an atom in `CERASTES_CHECK`; in `assert` (code) | `call_in_annotation`; `spec_call_in_code` (as before) | — |
    | `&x` in an annotation of a variable the code never takes the address of | `unsupported_expression` | — |
    | a cell in a block without a closing position | `unsupported_statement` | — |

11. **Categories:** none new. `permission` gains the iteration and invariant-framing messages; `lifetime` gains the
    jumps (0011 item 10's five copies list messages only by category).

## Consequences

- Loops over memory verify without annotations when they only touch the function's own cells and its unassigned
  parameters' places; the user writes the values the loop changes (`x == i`), as for locals the loop assigns.
- A write through a pointer in a loop havocs every place of its field, so a loop that writes `*p` and reads another
  `int` cell needs that cell's value in its invariant (owner's rule; pinned by a must-fail test).
- After a loop that first initializes an outer cell, a read is reported `uninitialized` unless the invariant states the
  cell's value, which states that it holds one (item 6; S28 F2; pinned both ways).
- A parameter the function reassigns keeps its contract place outside every loop until b1c3's written atoms: an access
  to it inside a loop, and a `return` inside a loop whose `ensures` returns it, are reported (`permission`), a false
  alarm documented on the Memory and ownership page (audit N2). *Lifted for the `return` by S12 (item 7a below); an
  access inside the loop stays reported.*
- Each loop that touches memory carries one conjunct per place in scope; aliasing `reads`/`live` parameters add case
  splits like a call's (S28 P3: four parameters with a loop took about 50 s under load; record 0037, Consequences;
  M4.8 fixes their cost). Tests stay at three or fewer such parameters in a loop.
- Jumps out of a cell's scope report a callee that kept the cell at the jump.

*2026-10-29, amended by 0039 (M4.5b1c2): item 3 — writes to cells inside expressions are stores for "touches memory" and "a write can reach a place". Items 8 and 10 — a function's `decreases(*p)` is lifted (0039 item 8).*

*2026-11-11, amended by 0059 (M4.5e1a): items 3 and 4 — a loop takes each array in an open scope as a range place: marked entry rows, the label, quantified conjuncts (permissions, flags kept, the type's range, values kept when no write can reach it) and marked back-edge rows, positioned at the loop keyword (0059 item 8).*

*2026-11-12, amended by 0060 (M4.5e1b): item 3 — the `requires` ranges of a parameter the function never assigns are loop places, beside cell places guarded by "not inside the range" (0060 item 11). Item 6 — `p[e]` of any pointer and an array used as a pointer are read in invariants and measures, framed by range, array and cell places.*

*2026-11-24, amended by 0061 (M4.5e1c): item 6 — a loop invariant may hold a quantified read: framing asserted at entry and back edge, bound and flag lines per read class, the clause split per top-level conjunct (0061 item 9).*

## Amended by S12 (2026-12-23): a `return` inside a loop lands outside it

Filed before code (invariant 6). The row S12 (`plan.md`, "The order of what is left", row 5; question Q-4 of record 0073); the owner's answers
1101 to 1103 and the planner's 1104 to 1111 (`internal/questions.md`, "The planning of S12"); the evidence in `internal/pending/s12/planning/`
(`spikes.md` first). From its filing on, this text wins over the plan `.claude/plans/s12-return-in-loop.md`.

**The defect it mends** (fail closed). Item 3 answered S28 F3 by making a loop with a `return` carry the automatic invariant, because the
`return`'s end rows run inside the Viper loop body. Block sites (0047), lists (0071) and the place of a parameter the function assigns (0040)
are not in that invariant: a correct function whose `ensures` hands one of them back reported `permission` at a `return` inside a loop.

**7a. A `return` inside a loop lands outside it** (amends items 3 and 7; the landing also holds the step and the give-back of a kept walk: record 0077 items 5 and 7). A `return` that stands inside at least one loop lowered as a Viper
`while` (`while`, `for`, `do … while`; not `do { } while (0)`, which is no `while`) is lowered as:
1. **in place, as before:** the rows of its value and the assignment of the result (`res`, or the result's leaves);
2. **then `goto l_ret__<k>`**, k counting the method's such returns from 1 in lowering order;
3. **at the end of the method's body,** after the fall-through's rows (the `missing-return` or `noreturn` row, or a `void` function's own end
   rows): one `goto l_end`; then for each k in order `label l_ret__<k>`, **the rows a `return` writes after its value, unchanged in text and in
   order** (the scope exit of every block open at the `return`, innermost first; the `noreturn` row, or the result's well-formedness rows and
   the rows of the postconditions), and `goto l_end`; then `label l_end` and the leak rows, as before.

A `return` outside every loop, and a method without such a `return`, are lowered as before, byte for byte. The rows are built while the
`return` is lowered (they read the scopes open there) and keep their positions: every error is reported where it was, at the `return`.

*Sound because* the rows are only moved, to a state that is the function's state at the `return`. Viper checks a loop body in the invariant's
state; at an edge that leaves the loop the state is the body's state joined with what was framed out at the loop's entry, one join per loop
left (Silicon: `rules/Executor.scala` 96 to 104, `handleOutEdge`; silver: `cfg/utility/LoopDetector.scala` 296 to 345 splits an edge that leaves
several loops into one out-edge per loop). No statement of the loop can have changed what was framed out: the loop held none of that share, and
where it carries a fraction of a place whose rest stays in the frame it held less than `write`, so it read the place and never wrote, freed or
handed over the whole. The join adds the amounts and takes the two values of such a place as equal (`rules/StateConsolidator.scala` 134 to 139),
which they are for that reason: a landing may know more than the loop's body did, and no more than is true at the `return`. That is the state a
`return` after the loop sees, and the state in which the leak row after `l_end` and Silicon's own check of the method's postcondition already
run (0047 item 7). No row is dropped, weakened or reordered; no `inhale`, no axiom; the loop's invariants, places, back-edge rows and what it
carries are unchanged.

*Read before code (T-A, the il-analyst's `build/s12/s1/il-analyst-report-1.md`, kept in `internal/pending/s12/s1/`):* no row's text depends
on loop state (none of the functions reads `loop_stack_`, `cur_loop_` or another member a loop's lowering sets and leaves set; two edges of
the call graph are cut by argument, not by reading: `call()`, because a contract holds no call that is lowered as one, `check.cpp` 9655 to
9657, and `result_splits`, which `mem_read` reaches only past `track_mem()`, false at a statement and in a contract, `lower.cpp` 15889 to
15892), there is one writer of `goto l_end`, no pass over the finished tree depends on a row's place, and every row has the `return`'s
position.
- **The functions:** `ret`; `scope_end`, `scope_exit`, `array_scope_exit`, `owners_exit` with `ending_row` and `returned_owners`; the two
  well-formedness blocks of `ret`; `postconditions` with `literal_returns`, `atom_returns`, `range_returns`, `block_returns` (`block_rows`),
  `instance_returns` (`separation_rows`, `instance_rows`, `fold_on_demand`, `null_instance_fold`, `payload_rows`), `getter_frame_rows` and the
  clause rows.
- **The locals the moved rows assign,** which leave the loop's set of assigned variables: a row's temporary `t__<n>` (an array member's or an
  array block's first slot; read by the rows after it, in the same landing), `out_<n>` (a partnerless output amount; read by the next row and by
  the method's `ensures`), `exm_L<n>__0` (a list's leak ghost; read by the leak row after `l_end`). Each is assigned before it is read on every
  path that reads its value. Two spellings stand as before: a guarded block site assigns `t__<n>` under its guard `g` and names it in `g ==> …`
  rows, vacuous where it is not assigned; and `out_<n>` and `exm_L<n>__0` are not assigned after the `assert false` of a `return` of a function
  that does not return, nor after the `missing-return` row of a fall-through: a path that reaches the rows that name them has failed at
  `assert false` or is infeasible. (After that fall-through the leak ghost was a havocked loop target and is now an unassigned local: both are
  unconstrained.)
- **Read by the moved rows, assigned in the loop:** `res` and its leaves, and the variables, ghosts and cells the function's body assigns. The edge
  out of the loop changes the heap only, never the store.
- **An empty landing** (a `return` with no end rows, as in many predicate loops) is written all the same: its label and its `goto l_end`.

*What it gives back:* a `return` inside a loop of a function whose end rows need what the loop does not carry: a `requires` block site, a list
(0071's deviation D4), the place of a parameter the function assigns (0040), and whatever a later record adds to a function's end. A wrong
program is reported with its own error where the false `permission` stood before it (a leak that the false alarm hid is now `leak`).

*Unchanged:* what a loop carries (item 3's trigger "the body holds a `return`" stays, now redundant for the rows; 0056 item 11; 0075 item 10;
question 1105: dropping it is a matter of speed only, M8); `break`, `continue` and `goto` (item 7: their scope exits stay at the jump, and what an
outward `goto`'s exits need the loop still carries); the value's evaluation (question 1104: an access in the `return`'s expression is an
access inside the loop, so a read there of what the loop does not carry is still reported at the read; a local set before the loop mends it).

**9a. The lint** (default deny; amends item 9 and record 0071 item 14; amended by record 0077 items 5, 7 and 13: a landing of a method with a kept walk also holds the walk's step and give-back). In every method of every linted file (the emitted programs and the
self-test cases; the hand-written `tests/viper-smoke/memory/` files, 23 of which have the old shape, are not linted and stay as they are):
1. no `goto l_end` stands inside a `while`;
2. the labels `l_ret__<k>` are numbered 1 to n, each stands once, at the method's top level, in one region that begins after one `goto l_end`
   following the fall-through's rows and ends at `label l_end`;
3. each label has exactly one `goto`, inside at least one `while`, and the gotos stand in the order of their labels;
4. a landing ends in `goto l_end` and holds only the statement kinds a `return`'s rows have, never a `while`, a call, a store, an `inhale`,
   a written `unfold`, a label or another `goto`. The kinds, as read in the base `return` tails (T-L; the corpus's by the advisor's count)
   and in `ret()`: `assert` (never `assert forperm`); `exhale`; an assignment to `t__<n>`, `out_<n>` or `exm_L<n>__<m>` (never of a call of
   a method); an `if` that holds only `assert` lines, or the one assignment of a guarded temporary `t__<n>` (an array block's site under its
   guard); the block of a fold on demand and the null instance's fold; the guarded `unfold` of a node that the `ensures` hands back by its block (record 0071 item 6, last bullet; question 1421, S14). A landing may be empty;
5. the rows of one landing have one C position. (Every row of a `return` has the `return`'s, T-A; the emitted text does not give the `return`'s
   own position, because neither a `goto` nor the result's assignment has a map entry, so the lint can ask for one position and not for the
   right one. Two landings whose bodies are exchanged therefore lint clean; a program with three returns, the second wrong, must fail at that
   `return`'s line alone, and is a test.)

A method that names a landing's label anywhere is held to the whole shape at once: in it, a `goto l_end` inside a `while` is refused from the
lint's first commit on, before (1) holds for every method.

**Every rule that reads the rows before a `goto l_end` reads a landing as the tail of its own `return`:** the
scope-exit rule of arrays of aggregates judges each landing by the arrays in scope at its jump; the literal and
read-only holders' return rows, whose run must now be followed by `goto l_end` or `label l_end` and by no other
`goto`. **In a method with landings the fall-through ends at the one `goto l_end` before the first landing:** every
rule about the end of the body reads that line in place of `label l_end`, its `assert false` exemption included (where
that exemption asks for a `return` seen before it, a jump to a landing is one); `label l_end` is then reached only
from `goto l_end` lines and needs no rows of its own. **The exception that admitted a `return`'s fold on demand inside
an ordinary loop (`return_tail_reaches_end`) goes,** with (1), in the commit that changes the lowering; until then,
the lint admits both shapes (question 1110: no emitted program has a landing before that commit).

**Added during the session** (questions 1116 and 1117; the advisor; each measured over the corpus's landings first, 0 correct texts refused):
- **the scope exits of plain locals and structure locals.** A local whose liveness cell some scope exit of the method exhales is exhaled, once, in
  the landing of every jump it is certainly in scope at. Before S12 no lint rule read these exits at a `return` at all: with one dropped, a
  function that hands back the address of its dead local lints clean and verifies. Outside landings that is still so (tests guard it;
  `internal/notes/m4.8.md`), and in a landing where another exit line of the same local stands between its allocation and the jump, or where no exit
  line of the local is left in the method;
- **a row over an array of structures bound in a block** may stand in a landing whose one jump stands in that block after the binding (the array
  bound in an `if` with the `return` in it). Still refused though right: a plain block with such an array that ends in a `return`, a `continue`
  or a `break`, and arrays in braced `switch` cases. A rule for the first two was built, read and taken out again: it read a jump's scope from the
  order of the text, which is wrong behind a label, and let a text with two or three exits dropped together lint clean (`internal/notes/m4.8.md`).

- **M4.7's snapshot of a list over `*n`** (record 0076 item 16), added when S12 and M4.7 were joined: a landing may also assign `exm_P<n>__<m> :=
  (perm(n.v) > none) ? n.v : null`, exactly; the rule that asks for that row once in each `return`'s tail reads a landing as such a tail and
  takes the one `goto l_end` before the first landing for the fall-through's end.

*Not built:* a loop's own node variable named in a landing (the plan's 9a admitted it). No row of a `return` names one (its rows are over formals,
the result, holders, cells, ghosts and temporaries: T-A, T-L), so the lint keeps refusing such a text (`body_local_of`); home
`internal/notes/m4.8.md`. A program that needs one is T-L's first row: the admission is built from that text.

**As built (S12, session 1, 2026-12-23).**
- **7a** in `ret()` and the function's epilogue (`src/vir/lower.cpp`, `Fn::landings`; +25 -4 lines): the rows are built where they always were and
  the finished run is moved into the landing, so their text, order, positions and the numbering of temporaries are the old ones by construction.
- **Proof that they only moved:** on `main` at `a2c6abbe`, 113 of 13,122 regenerated programs and 37 of 4,890 self-test cases change, and for each
  an inverse transform gives the old text and map byte for byte; every other text, map and rejection output is identical. Each of the 113 programs
  was run through Silicon on both binaries: 107 with the same outcome, 6 are the three flips in both modes; no time cost (1,019 s and 1,014 s).
- **Three pinned false alarms verify** (answer 1102): `own_list_loop_return_in_ordinary.c`, `own_list_loop_return_frame.c`,
  `loop_reassigned_param_return_no_atom.c`.
- **A correction to the "Unchanged" paragraph and to question 1111:** in a loop over a list, `return s->count;` with `s` the list's holder is not
  reported as `permission` at the read: such a loop is refused with a diagnostic (0070 item 11), before S12 too. What is reported at the read is an
  access through a parameter the function assigns.
- **The audits:** A (the lowering) passed, no wrong program found; L (the lint) found one hole in the new lint, mended and read again; the last
  re-read found another in an addition, which was taken out. Each was a text the lowering does not write.
- **Joined with M4.7 and with the fixes of questions 1020 and 1021 before its full check** (the owner, 2026-12-23): on M4.7's tree 127 programs change (the 113 and
  14 of M4.7's own), each by the same move; Audit J read the joined `ret()`, epilogue and lint: pass.
