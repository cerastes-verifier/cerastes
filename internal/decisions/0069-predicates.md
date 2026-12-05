# 0069 — Predicates (M4.5f1)

- **Status:** filed (2026-12-05, M4.5f1 session 1), written before code (invariant 6) from the plan's §2
  (`.claude/plans/m4-5f1-predicates.md`, approved by the owner on 2026-12-05); to be revised only by P87's and S56's
  decision tables (the plan's §2; `internal/il-inventory.md`, chapter M4.5f1; fixtures
  `tests/viper-smoke/memory/s56_*.vpr`) and by the audits (AR, A1, A, B, C; the lane's AL1 and AL2 amend record 0067).
  From its filing on, this record wins over the plan. Owner decisions (`internal/questions.md`, the block "The planning
  of M4.5f1"):
  - **545** "Both forms": the value inside a predicate is read by a getter (`pure`) function, the documented idiom,
    and the direct form `cerastes_unfolding(P, e)` is also accepted in contracts. One `cerastes_unfolding` takes
    values too (P87 (b)'s shape U2, which M4.5f2's list getters need), so the direct form's entry value is
    `cerastes_old_value(cerastes_unfolding(P, e))`.
  - **546** the token-level check of the lint is lane L of session 1 (record 0067 item 17); the freeze lands only
    after one clean re-read.
  - **547** "None of them": no optional part is built. Question 451 is settled: pointer arithmetic, a difference or an
    ordering in a `pure` function's body or its own contract stays rejected, home M8.
  - **548** "Cut them": no value clause and no value parameter in a predicate; a read predicate is exactly
    `cerastes_owns_block(p)` over its one pointer parameter. So no new error category.
  - **The narrowings approved with the plan** (each fail closed): an instance stands only in the contract of a
    function with a body, with no atom beside it (both close a way to verify a wrong program vacuously: item 4); a
    getter is not applied in a `check`; a call of a function whose contract holds an instance is a statement of its
    own.
  - Settled by the planner with the advisor, for the owner's review: the liveness cell stays beside the instance
    (item 5); getters get the name family `pg_` (item 8); fact (ii) of 0062 item 8 is not written for a getter.
- **Amends** 0006 item 8, 0011 items 4 and 7, 0028 items 6 and 13, 0047 items 4 and 7, 0062 items 1 and 3 to 8, 11
  and 12, 0067 item 15 (a).

## Context

Record 0011 item 4 reserved `[[cerastes::predicate]]`: a predicate's body is never read and every use of a predicate
(in a contract, a `fold`, an `unfold`, a call) is rejected. VeriFast's `cell.c` (the port of this row) states the
ownership of a heap cell and its value through one predicate `cell(c, v)`, opened and closed around each write. This
record gives a predicate its meaning in the narrowest form the port needs: a predicate owns exactly one allocation,
the one its pointer parameter points to the start of (`cerastes_owns_block(p)`, record 0047 item 4); an instance
`P(a)` in a contract hands that ownership between caller and callee as one resource; `fold` and `unfold` convert
between the instance and the atom's cells; and a `pure` function over an instance (a getter) or the direct form
`cerastes_unfolding(P(a), E)` names the values inside, with `cerastes_old_value` for their entry values. Everything
else a predicate could hold (values, conditions, recursion, borrowed memory, ranges, loops) is rejected at its C line
with a home (the plan's §1). Facts: P87 (the IL of the new forms and the shapes of the two new macros) and S56
(Silicon on this record's Viper), in `internal/il-inventory.md`, chapter M4.5f1; the table at the end maps each outcome
to the branch it took.

## Decision

1. **A read predicate.** A `predicate` is **read** when a contract, a `fold`, an `unfold` or a `cerastes_unfolding`
   names it. It is defined in a verified file of the unit; it is not a member, a template, an instance, a lambda,
   variadic, `constexpr` or `consteval`; it has exactly one parameter `p`, a pointer to `bool`, an integer, an
   enumeration, or a structure whose every member is one of those (`cell.c`'s). Its body is exactly `return
   cerastes_owns_block(p);`. Any other predicate that is named: tag **`predicate`** (the message says which rule and
   the plan's §1 home), at the predicate, once. The body holds no operation, so it has no obligation and no definition
   check; the input "R1–R13 and the static-assertion cross-check reach predicate bodies" (`internal/notes/m4.5f.md`)
   moves to M4.5f2 with value clauses, and a `static_assert` in a body is one of the rejected forms. An unread
   predicate is as before (its region exempt).
   **Which refusal applies** (so that no pin of today changes its tag or line): the refusals a predicate's
   declaration gets today stand first and unchanged, whether or not it is read (a marker or `owning` on it or its
   parameters, `unsupported_annotation` at the declaration; a `static` local, `unsupported_declaration`); a predicate
   named where no instance may stand keeps today's refusal at that place and is not read by it (in a `check`, a loop
   invariant or a `decreases`, `call_in_annotation` at the call; as `cerastes_forall`'s callee, `unsupported_annotation`
   at the clause), the messages naming §1's homes; in a contract, an instance in a position item 4 refuses gets that
   refusal at the instance and is not read by it; only a predicate named in an admitted position (item 4's conjunct, a
   `fold`, an `unfold`, a `cerastes_unfolding`) is judged by this item, and then once, at the predicate.
2. **VIR.** `Function::predicate`: the block atom is its `requires_` (a predicate has no contract: 0006 item 8); no
   statement body; neither verified, trusted nor `pure`: every site of the traps' section 6
   (`internal/pending/m4.5f1/planning/traps.md`) learns the third kind. An instance is **`Expr::Kind::Instance`**
   (callee, argument, `c_text`), **not** an `AtomKind` (`site_takes_cell` would make any new kind a cell site that
   frames reads: traps, section 2); `AtomCollector` and every enumeration of atoms get an explicit branch for it that
   is an internal error outside the positions below. `Stmt::Kind::Fold` and `Unfold` carry the instance in `expr` (so
   `stmt_touches` and `writes_in` see it). `Expr::Kind::Unfolding` (instance, value). `check.cpp` backstops every
   position rule of items 1 to 10.
3. **The Viper predicate** `P_<name>__<id>(p: Ref)`: the block atom's lines as a method's `requires` writes them
   (`CMode::Method`, amount `write`, the flags set), **without `acc(lvloc(block_of(p)).lv)`** (item 5).
4. **An instance in a contract.** `P(a)` is a top-level `&&` conjunct of the `requires` or `ensures` of an ordinary
   function that has a body in the unit. `a` is a bare pointer parameter (its entry value in an `ensures`) or the
   result name. **In a contract that holds an instance, every atom is an instance, a pointer is the argument of at
   most one instance per clause list, and neither the parameters, the result nor the function carry a marker or
   `owning`**; an instance anywhere else in a contract (under `!`, `||`, `?:` or a guard; in a bodiless function's
   contract) is refused too. Each refusal is `unsupported_annotation` at the instance (the tag of 0047 item 4's
   same-root rules in `finish_atoms`), its message naming the plan's §1 home; `check.cpp` backstops them beside 0047
   item 4's same-pointer rules, which see `owns_block` sites only. Why: beside an atom on the same block, or twice, or in a bodiless `ensures`, the liveness line below gives
   more than `write` on one cell, an infeasible state in which everything verifies (the plan's cold read, B1; the
   traps' surprise on `owning`).
   - **Viper:** `a != null && acc(P(a), write) && acc(lvloc(block_of(a)).lv, write)`.
   - **At a call**, before it, after the arguments' own obligations and before 0028 item 3a's liveness use rows of
     the arguments (the order a block callee's rows have today: `cell_template.vpr` of S56), in clause order, each
     `permission`: the instance is held (`perm(P(a)) >= write`: "the call needs `cell(c1)`, which this function does not hold");
     `a != null`; the whole liveness cell is held (`perm(lvloc(block_of(a)).lv) == write`); per pair of instances of
     the clause list, `a != b` on the pointers (an instance's pointer has offset 0, so this is the blocks' test). **At a return** the same rows
     for the `ensures` (at the `return` or the closing brace, a note at the clause). Viper's own exhale is the
     `internal` backstop. An instance has no ghost amount and no partner.
   - **`f__wf`:** an instance adds no row; it is the site that frames getter applications (item 8).
   - **Its calls stand alone** (0028 item 13 names a refusal for predicates that was never built: traps, section 3).
     A call of a function whose contract holds an instance is the whole of an expression statement, of the
     initializer of a local whose address is not taken, of the right side of an assignment to such a local, or of a
     `return`'s operand; each argument is a constant or an unmarked variable whose address is not taken. Anything
     else: `unsupported_expression` at the call.
5. **Liveness stays beside the instance.** 0028 item 3a asserts `p != null ==> perm(lvloc(block_of(p)).lv) > none`
   before every use of a pointer value, an argument included; with the liveness cell folded away, `cell_set(c1, 5)`
   in `main` would fail. So the predicate holds the token, the head's pure lines, the lengths, the leaves and their
   flags, and whoever holds the instance at top level holds the block's full liveness cell beside it: from the
   allocation (a `fold` takes none of it) or from the contract (item 4). No liveness row changes; `free` after
   `unfold` finds the full cell as today; two instances are distinct by their two full cells. S56 (a) decides.
6. **`fold` and `unfold`** are statements of an ordinary function that holds no loop (otherwise
   `unsupported_statement` at the first of them: the loop's places would have to learn the cells an `unfold` gives).
   A loop beside an instance that stays folded is a test with two allowed outcomes: it verifies (the instance framed
   around the loop), or it is pinned as a false alarm for M4.5f2 (the loop's heap places snapshot liveness for
   pointer locals: M4.5e2 session 5's pinned class). The argument is a pointer variable whose address is not taken
   and that is not marked.
   - **`unfold`:** `permission` "unfolds `cell(c)`, which this function does not hold" (`perm(P(a)) >= write`), then
     `unfold acc(P(a), write)`.
   - **`fold`:** the rows a call gives for a callee whose `requires` is `cerastes_owns_block(a)`, in their categories,
     without the liveness row: null, shape, offset 0, the token and each leaf's permission (`permission`: "folds
     `cell(c)` without owning …"), the flags (`uninitialized`: "folds `cell(c)` while `c->x` has no value"), and
     every other line of the predicate's body as an explicit row (S56: the `lvloc(block_of(a)) == loc(block_of(a),
     -2)` tie, the lengths, each leaf's `d ==> range` as S36's `internal` row), so Viper's `fold.failed` is never
     the only check; then `fold acc(P(a), write)`.
   - Viper's `fold.failed` and `unfold.failed` are `internal`. The owner ghosts (`held_v`) are not touched, which is
     why a marked pointer is refused (traps, section 7).
7. **Leaks through a predicate** (`forperm t: Ref [t.tok]` sees only top-level tokens). For each read predicate,
   wherever a token leak row stands (the function's end; a loop's back edge) a second row: `assert forperm x: Ref
   [P(x)] :: <exemption>`, category `leak` ("`f` may return while it still holds a `cell`, which owns an allocation
   that its `ensures` does not hand back"). The exemption is the disjunction of `x == a` over the `ensures` instances
   of `P`, or `false`. At a back edge it is `false`, and the row stands when the body calls a function whose
   `ensures` holds an instance (`loop_may_allocate` learns this). `is_heap_program` counts a read predicate (else the
   unit has no `tok` field and no leak row at all). S56 (b) decides.
8. **Getters** (amends 0062 items 1, 3, 6, 7, 8, 11). A read `pure` function whose `requires` holds an instance is a
   **getter**. Every atom of its `requires` is an instance over a distinct bare parameter; a pointer-to-structure
   parameter is admitted only as an instance's argument (otherwise `pure_function`, as today). Its body is `return
   cerastes_unfolding(P(p), E);`, `P(p)` one of those instances; `E` reads scalar leaves (`p->m`, `*p`) of that object,
   holds what 0062 item 3 admits otherwise, and applies no getter (so none is recursive).
   - **Viper:** a function **`pg_<name>__<id>`**, `requires acc(P(p), wildcard)` per instance, body `unfolding
     acc(P(p), wildcard) in E`; a read is framed by the unfolded body (no `ite` chain). **The name is a family of its
     own on purpose:** both readers of 0062 item 11's accepted warning (`src/driver/silicon_output.cpp`,
     `scripts/run_tests.py`) accept it for `pf_` names only, and that item's argument excludes `unfolding`; so the
     warning on a getter is exit 3 unless audit round B traces the argument in the pinned Silicon and this record then
     widens the readers. S56 (c) records whether it appears. Every other site keyed on the `pf_` name takes `pg_` too
     (0062 item 6's empty `decreases` line on the prelude functions, the lint's heap-read test of 0062 item 12, the
     emitter, the map's rows).
   - **Its definition check** `pg_<name>__<id>__wf` (0062 item 9): a read under the unfolding is a ghost value; the
     method assumes the block atom's pure lines at the argument (non-null, shape, offset 0, lengths) and each leaf's
     type range (the atom is unmarked: every flag set, every value in range).
   - **Applications** stand in the `requires` and `ensures` of an ordinary function with a body, and are lowered again
     at its calls and returns (0062 item 7). Rows: one framing row per instance, first: `permission` "calls
     `cell_value(c)` without holding `cell(c)`" (`perm(P(a)) > none`); then the callee's value clauses as 0062. In the
     method's contract the guard `G` is, per instance of the getter's `requires`, the disjunction over the contract's
     instances of that predicate in the application's state of the equality of the arguments (the `requires`
     instances for a `requires` clause and under `cerastes_old_value`, the `ensures` instances otherwise).
   - **`f__wf`:** `hva_` ghosts and fact (i) as 0062 item 8. **Fact (ii) is not written for a getter** (its guard `V`
     does not show that the instance can be held, which that item's argument needs: the cold read's S1; a false alarm
     only, and `cell_value` has no `ensures`). No keep fact: an instance is held in full, so a contract that needs the
     value unchanged says so with `cerastes_old_value`.
9. **The direct form** (question 545). `cerastes_unfolding(P(a), E)` as a value in the `requires` or `ensures` of an
   ordinary function with a body is the application of a getter the encoder synthesizes (`pg_unf__<id>`: its
   parameters the parameters that the instance and `E` name, its `requires` the instance, its body the unfolding), so
   items 8 and 10 are its rules. `P(a)` must be an instance of the same contract.
10. **`cerastes_old_value(e)`** stands in an ordinary function's `ensures`; `e` is a getter application or a direct
    form over bare parameters, and names no result. It is the application's value in the entry state (`old(pg(args))`;
    in `f__wf` the `_pre` ghost); its guard and framing read the `requires` instances. Anything else under it is
    rejected. In VIR it is a node of its own (`Expr::Kind::OldValue` over an `Apply` of a getter), so 0062 items 4 and
    5's refusal of an application under `Old`, with its `check.cpp` backstop, stays as it is.
11. **`<cerastes.h>`** gains `cerastes_unfolding(P, e)` and `cerastes_old_value(e)` in the shapes P87 picks; with
    another compiler `cerastes_unfolding(P, e)` is `(e)` (a getter's body compiles), and `cerastes_old_value` is only
    ever inside a contract macro. Both are specification functions for `il_query` and `annotation_checks`, and the four
    names (the macros and their `_` functions) join both lists of protected names (`is_cerastes_name` in
    `src/driver/edg_args.cpp`; `annotation_macro_changed`'s in `src/backend/annotation_checks.cpp`: 0008 item 2, 0011
    item 2), each with a must-reject test.
12. **The lint, G rules only** (record 0067): a top-level `predicate` is `P_<name>__<id>` with a body, the body a block
    atom's lines without the liveness `acc` and nothing else; `fold` and `unfold` only as statements of a bodied
    method that is not `__wf`, with `write`; `acc(P_…)` with `write` in a method's `requires` and `ensures` beside its
    non-null and liveness lines, and with `wildcard` in a `pg_` function's `requires`, nowhere else; `perm(P_…(…))`
    only in an `assert` row; a `pg_` function: bodied, an empty `decreases`, its `requires` those of a `pf_` function
    plus the predicate permissions, its body one `unfolding … in` over a heap-free-of-`acc` expression, its `__wf`
    method present, applied where a `pf_` function may be and never in an `invariant`. **0067 item 15 (a)'s bracket
    gate is amended** to admit `forperm x: Ref [P_<name>__<id>(x)]` in item 7's row and nowhere else, **and 0067 item
    17's allow-list (e) gains `predicate`, `fold`, `unfold` and `unfolding`** (a G rule is never widened silently);
    the map's entries for `fold.failed` and `unfold.failed`. Row rules only on the "freeze parked" branch of 0067 item
    17. **Question 430** (the type witness when `pure` functions over structures are lifted): a getter's function holds
    no structure group, so no `function` head gets a witness on either branch; the group is in the predicate's body:
    with the freeze in effect no rule reads it, and on the parked branch the predicate's head line carries
    `// cerastes:struct-types` (record 0064 item 17's form) for the lint-owner's exact rule.
13. **Categories:** none new. **Tags:** `predicate`. **Facts:** P87, S56.

**Not built** (each rejected at its C line, pinned, with its home; `internal/notes/m4.5f.md` and `m8.md` list them):
- **M4.5f2:** a predicate body that is more than one block atom (a value clause, a value parameter, several
  parameters, a condition, a nested or recursive instance, a read of memory); a block atom on a structure with a
  pointer member (a list node); an atom beside an instance in one contract; an instance, a getter application or
  `cerastes_old_value` in a loop invariant; a loop in a function that folds or unfolds; a getter application in a
  `check` or in a `pure` function's body or contract; a call of an instance-holding function that is not a statement
  of its own; a read through a loaded pointer in a `pure` body; an application in a `decreases`.
- **M8:** `owns`, `reads`, `live` and ranges in a predicate body; a block atom on a structure with an array,
  structure, `owning` or marked member, and `cerastes_owns_vlibc_block` in a body; an instance in the contract of a
  function with no body in the unit (M6's manifest); a fraction of an instance; an instance under `!`, `||`, `?:` or
  a guard, or in a `check`; a pointer marked `owning`, `ref_to_uninit`, `must_init`, `not_invalidating` or `restrict`
  as an instance's argument; `cerastes_unfolding` anywhere else (a `check`, code, nested); the forms record 0062 item
  1 left "for M4.5f1" that no consumer needs; question 451's forms. **M7:** the C++ spellings (`cerastes::…`) of the
  two new functions.

## Facts and the branches taken

Each probe and spike of the plan's §2, its outcome (P87 in `internal/il-inventory.md`, chapter M4.5f1; S56 there too, from `build/m4.5f1/s1/il-analyst-report-1.md`; the dead-branch evidence of S56 (c) in `internal/pending/m4.5f1/s1/`), the branch taken and
the item it revised. An outcome outside its table stops the session and asks the owner.

| Row | Outcome | Branch taken | Item revised |
|---|---|---|---|
| P87 (a) a predicate's body; instances | the body is `return` of an `eok_call` of `cerastes_owns_block` over `var c`; an instance is an `eok_call` (type `bool`) of the predicate over a `param_ref` (`requires`, `ensures`), the result binder (`ensures`) or a `var` (`fold`, `unfold`: a `stmk_empty` carrying `[[cerastes::fold]]`/`unfold`); two instances an `eok_land`; parameters `int *`, `bool *`, an enumeration pointer and a structure of scalars alike; no diagnostic in either mode | Expected | 1, 4, 6 |
| P87 (b) `cerastes_unfolding` | U2: `comma(call(cerastes_unfolding_, <instance>), <e>)` in a `pure` body's `return` and in an `ensures`, both modes, no warning; the comma and its call carry the macro use's position, as `cerastes_old`'s nodes do. U1 also builds, not needed | Expected: U2 adopted | 9, 11 |
| P87 (c) `cerastes_old_value` | V1: `indirect(cast(call(cerastes_old_value_, <value>)))`; `int`, `long long`, `unsigned` the value itself, `bool` under an implicit cast to `int` (both modes), an enumeration itself in C23 and under a cast to `int` in C++20. **C1 (fail closed):** with V1 (and V2) an `e` that calls a `pure` function or a predicate is rejected `spec_call_in_code` by `annotation_checks.cpp`, because `__typeof__(e)` keeps a copy of `e` as the type's expression | Expected: V1 adopted; C1 is Part B's (the excusal of a type's expression under a cerastes attribute's argument only, with a must-reject twin) | 10, 11 |
| P87 (d) native compiles | clang 21.1.8 and GCC 16, C23 and C++20, `-Wall -Wextra -Werror`: 20 runs clean; `cerastes_unfolding(P, e)` is `(e)`. N1: a getter whose parameter occurs only in `P` draws `-Wunused-parameter` (a contrast probe only: a real getter's `E` reads each instance's object) | Expected | 11 |
| P87 (e) a getter's reads | `E` is the comma's second operand; a leaf read has no load node: `c->x` `points_to_field(var c, field x)`, `*p` `indirect(var p)`, `(*c).y` `dot_field(indirect(var c), field y)`; a loaded read has another `points_to_field` as its pointer operand; in the encoder's tree `Deref(MemberAddr(Formal))`, so `loaded_read` must peel the `MemberAddr`/`ElemAddr` chain and test its root | Expected: the reader's rule as stated | 8 |
| S56 (a) `cell.c` by items 3 to 6 | `s56_a_cell.vpr` verified (3.9 s; every fixture 3–11 s); twins one error each at their row: use after dispose and double dispose at the call's `perm(P) >= write` row (the instance rows stand before the arguments' liveness use rows, as a block callee's rows do today), `set` without `unfold` at the write row, a `fold` with no value at the flag row, an `unfold` not held at its row; feasibility twins reach `assert false`. Beside: an instance beside its own block atom, and two instances of one pointer, make `assert false` verify (item 4's rejections are needed); with the liveness cell inside the predicate (a') `create_cell`'s `res := c` fails its use row (item 5's reason); `free` of a folded instance and a read of a folded cell fail. Each S56 twin reported one error | Expected: (a') not taken | 4, 5, 6 |
| S56 (b) the leak row | `forperm x: Ref [P(x)] :: (x == res)` and `:: false` verify where nothing leaks; `main` that forgets a dispose fails at the predicate row only (the token row before it passes); a function that returns `cell(res)` and keeps a second cell fails its exemption | Expected | 7 |
| S56 (c) getters | `pg_` with `requires acc(P(c), wildcard)` and `unfolding … in` verified; `old(pg(c))`, unfold-write-fold changing the value, framing across a call on another instance, the guard form `(G ? pg(d) : 0)` and a caller of a function whose `requires` applies a getter verified; each twin one error at its row (a guard left out: Silicon's own `insufficient.permission` at the application, the backstop). **The axiomatisation warning appears** for a read under `unfolding` on a dead branch (inside or outside the unfolding), with the field read as its expression; none without a dead branch (`cell_value` prints nothing). The harness and the driver refuse it for a `pg_` name: exit 3, a false alarm | Expected; the warning recorded for audit B (0062 item 11's argument names "unfolding a predicate (e1d has none)": the trace must cover it) | 8 |
| S56 (d) `cell_swap` | `cell_swap(c1, c2)` passes its rows from the two liveness cells; `cell_swap(c1, c1)` fails at the `a != b` row, the instance rows before it pass; without that row Silicon's own `call.precondition` (`insufficient.permission` to `P(c1)`) reports, the `internal` backstop | Expected | 4 |


## As built (session 1, Part A: items 1 to 7 and 12)

Commits 1a (A1, the plumbing) and 1 (A2 to A4, the encoder, item 12's lint rules). Audits: A1 (no blocking item,
six should-fix items taken), A (one full round: 123 probes and the 56 pre-registered tests, no wrong program
verified; six should-fix items taken), the scoped re-read Ar of that fix batch, and A12 on item 12's lint rules.
- **Item 1.** The reader (`read_predicate`, `judge_predicate` in `encode.cpp`) follows the precedence paragraph; the
  six pins of today keep their tag and line. Homes for forms §1 does not place (each fail closed): M4.5f2 a
  pointer-to-pointer parameter, a block atom on anything but the parameter, an instance over a loaded pointer or an
  offset; M8 a `const` pointee, no parameter, a weak or variadic predicate. `call_in_annotation`'s message gains the
  home for a predicate (`reject_pure_predicate_call.c`'s text). `check_program` refuses a predicate `Function` that no
  instance names, so "an unread predicate is as before" does not rest on the encoder alone (audit A1).
- **Item 2.** `AtomCollector` skips an instance; the positions it may not take are refused by `check_program` before
  lowering, and `instance_node` is an internal error outside a method's contract, `f__wf`, a call and a return.
- **Item 4.** The rows stand in the order item 4 gives; an instance-only clause that lowers to `true` is skipped at
  calls and returns, as an atom-only clause is (audit A). The stand-alone rule is the encoder's, with `check.cpp`'s
  backstop: a call of an instance-holding function stands alone only as the whole of an expression statement (a flag
  `statement()` sets for a whole expression statement), the initializer of, or the right side of an assignment to, an
  automatic local or a parameter that is not `static` or `extern`, whose address is not taken, in an enclosing routine
  (audits A and Ar), or a `return`'s operand. Admitted as the right side of an assignment, since it is one in C source
  terms: the implicit conversion of the call's value to the local's type (`long y; y = cell_get(c);`: the value
  conversion is checked as any call's; re-read Ar2), and the assignment that is a `for` loop's first clause (`for (y =
  cell_get(c); …)`, evaluated once before the loop; Ar2: verifies, its twin fails). Refused with
  `unsupported_expression` at the call, home M8 (no consumer; deviation of session 1): such a call as a comma operand,
  as an arm of a `void` `?:`, in a `for` step, or under an explicit `(void)` cast (`(void)cell_get(c);` included; a
  plain `cell_get(c);` discards the value). An implicit permission that is not a contract atom (a by-value structure
  with an `owning` member, `main`'s `owning` globals) leaves the state feasible beside an instance (audit A's v5, v6),
  and no instance can be folded over a block that has no free token.
- **Item 6.** An `owning` parameter is refused as a `fold`/`unfold` argument and as an argument of an
  instance-holding call (audit A1). `writes_in` of a `fold` or `unfold` is reachable only from a loop's places, which
  the checker refuses beside them: a plain internal error, pinned by a self-test case. The loop beside a held instance
  verifies (the first of item 6's two outcomes: `pred_loop_beside_instance.c`).
- **Item 7.** The exemption of a one-instance leak row is printed without parentheses (`:: x == res`).
  `held_updates` does meet an instance through an unmarked alias of an `owning` local; both outcomes are right (the
  alias disposed: verified; not disposed: `leak`), since a stale-true owner ghost gives only a false alarm and a
  stale-false one is caught by the two `forperm` rows (audit A).
- **Item 12.** `lint_predicates` admits exactly the shapes above, by default deny, as G rules (audits A12, A12r): the
  predicate's body is read as one block atom (each core line once, one block length, one length per member that holds
  a leaf, each leaf's `acc` lines, flag and `d ==> range` exactly once, the range that of the leaf's type); a clause
  holding an instance mixes no `==>`, `<==>`, `||` or `?:` with its `&&` chain; an instance stands in a bodied
  method's contract only, once per contract; every name a rule captures is looked up, never trusted as text (an
  instance's, a `perm` row's, a `fold`'s argument and a leak row's exemption term a formal, result or local of the
  method head, never the row's bound `x`; each predicate declared in the file; no binder on a line that names `P_`;
  numbers canonical); the head carries no `// cerastes:struct-types` witness, on either branch of the freeze (no rule
  reads one: the body is checked as a whole; question 430's branch); `allowed.txt` gains `predicate`, `fold` and
  `unfold` (`unfolding` with Part B).
- **Listed limits (false alarms, fail closed):** a comparison of two pointers whose instances are held is a
  `pointer-comparison` error (their bounds facts are inside the predicate); `cerastes_live(p)` of a folded block
  fails; a loop body that uses an instance held outside the loop fails at its held row.
- **Each S56-style twin fails once:** a failed row is assumed afterwards, and an assumed `perm(P(a)) >= write` with no
  chunk held ends the path, so a twin that omits a `fold` reports the missing row, not also a `leak` (three
  pre-registered expectations corrected after their first run, question 160).

## Consequences

- A predicate that owns one allocation is a resource that moves between functions as a whole; `cell.c` ports with
  its seven functions over `cell(c)` and the getter `cell_value(c)`.
- Every obligation of an instance (held, non-null, live, distinct; folded with every leaf owned and initialized; not
  leaked) is an explicit row in source terms; Viper's own `fold`, `unfold`, pre- and postcondition checks are the
  `internal` backstop.
- Programs accepted before M4.5f1 keep their Viper and maps byte for byte.
