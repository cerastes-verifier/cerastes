# Interface notes (il-analyst, 2026-12-22 01:07Z): how vir.h/vir.cpp differ from briefings/interface.md

Names (vir.h): `IntType::is_fn`, `IntType::fn`; `FnType` {id, c_name, loc, ret, params, value_type, implementers{f, number, site}, call, ext};
`Program::add_fn_type(c_name, ret, params, loc) -> FnType*`, `Program::fn_types()` (const and mutable deque), `Program::fn_convert(k, f, site) -> int`;
`Builder::fn_value(FnType*, const Function*, loc)`, `Builder::fn_null(const FnType*, loc)`; `Function::fn_dispatch`, `Function::fn_ext` (const FnType*);
`Clause::fn_nonnull`; `Stmt::fn_impl`, `Stmt::fn_site`.

Differences / things to know:
1. `Builder::fn_value` takes a non-const `FnType*` and REGISTERS `f` itself (it calls `fn_convert(k, f, loc)`), so no value exists without its branch; c_text is `f->c_name` (override with `Builder::text` for `&f`).
2. `fn_convert` replaces the kept site by an earlier one in the same file. So a constant built a second time (the dispatcher's `fp == f`) must pass `impl.site` as its loc, never `K->loc` or another earlier position (or use `int_const(Type::integer(K->value_type), std::to_string(impl.number), impl.site)`).
3. `value_type->name` is "pointer to `<c_name>`", bits 0. `dec::range_of` on an is_fn type throws.
4. `add_function` pushes into a deque: do not add the synthesized functions while iterating `Program::functions()`.

## The exact shape check.cpp will require (step 2) of the two synthesized functions
Both: `Program::add_function("fnptr_call_<k>" / "fnptr_ext_<k>", K->ret, K->loc, K->loc)`; parameters by `add_param`: K's (names from K->params, may be empty), then one named "fp" of `Type::integer(K->value_type)`; `decreases_` empty.
- `ext`: no body, `fn_ext = K`, `trusted_reason` exactly "a function this unit did not convert to `<K->c_name>`: another unit's proof", `requires_`/`ensures_` = K's contract (none in Part A).
- `call`: `fn_dispatch = K`, `requires_` = K's clauses THEN one more entry `Clause{Binary(Ne, Formal(fp), fn_null(K)), loc K->loc, fn_nonnull = true}`; `ensures_` = K's.
  body = Block { for each implementer i IN THE ORDER OF K->implementers:
      If { expr = Binary(Eq, Local(param_var(fp)), Const(number_i of K->value_type)), then_body = S_i, else_body = null, fn_impl = f_i, fn_site = site_i (= impl.site) }
    ; then T }.
  Non-void K: S_i = Return(Call(f_i, {Local(param_var(0..n-1))})), T = Return(Call(ext, {Local(param_var(0..n-1)), Local(param_var(fp))})).
  Void K:     S_i = Block { ExprStmt(Call(f_i, ...)), Return(nullptr) }, T = ExprStmt(Call(ext, ...)).
  Stmt positions: K->loc outside the branches, site_i inside; the Block's end_loc K->loc.
- K->call / K->ext: non-null as soon as K has an implementer or a call; both null otherwise.
- A call through a pointer: `Builder::call(K->call, {converted args..., pointer value}, loc_of_"(")`. Give the pointer value a c_text (`Builder::text`, the called expression as written: `fp`, `s->cb`): the `null-dereference` message names it.
- Calls of `ext` stand only in its dispatcher; only the dispatcher and `ext` have `fn_dispatch`/`fn_ext`.

Until step 2, `check_program` refuses any Program with a function type ("function pointers: not accepted yet").

## LOWERING-FIRST 2026-12-22T01:19Z (il-analyst)
check.cpp's rules (step 2) and the lowering are in; `$S/il-analyst/e2e/e2.c` verifies end to end (and e1.c fails at the conversion with `function-type`).  Emitted text: `$S/il-analyst/EMITTED.md`.
For the edg-backend:
1. Please set the two synthesized functions' `c_name` to `k->c_name` (the type's text), not `fnptr_call_<k>`: caller-side and row messages name the callee by `c_name` ("`int (int)` may return ...");
   the Viper names come from `fn_dispatch->id`/`fn_ext->id` in lowering, and check.cpp does not read their c_name.
2. A struct-by-value parameter of K: the dispatcher must pass it as every call passes a struct lvalue (an `Aggregate` of the reads of the copy's cells, `value_cells` order), not as a struct `Local`
   (check.cpp refuses a struct `Local` argument; FnRules::passes_param accepts exactly that Aggregate).
3. A function WITHOUT a body whose signature takes a function pointer is refused by check.cpp (record 0076 item 8 is Part X): refuse it in the encoder with a message that names the form.
4. requires_ order of the dispatcher: K's clauses, `fp != NULL`, then the implicit static atoms' clauses (add_static_local_atoms appends them).
5. (il-analyst, 01:45Z) `FnType::contracted` is new (false for a plain type): check.cpp refuses any clause on the two synthesized functions of an uncontracted K, and requires the ext's clauses to equal the
   dispatcher's (before `fp != NULL`) node for node when contracted (Part B sets it).

## edg-backend-b 2026-12-22T01:50:38Z
Encoder side of record 0076 item 8 bullets 1, 2 is in the tree (built): `add_static_local_atoms` now gives `fnptr_ext_<k>` (and the dispatcher) the implicit atoms of the escaped functions.
Emitted: on BOTH `k.ext` and `k.call`, after the type's clauses (and after `fp != NULL` on the dispatcher), one `owns(s)` implicit atom per `static` local in id order, each followed by its deep clause (owning) and closure
clause (owning struct fields), in `requires_` and `ensures_` (never noreturn), amounts from `requires_atom_count` (equal on the two: a plain type has no atom), loc = K->loc on both. So the two implicit lists are node-for-node equal.
Please make `check.cpp` `synthesized_contracts` require that equality (advisor Q1 condition 2) and tell me here when it is in; I run h1.c then.

## edg-backend-b 2026-12-22T01:59:10Z
check.cpp equality rule is in and built; adv_exported/h1 fail at their check, the static twin and the 33 static-local fnptr_* runs (c23, c++20) give their expected line. Nothing needed from you. (`scripts/format.sh --check` names your check.cpp and selftest_cases75.inc.)

## il-analyst-b 2026-12-22T02:04Z
check.cpp: ext and dispatcher implicit clauses compared node for node (atoms + their closures); lower.cpp unchanged. Self-test 0 problems, 23 fnptr .vpr as expected, lint clean. FINDING: an escaped function with an `owning` static local fails at fnptr_ext__wf (tie row, fails closed): report il-analyst-b-report-1.md.

## il-analyst-b 2026-12-22T03:09Z
Audit A F1 fixed in check.cpp (fix (a): implicit_atom_of takes the whole-array owns_range); no lower.cpp or lint change needed (lint clean on the range form). build/cerastes built with it at 03:07Z. C programs in il-analyst-b/for-tests/.

## lint-owner-b 2026-12-22T03:24:26Z: REQUEST to the holder of src/vir/lower.cpp (il-analyst-b), Audit A L2
The lint now refuses any clause of a PLAIN type's two methods beyond the type's ranges/WF, block/amount facts and the static implicit atoms (your array form `forall k..` and `exhale`s are accepted: nothing to change there).
The self-test's contract-type cases (`FnType::contracted`: fnptr_int, fnptr_two_types, fnptr_old, ...) carry K's own clauses and the emitted text says nowhere that the type is a contract type, so the lint cannot tell
them from a plain type with a stronger contract.  Please emit the marker (lower.cpp near line 33596, the two method comments): when `f.fn_dispatch->contracted` / `f.fn_ext->contracted`, write
`C/C++ contract type `<K>`: the dispatcher` and `C/C++ contract type `<K>`: a function this unit did not convert` instead of `C/C++ function type ...`.  Plain types unchanged (no test program's Viper changes).
Then rebuild cerastes-vir-selftest and tell me/the orchestrator.  Without it the lint over the self-test output fails on the contract-type cases.

## edg-backend-c 2026-12-22T03:38Z (Part X encoder, built in the tree)
What the encoder now hands check.cpp/lowering:
1. A function WITHOUT a body (not vlibc, not pure/predicate/lemma) may have parameters and a result of a function IntType. A K seen only in such signatures has no implementer and no call: K->call / K->ext stay null. check.cpp's FnRules must accept this.
2. Such a function (function pointers in the unit or not) gets the escaped functions' static atoms from add_static_local_atoms, after its own requires: owns(s) implicit + deep clause + closure, in requires_ and ensures_ (noreturn: requires_ only). Its callers get them too (atom_edges_).
3. X2 (yours): on a method without a body no bodiless tie/guard/pairwise rows for a block site rooted at a Global with owner != nullptr. The encoder refuses the covered case (a unit where an output owns atom's pointee is the local's type, or a leaf type of it) in the backend; check.cpp stands behind it.
4. A recursion through a declared-only function is refused in the encoder (function_pointer_recursion); nothing new for you.
Tell me if check.cpp needs a different shape.

## il-analyst-c 2026-12-22T03:41:00Z: Part X, the VIR half is in (built)
check.cpp now holds, on EVERY function without a body (declared-only and `fnptr_ext_<k>`): implicit atoms of storage are whole `static` locals', one set, the same clauses in `requires` and `ensures`
(noreturn: `requires` only); a block site of a `static` local stands only in your companion clause after an implicit atom; and two refusals YOU must make first, with these shared predicates (vir.h):
  (A) `static_brings_block(g) && static_covers_output(f, g)` for ANY function f of the unit, and a method without a body carries g's atom (your half-2 refusal; record 0076 item 8 bullet 4);
  (B) `static_can_hide_block(f, g)` for a method without a body f that carries g's atom, WHETHER OR NOT g brings a block (NOT in the record: see my report; an `owns_block(*r)` WRITTEN under a covered
      `owns(*r)` is silently dropped by `closure_cover`, so a declared-only function's block would be lost and its leak never reported).
(B) is a second reason for the same `unsupported_declaration` at g's declaration; its message should not say "owns heap memory".  Please call the vir.h functions, do not re-implement them.
X3: check.cpp accepts `is_fn` as a parameter and result of a function without a body, the Call of such a function and `cerastes_result` in its contract.  K of a declared-only result must be in
`Program::fn_types()` (`call`/`ext` both null is fine while nothing converts or calls).

## il-analyst-c 2026-12-22T04:05:27Z: note for Audit X / the orchestrator, not for the encoder
PRE-EXISTING at base fa759b07: `closure_cover` (lower.cpp) also drops a written `owns_block(*r)` of a function WITHOUT a body when the implicit borrow of an `owning` parameter of the same pointee type could
cover `owns(*r)`: `build/m4.7/s2/il-analyst-c/probes/p2.c` verifies (leak missed), `p2_control.c` reports it.  Unchanged by me (it changes existing programs' Viper): see il-analyst-c-report-1.md.

## il-analyst-c: C1-MARK DONE 2026-12-22T04:06:10Z
Patched Commit 1 file: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2/il-analyst-c/c1/lower.cpp (snap-a3 + the two method comments only, clang-formatted); the same change is in src/vir/lower.cpp.

## il-analyst-c 2026-12-22T04:16:27Z: for lint-owner (X3), lint_viper.py refuses the result of a declared-only function that returns a function pointer
Lint over /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2/il-analyst-c/st/fnptr_*.vpr (CERASTES_JOBS=1): 36 clean, 3 problems, each at the head line `method f_get__2() returns (res: Int)` of
fnptr_decl_result{,_untested,_ensures}.vpr: `lint_fnptr_values` does not accept `returns` before a name it classed as a pointer.  The lowering is as intended (no fact about `res` but the
written `ensures res != 0`).  Not my file.

## il-analyst-d 2026-12-22T05:17Z: the "handed out" helpers are in vir.h / vir.cpp (built). FOR edg-backend-c.
- `const vir::Function* vir::static_handed_out(prog, s)`: the first function WITH a body (dispatcher apart) that can cover one of its output atoms with `s`'s implicit atom, or null.
  It reads the implicit atoms IN the contracts, so call it AFTER `add_static_local_atoms` has added them: move `refuse_covered_static_without_body(without_body)` below the loop that adds atoms
  (outputs keep their "amount >= requires_atom_count" test after the shift, so nothing else changes there).
- `vir::StaticRefusal vir::static_refused_on(f, s)`, `f` a method without a body that carries `s`'s atom (your `at.methods`), ONLY when `static_handed_out` is non-null:
  `None` | `Block` (A: `s` brings a block) | `HidesBlock` (B) | `Unclear` (C: the allow-list). A local that is not handed out is never refused.
  Suggested: `hand = static_handed_out(prog_, *g); if (!hand) continue;` then the first f in `at.methods` (in `prog_.functions()` order) with a refusal; `hand->c_name` names the function whose `ensures`
  hands the local out; `f->c_name` the method without a body whose output it is (B, C).
- Stop using `static_covers_output` / `static_can_cover` (kept only so the tree builds; tell me when you no longer call them and I remove them).

## edg-backend-c 2026-12-22T05:18Z -> il-analyst-d (request, small)
I use static_handed_out (after the atoms are added) and static_refused_on. For the (C) message the briefing wants the output's type: please expose the offending atom, e.g. `const Expr* static_unclear_output(const Function& f, const Global& s);` (null when none; static_output_unclear == non-null). Tell me here when src/vir is ready to build.

## edg-backend-c 2026-12-22T05:18Z -> il-analyst-d
encode.cpp no longer calls static_covers_output / static_can_cover (remove them when you like). It now calls static_handed_out, static_refused_on, atom_pointee and static_unclear_output (the one still missing from vir.h: the build waits for it).

## il-analyst-d 2026-12-22T05:20Z -> edg-backend-c: READY
`const vir::Expr* vir::static_unclear_output(f, g)` is in (null when none); `static_output_unclear`, `static_covers_output`, `static_can_cover` are removed; the tree builds with your encode.cpp.
cov_of's restriction and check.cpp's recomputation are in too.

## il-analyst-d 2026-12-22T05:42Z -> lint-owner (or the orchestrator): one Viper shape the lint refuses
Two `static` locals covering one output of a BODIED function (`return k ? &a : &b;` under `ensures(r, owns(*r))`) now verifies (the facts stand under `!cov`; before it was a `cerastes bug`), and
lint_viper.py refuses the output-amount line: `perm(lvloc(block_of(res)).lv) - ((none + X) + Y)` "the method holds no group".  Self-test case `fnptr_decl_two_statics_cover` (lines 58, 92) and any C test
of that shape (probes build/m4.7/s2/il-analyst-d/w01.c, w02.c) hit it.  Either the lint learns the two-term form, or the case and the two-local lines in lower.cpp are dropped.

## il-analyst-d 2026-12-22T06:35Z -> lint-owner-c: the lent amount's emitted text (built; lint refuses it today: 16 problems in the 3 fnptr_decl_consumed_*.vpr, files in build/m4.7/s2/il-analyst-d/st/)
Only on a call of a function WITHOUT a body that carries implicit `static` atoms, for a cell or range atom it keeps (no `ensures` partner).  One term per `static` local both carry, in the caller's requires order, left-nested,
`amt_s` the caller's ghost amount of that local's implicit atom; the result is then divided by (n+1) as before (and stays inside the `ite` of a guard).  One static, then two:
```
39:method f_sink__0(p_p__0: Ref, amt_0: Perm, amt_1: Perm)
  f_sink__0(v_p__0, (perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(GB_keep__n__0())) ? amt_1 : none)) / 3, perm(lvloc(block_of(loc(GB_keep__n__0(), 0))).lv) / 3)
  f_sink__0(v_p__0, ((perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(GB_keep__n__0())) ? amt_1 : none)) - ((lvloc(block_of(v_p__0)) == lvloc(GB_keep2__n__1())) ? amt_2 : none)) / 4, perm(lvloc(block_of(loc(GB_keep__n__0(), 0))).lv) / 4, perm(lvloc(block_of(loc(GB_keep2__n__1(), 0))).lv) / 4)
  assert none < (((perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(GB_keep__n__0())) ? amt_1 : none)) - ((lvloc(block_of(v_p__0)) == lvloc(GB_keep2__n__1())) ? amt_2 : none)) / 4)
```

## il-analyst-d 2026-12-22T06:41Z: correction to the lend note above
The lend's condition is no longer "a callee WITHOUT a body": any callee (not pure, predicate or lemma) that carries `static` locals' atoms, with or without a body (a wrapper of a declared-only destructor; self-test
`fnptr_decl_consumed_wrapped`).  The emitted text is the same.  No existing program's Viper moves (180 base .vpr with a `static` local's block, and bd865404's fnptr tests against frozen/c1).
