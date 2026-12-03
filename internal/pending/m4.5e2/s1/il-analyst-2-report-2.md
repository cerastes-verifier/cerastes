# il-analyst-2, report 2 (A2, the consumer audit, A3, A4)

"ran" = ran; "read" = read. Lane `il` (4 jobs), 17:50 to 18:50 UTC, outside the window. Working tree for my paths == refs/tmp/e2-il07.

## 1. Snapshot table (five conditions each)
(a) Mac build through the lock + clang-format `--dry-run -Werror` on my files (format.sh does not list the untracked selftest_cases40.inc, so I ran the pinned binary on it directly); (b) VIR self-test, 0 problems, counts; (c) new lowering cases through `run_tests.py --expect-passed n` in lane il over a directory holding exactly them; (d) every older output byte-identical to `~/cerastes-e1e2/base/build/e2-base/vir` (`diff -rq base-vir <out>`, "Only in" new files aside: empty each time); (e) one mutation, a named new case fails.

| ref | content | (b) lowering / rejection | (c) | (d) | (e) |
|---|---|---|---|---|---|
| e2-il01 | A1: ElemForm, PtrDiff, Builders, spellings; refused everywhere; internal error in lowering | 3644 / 594 | 0 lowering cases (reject cases in-process) | empty | `Sub` spelled `+`: 2 cases FAIL |
| e2-il02 | A0: trap 1 guard in `binary()`, trap 2 pointer arm of `compound_value` loud, check refuses pointer arithmetic as a Binary | 3644 / 607 | 0 lowering | empty | guard disabled: self-test SEGFAULT (exit 139) |
| e2-il03 | A2: forms, PtrDiff, pointer ordering accepted in code only; type rules; Sequencer `elem_key` keeps no key for `Sub` | 3644 / 625 | 0 lowering | empty | `pointer_arithmetic_position` also true for Annot: 5 cases FAIL |
| e2-il04 | A2b audit (below); A3 hunks held back by a temporary guard in `elem_addr` (code-mode internal error) | 3644 / 629 | 0 lowering | empty | `deref` backstop disabled: `e2a_a2b_read_through_sum_reaches_lowering` FAILS with **zero** internal errors, i.e. lowering silently read the `Sub` element: the backstop is load-bearing |
| e2-il05 | A3: `elem_addr` lowers the forms | 3661 / 630 | **17 passed, 0 failed** (33 s total, load 15) | empty (34 new files only) | `Sub` offset built as `Add`: 5 of the 17 FAIL (walk, struct, deref_add_named, sub_named_before, sub_param_before) |
| e2-il06 | A4 first try | 3674 / 627 | 11 of 13: my two `*_dead_fail` expectations were wrong (below) | empty | not run on this one |
| e2-il07 | A4: `ptr_diff`, `ptr_order`, `one_object` | 3674 / 627 | **13 passed, 0 failed** (44 s total, load about 15 from other tenants) | empty (vs base and vs e2-il05 for every older file) | one-object conjunct `block_of(a) == block_of(b)` replaced by `true`: `diff_two_arrays_fail` and `order_two_arrays_fail` FAIL ("expected errors, but the program verified") |

Counts: the base is 3644 / 586; now 3674 lowering (+30, all `e2a_a3_*` 17 and `e2a_a4_*` 13) and 627 rejection (+41). Per-test times were not taken one by one (the harness prints the total); none of the 30 comes near 60 s (the whole directory of 17 took 33 s).
The e2-il06 correction: `e2a_a4_diff_dead_fail` and `order_dead_fail` first expected two `lifetime` errors (one per operand). Silicon reports one: p and q name one block, and the failed row of p is assumed, so q's holds. I changed my own new expectations to the first operand only (these are new cases, never committed; no existing `expect:` was touched). The lifetime rows sit at the OPERAND's position (`ptr_use`'s `operand.loc`, as for `==`), not the difference's.

## 2. Sites changed (by function name)
vir.h: `enum class ElemForm`, `Expr::elem_form`, `Expr::Kind::PtrDiff`, `Builder::elem_addr` (form argument), `Builder::ptr_diff`.
vir.cpp: `member_place` (member of a form element: `(p + i)->m`), new `elem_index_text`, `elem_root` (factored out of `elem_place`, same text for a subscript), `elem_place` (`*(p + i)`), new `elem_arith_text`, `Builder::elem_addr`, new `Builder::ptr_diff`, `Builder::compound_value` and `Builder::compound_assign` (trap 2), `row_base` (stops at a `Sub` element).
check.cpp: `Checker::expr` ElemAddr case (form only in code; a `Sub` whose result is a row refused; the rest of the case unchanged, so a `void *`, function-pointer or pointer-to-array base is refused by the existing `accepted_pointer` rules), new PtrDiff case, new `pointer_arithmetic_position`, new `pointer_pair_rules`, `binary` (pointer operand of arithmetic refused by name; pointer ordering rules), `elem_key` (no key for `Sub`), Sequencer `expr` (PtrDiff reads both operands, unsequenced).
lower.cpp: `binary` (trap 1 guard; pointer ordering dispatch), `lower_node` (PtrDiff), `elem_addr` (offset sign, messages `adds to` / `subtracts from` / `forms p + i beyond one past the end`, annotation guard), new `ptr_diff`, `ptr_order`, `one_object`, new `arith_form_chain` + a backstop at the top of `deref`, `lb_chain` (honours the `Sub` sign), `copy_relation`'s chain lambda (stops at a `Sub` element).
selftest.cpp: one `#include` and one call. selftest_cases40.inc: new, 914 lines, groups `e2a_form_`, `e2a_address_`, `e2a_difference_`, `e2a_audit_`, `e2a_trap_` (71 cases).

## 3. The audit of every consumer of an ElemAddr's index (the orchestrator's message; sub-step A2b, snapshot e2-il04, before A3 lifted the internal error)
Method: listed every `Kind::ElemAddr` mention in src/vir (lower.cpp 45, check.cpp 48, vir.cpp 9; src/viper has none) with its enclosing function, read each, plus the users of `RowBase::indexes`. Principle: `Add` is `Subscript` with another spelling; `Sub` is the only form whose offset is minus its index. A reader reached from CODE must honour `Sub` or keep no key; a reader of an ANNOTATION is unreachable (check_program refuses every form in Annot, Requires, Ensures, pure bodies, initializers) and has the `deref` backstop.
| consumer (function) | reads `->b`? | what it does with Add / Sub | case |
|---|---|---|---|
| `elem_addr` (lower) | yes | honours: `offset_of - i` for Sub (a slot of a member array or row: `0 - i`); Add as Subscript | e2a_a3_* (17) |
| `Builder::deref`, `place_text`, `elem_place`, `member_place` (vir) | the index text | spelled as written: `*(p + i)`, `(p + i)->m` | e2a_a1_* / e2a_a3_* messages |
| `elem_key` (check, the Sequencer's key) | yes (constant or local) | Add: same key as the subscript (same slot); **Sub: no key** (lowering's path-precise row decides, as for a pointer base) | `e2a_a3_seq_add_same_element_refused` (Add: unsequenced), `e2a_a3_seq_sub_same_element_fail` + `_other_element_ok` (Sub: check accepts, the lowering row reports); not mutated |
| `object_of`, `struct_store_leaves` (check) | through `elem_key` | as `elem_key` | none of their own |
| `copy_relation` chain (lower; array-member copies) | yes (constant steps) | Add as Subscript; **Sub: the chain ends at the node, root is no named object, so `Maybe`** (the guarded copy) | NO CASE: it needs a structure with an array member copied through a `Sub` element; not built |
| `lb_chain` (lower; derived-place base in a loop) | yes | **now honours Sub** (was `+` always) | NO CASE reaches it: the bases are contract expressions (annotation), which check refuses |
| `RowBase`/`row_base` and its readers (`inv_elem`, contract row reads, `same_member_chain`, check Deref 4163-4173) | `indexes[n]->b` | **a chain stops at a Sub element** (loud: no row), check refuses a `Sub` whose result is a row; Add rows as Subscript; all readers are annotation | `e2a_a2b_row_difference_refused` |
| contract/loop/quantifier element readers (`contract_read`, `inv_deref`, `fq_*`, `elem_key(f, addr)`, `same_elem_base`, `marked_reads`, `forall_*`) | yes | unreachable (annotation); backstop `arith_form_chain` at the top of `deref` | refusals e2a_a2_*/e2a_a2b_* (rc), Raw `e2a_a2b_read_through_sum_reaches_lowering` and the `deref` mutation above |
| atoms with an ElemAddr operand (`owns(*(p + 1))`, `owns_range(p - 1, n)`), `ensures`, invariants, `check`, measures | operand | refused by check (the node itself) | `e2a_a2b_atom_on_sum_refused`, `_range_atom_at_difference_`, `_ensures_`, `e2a_a2_add_in_invariant_`, `_sub_in_check_`, `_add_in_requires_` |
| `elem_array_var`, `elem_array_global`, `named_local_elem`, `named_local_row`, `member_array_elem`, `array_global_of`, `address_or_null`, `escapes_in_expr`, `expr_touches`, `place_through_index`, `elem_below`, `pointer_node`, `closed_expr`, `store`/`cell_write`/`struct_store` place registration, `member_addr` | no (base only, or the node's presence) | the same for any form | covered by the A3 cases (a store through `*(a + 1)`, a member of `p + 1` is encoder's) |
| `place_root`, `atom_place`, `same_pure_expr` (vir) | no | ElemAddr is not a place step; `same_pure_expr` never equates an ElemAddr | none needed |
| call arguments `f(p - 1)`, return values | the value | lowered through `elem_addr`, so honoured | NO CASE with a form as a call argument or return value (the decl cases lower the same node) |
Not found: any rebuild of an ElemAddr through `Builder::elem_addr` inside src/vir or src/viper (grep: the only callers are the encoder's). The encoder's `stable()` site was edg-backend's and is fixed.

## 4. Decisions I took that the record does not state (all fail closed or wording; please confirm)
1. A row pointer (`int (*m)[3]` operand) is refused as an operand of `p - q` and of an ordering (record item 2 only speaks of `m + i`); `m + i` over a matrix or a row parameter is accepted as a row address, `m - i` of a row is refused.
2. Null-row wording of `Sub`: "subtracts from `p`, which may be null" (the record gives only the `Add` wording).
3. An ordering or a difference with the null CONSTANT as an operand is refused by check_program (a variable holding null is accepted and fails the one-object row, with cases).
4. The annotation refusals say "in an annotation is not accepted yet (record 0065 item 7: Part C)".
5. Both modes require `p != null` for `p + i` (the lowering has no C++ conditional `null + 0`); not built, as told.
6. The PtrDiff result must be a signed non-enumeration integer type (a hand-built `signed char` result is how the overflow twin works).

## 5. Sites I looked at and left, and notes for the other agents
- VIR cannot tell `&a + 1` from `a + 1` (both an ElemAddr over `AddrOf(a)`); that rejection stays the encoder's.
- `i + p` is only a spelling: the Builder writes `p + i`; edg-backend sets `Builder::text` (it does). encode.cpp ~21603 re-spells an ElemAddr with constant index `"0"` over an array to the array's name when `!user_spelling`: it must not touch a form node (`a + 0`).
- lint-owner: new Viper text is the S51 (a) shapes exactly (checked line by line for `e2a_a4_diff_two_arrays_fail.vpr` lines 68-72 against `s51_a_diff.vpr`, and for the `Sub` rows against `s51_a_add_sub.vpr`); the self-test outputs of e2-il05/07 are `build/e2il/a3`, `a4` in lane il.
- A5 (Flips P: the message of `deref`'s, `store`'s and `cell_write`'s permission row) is not started, as told. The orchestrator's later message about Part B1 (the eight Builders' pointer arm, check acceptance of an ElemAddr-valued Assign/AssignE/Store/StoreE, trap 9 and 10) is read and NOT started.
- Lane il: source == e2-il07 and clean; its build holds the last mutant and is rebuilt by the next ship+build. Nothing else on the box is mine; `build/m4.5e2/il2` on the Mac is scratch.
- Tokens: not known to me.
