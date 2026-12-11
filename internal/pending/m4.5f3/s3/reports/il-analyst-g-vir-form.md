# Part G: the VIR form and the lowering of ghost locals and ghost assignments (design note, Task 1)

il-analyst, M4.5f3 session 3, 2026-12-11. Nothing under `src/` or `tests/` was edited. Tags: [R] = read in the code at the cited
line (HEAD `99aa3ed7` plus the orchestrator's working tree: `src/vir`, `src/viper` are untouched in it) or output I produced;
[I] = inferred. Line numbers are the tree's today; they move once Task 2 edits.

## 0. What I need decided (details in section 8)

1. **Item 17 (a getter application in a `check` and in ghost code) is not reader-only work.** Today the reader refuses it
   (`src/backend/encode.cpp:11884`; probe below) and VIR refuses it twice (`check.cpp:8283-8288`, `lower.cpp:33000-33008`). The plan gives il-analyst
   no line for it (plan §5, Part G). I propose to build the VIR half (about 80 lines + cases) as step G6, in section 6. **Fail-closed
   default if you say nothing: ghost code stays integer/sequence-only without getters, item 17 pinned M8.**
2. **The lint refuses a `Seq[Int]` local today** (`scripts/lint_viper.py:316`, `:16859`: "A ghost local (`var g: Seq[Int] := e`) is Part G's and
   stays refused"). Part G's plan line names no lint-owner. Every Part G C test with a sequence ghost local would fail the lint on its own
   Viper. [I] (not run: no Part G program exists yet); a lint-owner (or the orchestrator) must take it.
3. `decreases` naming a ghost local, a `bool`/enumeration/pointer ghost local: refused (VIR backstop in this note; the reader refuses first), home M8.

Probe (item 17's status): `build/m4.5f3/s3/il-analyst/probe_getter_check.c` (a `CERASTES_CHECK(cerastes_seq_len(node_values(n)) >= 0);` over
`requires nodes(n)`), `build/cerastes verify` printed
`line 27: error #cerastes-unsupported_annotation: a call of the getter "node_values" in a `check` (a getter is applied in a contract, in a loop
invariant after an instance of its predicate and as a measure alone: M8, record 0070 item 8)`.

## 1. The representation: two new statement kinds and a flag on the variable

Decision: **new `Stmt::Kind`s `GhostDecl` and `GhostAssign` (appended after `Unfold`, as `Fold`/`Unfold` were appended: `vir.h:739-785`), plus
`Var::ghost` (`vir.h:824`, set only by a new `Function::new_ghost_local`)**; not a flag on `Decl`/`Assign`.

Why not a flag [R]: 22 sites compare `kind == Stmt::Kind::Decl` or `Assign` and would take a flagged ghost statement for a real local, each with
a different wrong answer: `vir.cpp:3048` (`stmt_declares`); `check.cpp:245` (`declares_cell`), `:4924` (`mark_alone`), `:5301` and `:5305` (a switch
body's declaration rules), `:8710`, `:9269` (`goto_problems`' skipped declaration); `encode.cpp:25431`, `:28642`; `lower.cpp:4093, 4117,
4142, 4824, 5646, 5724, 20447, 20453, 20563, 20820, 28711, 30367, 30470`. With new kinds none of them matches a ghost statement; the three that
**must** (a goto past a ghost declaration, a case label past one, the switch body's "statement before the first case") are listed in section 3 and
7, each an explicit edit. And four switches over `Stmt::Kind` have no `default` (`vir.cpp:477`, `check.cpp:4928`, `check.cpp:9967`,
`lower.cpp:20424`): `-Wall -Werror` (`CMakeLists.txt:29`) stops the build at each until it has an arm.

```cpp
// vir.h, Stmt::Kind, appended:
// record 0074 items 13 (b) and 15 (Part G): `var` (a ghost local: Var::ghost) = `expr`, an annotation expression of the type of `var`; GhostDecl declares `var`
// (always with its initializer; `var` is in scope to the end of the Block it is a direct statement of), GhostAssign assigns it.  Writes `var` and nothing else.
GhostDecl,
GhostAssign
// Var:   bool ghost {false};   // a ghost local (record 0074 item 15): named only by GhostDecl, GhostAssign and annotation expressions (check, loop invariant), never by code
// Function:  Var* new_ghost_local(std::string name, Type type, SrcLoc loc);   // new_local + ghost = true
// Builder:   const Stmt* ghost_decl(const Var* v, const Expr* init, SrcLoc loc);   const Stmt* ghost_assign(const Var* v, const Expr* value, SrcLoc loc);
```

Fields used: `var`, `expr`, `loc` only (as `Decl`/`Assign` use them). The expression sits in `Stmt::expr`, so every expression-based walker that
reads `s->expr` for a `Check` reads it for a ghost statement too (section 7, "generic walkers").

## 2. What the reader hands over (edg-backend's contract)

For `CERASTES_GHOST(T g = e);`: `Var* g {fn->new_ghost_local(name, type, loc)}`; the expression exactly as `annotation_statement` builds a `check`'s
(`encode.cpp:28413-28455`): `cx_.annotation = true; cx_.check_clause = true; expr(arg)` (no `truth_context`, no `mark_forall_positions`: the
value is no Bool, a quantifier in it must stay refused: `check.cpp:4701-4720`, `forall_ok_` unmarked), the `list_derefs` inserted `unfold`s before the
statement as for a `check` (`encode.cpp:28440-28448`), then `b_.ghost_decl(g, e, loc_of(s->position))`. Later uses of `g` in annotations are
`b_.local(g, loc)` (a `Local` node whose `var` is the ghost). `g = e`: `b_.ghost_assign(g, e, loc)`. The initializer/assigned value is converted to
`T` with `Convert` and its `conversion` row as for a code initializer (`check.cpp` requires `var.type == expr.type`, section 3 G4).

Rows: every row of the expression is drawn by `lower()` at the position of the node that causes it (`meta(.., e.loc, ..)`), as a `check`'s are; the
ghost statement has no assertion of its own. "At the statement's line" therefore holds when the reader positions the nodes inside the macro's
argument, as it does for a `check` (a one-line `CERASTES_GHOST(...)` has one line). [R: `lower.cpp:20510-20531` the `Check` arm, `:33000` ff. the application rows.]

The reader must never create a `Local` of a ghost `Var` in code, an `AddrOf`/`AssignE` of one, or a `Decl`/`Assign` of one; `check_program`
refuses each (G6 to G9), so a reader slip is an internal error, not a verification.

## 3. `check.cpp`: what `check_program` checks (positive identification)

Context: `Checker::stmt` is exhaustive (`check.cpp:4928`), so the two kinds get arms. `Ctx::Annot` with the flag `in_check_` already means "a `check`
expression": no calls, no side effects, no quantifier except at marked positions, sequences allowed (`seq_position_ok`, `:8062`), `Local` allowed
(`:5698-5703`) [R: `call` refuses `Ctx::Annot` at `:7985`; `assign_value`, `store_value`, `comma` refuse by `effects_allowed` at `:7267, :7326, :7405`]. A ghost
expression is checked with `in_check_ = true` and `Ctx::Annot` (like `:5382-5388`, without `mark_forall_positions`).

- **G1 (where):** a `GhostDecl` or `GhostAssign` is accepted only as a direct statement of a Block (including a Switch's body Block), through `child()`
  (`:3029`, as `Label` is: `:5473` is the precedent that `stmt()` refuses it elsewhere: "a ghost statement that is not directly in a block"). Function must be `verified()`.
- **G2 (the variable, `GhostDecl`):** `s.var != null`, `s.var->ghost`, owned by the function, `!address_taken`, `!owning`, `!ref_to_uninit`, `!is_param_copy`,
  `!compound_literal`, `!zero_filled`; type exactly an `Int` that is no enumeration with 1 to 128 bits, or `seq_type_ok` (`:8054`); `s.expr != null`
  (always initialized); declared after its initializer is checked (`int g = g;` reads an undeclared `g`: `declare` after the expression, as `:4996`), once (`declared_`), scope = the Block (`scopes_`). Not `declare()`
  itself: it refuses a sequence local (`:4885`, "not a bool or an integer"), which stays so for real locals; a `declare_ghost` shares `owned`/`declared_`/`scopes_`.
- **G3 (the variable, `GhostAssign`):** `s.var->ghost`, owned, `visible` (declared in an enclosing Block, the rule at `:5006-5013`), `s.expr != null`.
- **G4 (the value):** `s.var->type == s.expr->type` (the reader converted it); no struct, array, pointer or bool type reaches here (G2 excluded them).
- **G5 (reads):** `Local` of a ghost `Var` (and a `Local` of sequence type: `seq_type_gate`'s `default:` (`:8094-8097`) refuses it today, so the `Local` case is added there, ghost only) is accepted
  exactly when `ctx == Ctx::Annot && (in_check_ || in_invariant_ || in_once_invariant_) && !in_loop_measure_ && cur_forall_ == nullptr`: a `check` (not C's
  `assert`: `Ctx::Assert`), a ghost statement's expression, a loop invariant. Refused: code (`Ctx::Body`), a loop condition (`LoopCond`), a measure, a contract (`:5698-5703` already: "a local variable in a contract"), a
  case value, a global's or constant's initializer, a `do ... while (0)` condition (`Annot` with no flag), under a quantifier. A rejected read is
  `err(e.loc, "a ghost local named by code (record 0074 item 15)")`.
- **G6 (no other statement writes a ghost):** `Decl`, `Assign` with a ghost `var` is an error; `GhostDecl`/`GhostAssign` with a non-ghost `var` is an error. `Store` has no `var`.
- **G7 (no other expression names a ghost):** any `Expr` with `e.var != null && e.var->ghost` and `e.kind != Local` (`AddrOf` `:5860`, `AssignE` `:7267`) is an error, checked once in `expr()` before the
  switch (a ghost is never address-taken: G2).
- **G8 (switch, goto):** `declaration_seen` (`:5305`) is also set by a `GhostDecl`, so a `case`/`default` label after a ghost declaration in a switch body is refused (the existing message);
  a `GhostDecl` before the first case is already refused by `:5301` (it is not a declaration without an initializer). `goto_problems` (`:9269`) counts a `GhostDecl` between the goto and
  its label as a skipped declaration (`skips_declaration`; `encode.cpp:32672` turns it into the user's diagnostic "jumps past the declaration of "g"": item 15's must-fail).
  [R: backward and entering gotos are refused whatever they cross: `:9288`.] So **no path reaches a read of a ghost local without passing its initializer** (the only ways in: fall-through, a loop's
  next iteration, which starts at the Block's first statement), which is why a ghost local is never "flagged" (no `d_` flag, no `uninitialized` row).
- **G9 (the sequencer):** `Sequencer::stmt` (`:9967`) gets `expr(s->expr)` for both (no write is possible inside: `Ctx::Annot`).
- **G10 (per-function):** in the loop at `:2579`, a `ghost` Var is refused unless its type is as in G2 (a second, independent backstop for a Var the reader created and never declared).

Items refused unchanged: `throw` in a ghost expression (item 15 "owed"): not a VIR node (the reader refuses it; a reader refusal needs its own test). An initializer with a getter: section 6.

## 4. The lowering

`Lowerer::stmt` (`lower.cpp:20424`, exhaustive) gets
```cpp
case Stmt::Kind::GhostDecl:
case Stmt::Kind::GhostAssign:
    ghost_stmt(s, out);
    break;
```
```cpp
void ghost_stmt(const Stmt& s, std::vector<low::LStmt>& out)
{
    // positive identification: anything else is an internal error and writes nothing
    if (s.var == nullptr || !s.var->ghost || s.var->address_taken || s.expr == nullptr || !(s.var->type.is_seq() || s.var->type.is_int()))
    { internal_error(s.loc, "a ghost statement that check_program should have refused reached lowering (record 0074 item 15)"); return; }
    const bool saved {annot_};
    annot_ = true;                         // an annotation, as a `check`'s expression (lower.cpp:20522-20531)
    const LV v {full_expr(*s.expr, out)};  // the rows of the expression, at its nodes' positions, then its value
    annot_ = saved;
    assign(out, var_name(*s.var), v.e);    // `v_g__k := <value>`: the ONLY write; no flag assignment (a ghost local is never flagged), no owner/cell/scope code
}
```
[R: `full_expr`, `assign`, `var_name` as used at `lower.cpp:20446-20540`.] Viper: the local is declared once at the method's top by the existing loop over
`f.locals()` (`lower.cpp:32143-32149`: `ltype(v->type)` is `SeqInt` for a sequence: `:193-201`; the emitter prints `Seq[Int]`: `emit.cpp:259`), so `GhostDecl` is **an assignment, no declaration line of its own**:
```
var v_g__2: Seq[Int]            // top of the method (m.locals)
v_g__2 := sq_empty()            // GhostDecl  (rows of the initializer, if any, as `assert` lines just before)
v_g__2 := sq_cat(v_g__2, sq_one(1))   // GhostAssign
```
which is what S60 (d)'s `fill_ones` has (`tests/viper-smoke/memory/s60_d_lemmas.vpr:268-298`). For a sequence local the lowering also calls `use("sq_")` (a method local's type name `Seq[Int]` never stands without the prelude).
A ghost local has no value rule, no `flagged` entry (`find_flagged` only flags a `Decl` without an initializer: `:3328`), no scope row, no `owner_declared`, no leak row. `dummy_value` (`:3396`) keeps its
internal error for a sequence: nothing resets a ghost local.

The rows a ghost statement can draw are the expression's: `out-of-bounds` of `_at`/`_take`/`_drop` (item 5), `conversion` (reader's `Convert`, item 6's length row), arithmetic rows, `null-dereference`/`permission`/`uninitialized` of a `Deref` read in it (as in a `check`), and (step G6) the held row of a getter. None needs
new text.

## 5. Loops: a ghost assignment is a write of the loop

`loop()` (`lower.cpp:26030`) decides what a loop writes from `scan_assigned(*s.body, assigned, declared)` (`:26044`), whose switch is exhaustive (`vir.cpp:477`). Arms to add:
`GhostDecl`: `declared.insert(var->id); scan_assigned_expr(expr, assigned);` `GhostAssign`: `assigned.insert(var->id); scan_assigned_expr(expr, assigned);` (exactly `Decl`/`Assign`'s arms: `vir.cpp:479-486`).
Effects, all existing code driven by that set [R]:
- Viper havocs a local assigned in the loop body at the loop head (the comment at `lower.cpp:26829` is the existing reliance); the user's invariant must state the ghost value, or a `check` after the loop cannot use it.
- The automatic range invariant at `:26795-26826`: for an `Int` local it is `in_range(v)` with the existing check ids and text ("internal check: automatic range invariant of `g`"), unchanged. For a sequence local the
  `internal_error` placeholder at `:26803-26810` (A3's "Part G") is replaced by `sq_in(v, lo, hi)`: `E in {sq_in_range(low::var(var_name(v)), v.type, v.loc)}` (`:16043`), the same two `invariant.not.established`/`invariant.not.preserved` checks, the same
  `internal` category; `opt_.weaken_auto_invariant` (`:26817`) weakens it to `sq_in(v, lo, lo)` as it weakens an integer's (the mutation lane keeps one hook).
- A ghost local **declared inside** the loop body is in `declared`: no auto invariant, no user invariant can name it (it is not in scope at the loop's invariants): the Viper variable is havocked and assigned each iteration. An inner loop's ghost
  assignment is in the outer loop's `assigned` (`scan_assigned` recurses), so both loops havoc it and both invariants must state it.
- `writes_in` (`:23909`, `LoopWrites`: cells, fields, globals) records **no** heap write for a ghost statement: explicit arm `writes_in_expr(s->expr, w)` (it can only find reads); this is S1's answer, and the *local* write set is `scan_assigned`'s, not `writes_in`'s.
- A loop whose only memory use is a ghost expression that reads memory (`*p`, a getter) is "touching" through `stmt_touches` (section 7): the same as for a `check` in it.
- `DoOnce` (`do_once`, `:30992`): straight-line, no havoc; nothing to do.
- A predicate loop (`is_predicate_loop`, `vir.cpp:2943`) carries only its holders; a ghost `Int`/sequence local is no pointer, no cell, no owner: `predicate_loop_rules` (`check.cpp:8683-8840`) looks only at pointer variables, `address_taken` locals and owners, so a ghost local does not trip it [R: `:8726-8731`, `:8801-8806`, `:8820-8824`].

## 6. Step G6: a getter application in a `check` and in ghost code (item 17), if you say yes

Needed in VIR (reader: lift `encode.cpp:11884` for `check_clause` and the ghost statements; its own rows are the existing ones):
- `check.cpp:8283` (`apply`): the getter clause adds `const bool check_getter {getter && ctx == Ctx::Annot && in_check_ && fn_ != nullptr && fn_->verified()}` to the accepted forms; the argument rule `ok` (`:8413`: a `Local` pointer variable, not address-taken, or a named array) is the existing `in_check` one. `OldValue`/`Unfolding` stay refused (`:2077`, `:2190`).
- `lower.cpp:33000` (`apply_node`, the getter internal error at `:33004`): `cmode_ == CMode::None` with `annot_` and not `once_invariant_` and a getter goes to a new `apply_check_getter`: for each `ApplyConj` of `apply_conjuncts(g, args, env, true, &e)`
  (`:32693-32724`): `InstFrame` becomes an obligation `perm(P(arg)) > none` (`low::perm_of_pred(method_name(*c.inst->callee), args[c.arg])`, the cond `apply_inv_getter` pushes as a framing at `:33137-33153`) at the
  application, category `permission`, text from `apply_row_meta` (`:32856`: "this `check` calls `node_values(n)` without holding `nodes(n)`"; `apply_who` `:32820` gets "this ghost statement" for a ghost expression via a flag next to `annot_`);
  `SeqRange` and `Value` as in `apply_check` (`:33333-33345` and its tail); the value is the bare call `pg_..(args)` (the rows asserted first make Silicon's own precondition check hold, as `apply_check`'s comment says). Every other `cmode_`
  keeps its branch; any other getter position keeps the internal error at `:33004`.
- The held row is at the application's position; Silicon's own "insufficient permission" error never fires first because the row is the row before the application in the emitted order.
- Self-test: a getter in a ghost initializer over a held instance verifies; over an instance not held (after the instance was consumed by an `unfold`) fails at the row with the text above.
If you say no: the reader keeps its refusal, check.cpp/lower.cpp keep theirs, and the four refusals above stay the pin.

## 7. Every site of `backend.md` §7 and the other statement walkers

Statement kind switches, **15** (grep of `switch` followed by `case Stmt::Kind::` within 6 lines; kinds counted from each; today 19 kinds, 21 after):

| # | site | today | branch for `GhostDecl`/`GhostAssign` | |
|---|---|---|---|---|
| 1 | `vir.cpp:477` `scan_assigned` | exhaustive | explicit arms, section 5 | S1 (the local write set) |
| 2 | `check.cpp:4928` `Checker::stmt` | exhaustive | `GhostDecl`/`GhostAssign`: "not directly in a block" error; the real work in `child()` -> `ghost_decl()`/`ghost_assign()` (G1 to G8) | |
| 3 | `check.cpp:9967` `Sequencer::stmt` | exhaustive | `expr(s->expr)`, no write recorded | |
| 4 | `lower.cpp:20424` `stmt` | exhaustive | `ghost_stmt` (section 4) | |
| 5 | `check.cpp:7473` `step_shape` | `default: return false` | explicit `return false` (a loop step is never a ghost statement); `default` removed | S3 |
| 6 | `check.cpp:9198` `GotoWalk::walk` | `default: break` | explicit `break`; `default` removed; `goto_problems` `:9269` edited (G8) | S3 |
| 7 | `lower.cpp:3324` `find_flagged` | `default: break` | explicit `break` (never flagged: initialized on every path, G8); `default` removed | S3 |
| 8 | `lower.cpp:20639` `label_depths`, `:20708` `collect_jumps`, `:20747` `collect_gotos` | `default: break` | explicit `break` each (no label, jump or case); `default` removed | S3 |
| 9 | `lower.cpp:23131` `stmt_touches` | `default: return expr_touches(s->expr)` | explicit `return expr_touches(s->expr)` (its `var` is never a pointer/cell, the old `Decl` arm's first test is false by G2) | S2 |
| 10 | `lower.cpp:23201` `exits_of` | `default: break` | explicit `break`; `default` removed | S3 |
| 11 | `lower.cpp:23909` `writes_in` | `default: writes_in_expr(s->expr, w)` | explicit `writes_in_expr(s->expr, w)`, no cell/field/global entry | **S1** |
| 12 | `lower.cpp:31245` `case_checks` | `default: break` | explicit `break`; `default` removed | S3 |
| 13 | `encode.cpp:28168` `list_derefs_stmt` | `default: return` | **edg-backend's**: explicit arm with `Check`'s: `list_derefs(s->expr, out); return;` (a ghost expression that dereferences a list node needs its `unfold` as a `check`'s does); keep the rest | S3 |

Removing a `default` and listing all 21 kinds changes no behaviour (`vprdiff` and the self-test prove it) and makes the next new kind a compile error (-Wswitch under -Werror) instead of a silent arm: the "positive identification" of this note.
Switches 1 to 4 are exhaustive already. 
Generic recursive walkers (no kind switch; they read `s->expr`, `s->addr`, `s->var`, `then/else/body/step`, `stmts`) [R each]: `vir.cpp` `stmt_holds_inserted_fold` 2644, `stmt_holds_fold` 2900, `stmt_reads_member` 3015, `stmt_declares` 3040, `collect_local_uses` 3195, `calls_in_stmt` 3591;
`lower.cpp` `stmt_may_fill` 4813, `escapes_in_stmt` 5093, `has_loop_block_site` 8614, `collect_global_uses` 28553, `may_replace_local` 28704, `touches_cells_of_type` 28773, `stores_type` 28804, `may_replace_global` ~29330, `owner_values` 30353, `assigned_class` 30456;
`check.cpp:8715` (the `decls` lambda), `encode.cpp:28639` `declared_in`, `:31762` `in_struct_store_value`. Verdict: **no edit**. A ghost statement carries a `var` that is a non-pointer, non-cell, non-owner (G2) and an annotation expression with no call, store, assignment or comma (`Ctx::Annot`), so each asks a question
whose answer for it is the answer for a `Check` of the same expression (reads of memory in it make them conservative, never optimistic). The three that look at `Decl` by kind (`stmt_declares`, `declared_in`, the `decls` lambda) ask for pointer/owner variables only (checked at each caller: `lower.cpp` owners; `encode.cpp:28739-28748`; `check.cpp:8726-8731`), which a ghost never is. This is the one place the note relies on "ask only about pointers"; each is covered by a self-test (section 9).

Expression kinds (`E1` to `E4`): **no new `Expr::Kind`**, so no walker gets a new case; the one new meaning is a `Local` of a ghost `Var`.
- E1 `reads_heap` (`vir.cpp:2124`), encode's `value_reads_memory`: `Local` reads no heap [R: not in the heap-reading list]; same for a sequence ghost local. No edit.
- E2 `expr_touches` (`lower.cpp:23056`): `Local` touches memory iff `address_taken || type.is_ptr()` (`:23074`): false for a ghost. No edit.
- E3 `pure_body_rules` (`check.cpp:8840`): a pure body has no locals; a ghost `Local` there fails `visible`/G5 first. No edit.
- E4 `closed_expr` (`lower.cpp:31101`): `Local` is already in its internal-error list (`:31113`). No edit.
- Types: T1 (`Type::operator==`, `vir.h:166` ff.) done in A1; T2 `ltype` (`lower.cpp:193`) done; T3 `inv_dummy` (`:6302`): a ghost `Local` read has no guarded application, so it is not reached; T4 `dummy_value` (`:3396`) not reached (no reset), kept as an internal error; the Seq arm of `loop()`'s range invariant replaced (section 5); `element_range`/`range_check` are not called for a sequence (the invariant uses `sq_in_range`); T5 `type_name` (`emit.cpp:259`) done.
- Attribute traps A1/A2, leak P1, driver D1: not reached by a ghost local/assignment (a ghost statement has no attribute of VIR's; the reader's sweep is edg-backend's).

## 8. Open points and what each costs

1. **Item 17 / G6** (section 6). 2. **Lint** (section 0): a lint-owner is needed for `var <n>: Seq[Int]`, `<n> := <prelude application>` and an invariant `sq_in(<n>, lo, hi)` plus a user invariant naming the local (e.g. `sq_len(v_g) == v_i`, as `s60_d_lemmas.vpr:276-282`); I cannot tell without a Part G Viper whether more shapes fail.
3. **Rows' position:** rows at node positions (section 2); say if the owner wants every row of a ghost statement at the statement's first line (a `ReportAt` wrapper with a note would change texts; I advise against).
4. **Part L reuse:** lemma-body locals are ordinary locals of a spec-only `Function` (item 16: "declarations of locals with an initializer ... never assigned again"; pointers allowed): they are **not** `Var::ghost` and get no statement kind here; Part L's flag is on the `Function`.
5. **What the reader refuses (edg-backend):** attribute on a ghost declaration, `throw`, `bool`/enumeration/pointer/array ghost types, `decreases` naming a ghost, a ghost statement as the unbraced body of `if`/`else`/loop, a ghost local in a `for` init or condition, shadowing resolved to the wrong entity (VIR identity is by `Var`, so a reader that maps the name to the wrong entity is the only way to confuse it).

## 9. Self-test plan (invariant 2: each row a must-verify and a must-fail), new file `src/viper/selftest_cases63.inc` (include + one `define_ghost_cases()` call in `selftest.cpp`), cases `ghost_*`

Lowering (verdict from the emitted Viper through Silicon in the harness, as `seqb_*`): int ghost decl and `check` (verifies; `check g == wrong` fails at the check); sequence ghost decl and `check` of its length/element (verifies; fails);
ghost assign (verifies; fails); ghost in a loop assigned and stated by the invariant (verifies); the same with the invariant omitted (the later `check` fails: the havoc); invariant stated wrong (fails at entry; at the back edge); automatic `sq_in` invariant: a prefix sequence `g = cat(g, one(x))` kept by a loop with only `len(g) == i` in the user's invariant (verifies, S60 (d)'s shape),
the same with an element whose `conversion` row fails (fails at the row); `_at` out of range in an initializer (`out-of-bounds` at the statement); a ghost decl in a loop body (re-initialized each iteration, verifies); a ghost assigned in an inner loop (both invariants); the weakened-invariant hook (`weaken_auto_invariant`) fails for a sequence ghost; `DoOnce` body; a predicate loop that keeps a ghost sequence beside its instance (verifies).
Rejections (`check_program`, one case each, expected message): G1 (not directly in a block; in a function without a body), G2 (no initializer; bool; pointer; enumeration; address-taken; owning; declared twice; init type mismatch), G3 (assign to an undeclared ghost; to a ghost of another block), G5 (read in `return`, `if`, loop condition, `Store` value, call argument, `assert`, measure, requires, ensures, case value, under a quantifier), G6, G7 (`AddrOf`, `AssignE`), G8 (`goto` past a ghost declaration; `case` after one in a switch body; one before the first case), G10, an exact-`len` marked outside its positions inside a ghost initializer (existing rule, new site), the one-site rows of section 7 (each generic walker gets a case where the ghost statement is the only occurrence). `ghost_stmt`'s internal-error branch is covered by a hand-built Stmt that skips `check_program`.
Proofs before Commit 5: `vprdiff` against `build/m4.5f3/s3/base/vpr` (no existing program changes), the VIR self-test against `base/selftest` (only `ghost_*` added), `scripts/format.sh --check`.
