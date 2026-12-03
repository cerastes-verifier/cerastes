# edg-backend report 5 (Task 2B: Part B's encoder half), 2026-12-02, 18:35 to 19:10 UTC

## 1. The Builder API my half needs (for il-analyst's B1; the signatures do NOT change)
The encoder builds a pointer update with the eight Builders it already calls for integers; each needs a POINTER ARM, built as record 0065 item 2's value (`ElemAddr`
with a form), as an `Assign`, `AssignE`, `Store` or `StoreE` and nothing else (trap 6). Today they build an ill-typed integer node (trap 2); check_program says
"assignment to 'p' of a int where int* is required" (probed, below). In VIR terms, with `T*` the pointer type, `rhs` an Int (the encoder has already turned a `bool` into an
`int` with `bool_to_int` and refused an enumeration and a non-integer; it passes NO other conversion), `c1` an `int` constant `1`:

| Builder (vir.h) | when | must build |
|---|---|---|
| `compound_assign(const Var* x, BinaryOp op, const Expr* rhs, SrcLoc)` -> Stmt | `x->type.is_ptr()` and `op` is `Add` or `Sub` | `Assign(x, ElemAddr(Local x, rhs, form), loc)`, `form` = `ElemForm::Add` for `Add`, `ElemForm::Sub` for `Sub`; `rhs` is the offset as is (NO usual arithmetic conversion, no checked conversion back: the result type is `T*`); any other `op` is built ill-typed and refused by check_program |
| `inc_dec(const Var* x, bool increment, SrcLoc)` -> Stmt | `x->type.is_ptr()` | `Assign(x, ElemAddr(Local x, c1, increment ? Add : Sub), loc)`, `c1` of type `int` (`prog_.int_type("int", c_int_bits, true)`) |
| `compound_assign_expr(const Var* x, BinaryOp op, const Expr* rhs, SrcLoc)` -> Expr | as `compound_assign` | `AssignE` of the same value; node type `T*`; its value is the NEW pointer |
| `inc_dec_expr(const Var* x, bool increment, bool post, SrcLoc)` -> Expr | `x->type.is_ptr()` | `AssignE` of `ElemAddr(Local x, c1, form)`; `post` false: the new pointer; `post` true: the OLD pointer (`yields_old`, `b` the one shared `Local x` node that the stored value also reads, exactly as the Int form), type `T*` |
| `compound_store(const Expr* addr, BinaryOp op, const Expr* rhs, SrcLoc)` -> Stmt | `addr->type.pointee` is a pointer type `T*`, `op` Add or Sub | `Store(addr, ElemAddr(Deref(addr) /* the Deref SHARES the addr node, so the lowering evaluates addr once (vir.h 708 */, rhs, form), loc)` |
| `inc_dec_store(const Expr* addr, bool increment, SrcLoc)` -> Stmt | same | `Store(addr, ElemAddr(Deref(addr), c1, Add|Sub), loc)` |
| `compound_store_expr(const Expr* addr, BinaryOp op, const Expr* rhs, SrcLoc)` -> Expr | same | `StoreE` of that value; type `T*`; the value is the new pointer |
| `inc_dec_store_expr(const Expr* addr, bool increment, bool post, SrcLoc)` -> Expr | same | `StoreE`; `post`: the old pointer, `yields_old` with `b` the shared `Deref` node, as the Int form |

Also needed from the checker and the lowering (A2/B2/B3; not Builders): check_program accepts an `ElemAddr(Add|Sub)` whose base is a `Local`, a `Deref` of a cell or a `Formal`'s copy as the stored
value of `Assign`, `AssignE`, `Store`, `StoreE` (types: `T*` into `T*`); the Sequencer treats a pointer update like the integer one (the variable or `*p`'s key, the old value of a postfix
form unsequenced with its other uses); the lowering forms the new value after the item-2 rows (null, liveness, bound with one past the end allowed: trap 9: "a pointer the loop assigns stays well formed") and the owner's three
value rows see the stored value (trap 10: an owning local, global or member stepped is `permission`). The spelling of the ElemAddr (`p + 1`, `p - 1`, `p + i`; a Deref base: `s->p + 1`) is the Builder's default (A1). Nothing else of my half
calls a new Builder.

## 2. What I built (encode.cpp only; the pinned clang-format leaves the file unchanged)
Flag: **a separate constant `kPointerUpdates {false}`** (next to the Part A one; Part A can open without Part B, and B's Builders arrive after A4). `pointer_update_position()` = flag, not contract / annotation / forall / pure body / pure function,
`const_depth == 0` (`assignment_value` already refuses an annotation and a folded constant before reaching it).
- `is_encoded_assignment_kind`: `eok_padd_assign`, `eok_psubtract_assign` return `kPointerUpdates` (so closed, they reach `operation()`'s default exactly as today).
- `operation()`: the two kinds go to `assignment_value` when the flag is open (else `break` to the default: "the operation eok_padd_assign").
- `assignment_parts`, increment branch: a pointer target is accepted when the position is open (`pointer_update_target_ok`), else today's "an increment or decrement of a pointer"; `p->increment` as for integers.
- `assignment_parts`, compound branch: before the integer rules, `padd_assign`/`psubtract_assign`: a non-pointer target (`bool += p` in C++, P86 (a)) is `unsupported_expression` ("M8, decision 0065 item 6"); the position; `pointer_update_target_ok`;
  the offset (`bool` -> `int`, an enumeration and a non-integer refused); `p->op` = Add/Sub.
- `pointer_update_target_ok(lhs, parts, at, what)`: (a) the pointee test of Part A (`void *`, function pointer, pointer to array: C23 only reaches it; `(*pp)++` over `void **` is refused); (b) a pointer to structures takes the SAME limits as `p + i`
  (`struct_element_pointee_reason`: a stepped `struct S *` must be one `p[i]` accepts); (c) **under `--strict-init` a marked target** (a `ref_to_uninit` local, global or field) is `uninit_ref_initialized`: the existing rule admits only a null pointer, a marked call's result, `&x` of an `uninit` local or another marked pointer, and
  a stepped pointer is none of them. **The record states the marked rule for parameters only (item 6: "a `ref_to_uninit` or `must_init` parameter that is stepped and then passed on"), so (c) is a fail-closed rejection I chose (a local/global/field), not a rule the record gives: please confirm or lift it.**
- Trap 6 respected: `expression_statement` and `assignment_value` build `b_.assign`, `b_.store`, `b_.compound_assign`, `b_.inc_dec`, the `*_store` forms and the `*_expr` forms only, as for integers (no new statement kind is made by the encoder); the
  stepped marked PARAMETER (its copy local) is therefore an `Assign`/`AssignE` target that `assigned_params` sees.
- Targets of P86 (a), all reached through the unchanged `assign_target` (local, parameter copy, `*pp`, `s->p`, global pointer, element of an array of pointers `a[i]++`, address-taken local): the encoder passes each as `AssignParts.v` (a Var) or `.addr` (a place address); no target-specific code was added.
- Not changed: `assign_target`, `expression_statement`, `assignment_value` bodies; the texts of rejected targets are the existing ones (whole struct, constant expression, etc.).

## 3. Proof
- Mac compile (`-Werror`) and lane `edg` build: ok.
- **Gate closed, snapshot refs/tmp/e2-edg04** (e2-il01's tree with this encode.cpp; lane `edg`, `git status --short` empty, HEAD 33d4a3d47a): `rejections.py ... --base build/m4.5e2/s0/rejected-base.txt -j 4`: 0 changed, 0 removed, the same 16 added entries as before (Commit 1's files), and the whole record is **byte-identical to e2-edg03's** (`cmp`);
  `regen_vpr.py -j 4`: 7643 expected, 7643 written, 0 missing (83 s); `vprdiff.py` against the Step 0 baseline: **7643 identical, 0 differences**.
- Gate open (e2-edg04o: kPointerUpdates true, lane `work`, `rejections.py` against the closed record): **0 changed, 0 removed, 0 added** (rc 0). The staging pins of `p++` and `p += i` (e.g. tests/memory/negative/reject_ptr_step_incdec.c) are still rejected with the same tag and line, now by check_program:
  "assignment to 'q' of a int where int* is required" (trap 2's ill-typed Assign: the encoder reached the old Builders; they change when B1 lands).
- Probes with the gate open (lane `work`, `build/e2-probe-2/`, c23): `p++;`, `int *q = p++;`, `*p++ = 1;`, `p += (e > 0);`, `p -= 1u;` each reach the Builders and stop at that same check_program message (so each is built, with `bool` converted); `s->q += n` is stopped earlier at an unrelated
  `owns_range(s->q, 3)` atom (M4.5e2 Part C/M8); `(*pp)++` over `void **` is refused (its type: `void *` is unsupported at the declaration).

## 4. Gate table (Part B)
| Gate | Closed by | Behind it with the gate open and today's Builders | After B1 + A2/B2/B3 |
|---|---|---|---|
| `p++`, `++p`, `p--`, `--p` on a pointer target (assignment_parts) | `kPointerUpdates` (`pointer_update_position`) | check_program: "assignment to 'p' of a int where int* is required" (the Builders build an int Assign) | flag only |
| `p += i`, `p -= i` | flag via `is_encoded_assignment_kind` and `operation()` | same | flag only |
| as a value (`assignment_value`) | flag; annotation and folded constants refused as before | same | flag only |
| `bool += p` (C++) | not gated: refused by the target's type once `padd_assign` reaches `assignment_parts` (only with the flag) | n/a | n/a |
| marked target under `--strict-init` | flag | n/a | flag only (the rule is mine: see section 2 (c)) |

To open: set `kPointerUpdates {true}` (encode.cpp, "pointer updates in code" block). It needs B1's Builders and A2's `ElemAddr`-valued `Assign` rule, and Part A's flag is independent of it.

## 5. Questions / for the audit
- Marked targets (section 2 (c)): confirm the fail-closed rejection of a stepped `ref_to_uninit` local, global or field under `--strict-init`, or give the rule. Fail closed; not unsound.
- A stepped pointer into an array of structures: `p++` over `struct S *` uses `p + i`'s limits (`struct_element_pointee_reason`); no new rule.
- Audit round B's list for the encoder half: trap 6 (every update kind against `assigned_params` and `settle_strict_init`: only the Builders above), the owner write paths of item 18 (`++`, a compound assignment, through a cell, inside an expression: each is the Assign/Store of
  the Builders; the owner rows are the lowering's), the old value of a postfix form (the Builders' `yields_old`), a cell target (the `*_store` forms), `bool += pointer` (refused by type).
- Not started: Part A5 (Flips P); Task 3 waits for the lowering snapshot.
