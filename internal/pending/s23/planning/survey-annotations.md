# S23 survey: live pointers in annotations

Tree: `7faf9ae71b`. Nothing was built or run, so every predicted verdict is [inferred]. `L` = `W/src/vir/lower.cpp`, `E` = `W/src/backend/encode.cpp`, `C` = `W/src/vir/check.cpp`, `T` = `W/tests/memory`. I used awk beside grep and sed. A few commands redirected to `/dev/null` or `/dev/stdout`; no file was written.

## 1. The existing check

**One helper builds it:** `ptr_use`, L:8759 [read].
```
if (cmode_ != CMode::None) return; // a contract has no heap and no liveness to check (decision 0037 item 7)
if (in_dispatcher()) return;
if (address_or_null(operand)) return;
E live {Gt, live_perm(v.e), no_perm()};   // + global_live_disjunct, argv_live_disjunct
obl(.., implies(v.e != null, live), .., meta("lifetime", .. "uses `p` after the object it points to may have ended"));
```
- **Viper text:** `assert [guard ==>] (p != null) ==> (perm(lvloc(block_of(p)).lv) > none)`. The origin is the operand's line.
- **Who calls it for a comparison:** `binary` at L:22971 (`==`, `!=`) and `ToBool` at L:22201 (truth test, `!p`).
- **The flag is `cmode_`** (enum at L:9637). `None` is code and a `check`; `Method`, `Wf`, `Call` and `Ret` are contracts; `Inv` is an invariant or measure. `annot_` (L:47321) only marks a `check`, a ghost statement and a `do … while (0)` invariant, and changes how an ordering is read. [read]

| Pointer | Result |
|---|---|
| null | passes [read] |
| one past the end | same block, so the same as the object itself [read] |
| into a freed block | fails: `free` took the `lv` cell [read, record 0028 item 3a] |
| address of a local whose scope ended | fails: the scope exit exhales `lv` (L:7288) [read] |
| into a global | passes by the disjunct `lvloc(..) == lvloc(GB_g())` (L:17978) [read] |
| `&x`, NULL, a literal, `&s.m`, `&a[i]` of a named array | skipped (`address_or_null`, L:8737) [read] |

**Two more `lifetime` rows exist in a `check`,** both for memory that is read: a quantifier's elements (L:19818) and the `reads` atoms of an applied `pure` function (`apply_check`, L:45524) [read].

**Separate gates that opening `ptr_use` would not open** [read]:
- `member_addr` has its own test, `cmode_ == CMode::None`, at L:22532.
- `struct_ptr_uses` has its own at L:26779.
- `ptr_order_statement` (L:8909) never calls `ptr_use`.

## 2. Clause kinds and uses

"no" = no liveness condition today. "perm" = implied by a permission. "None/Wf/…" is the mode. All [read] unless marked.

| Where (function) | `==`, `!=`, truth | ordering | `p + i`; `p - q` | plain `p` to a `pure` function or predicate | `cerastes_strlen` | `forall` argument; atoms | `*p`, `p->m`, `p[i]` |
|---|---|---|---|---|---|---|---|
| `requires`, `ensures`, definition: `wf_method` L:46170, Wf | no | no | no (null, bound and one-object rows only) | no (`apply_node` L:45009) | no (`ghost_length` L:22024) | no; atoms give pure facts | perm (framing) |
| `ensures` at a return: `postconditions` L:32636, Ret | no; obligations go to `scratch` and are dropped | no | no | no | no | atoms: perm (`atom_returns` L:30798) | perm |
| callee's `requires` at the call: `call` L:26203-26240, Call | **yes for the parameter itself**, by the argument row L:26127; no for a loaded pointer or a global | same | same | same | same | atoms: perm | perm |
| callee's `ensures`, assumed: `function` L:43700, Method | no | no | no | no | no | perm | perm |
| loop invariant: `loop` L:38896 on, Inv | no | no | no (null and bound lines) | no (`apply_inv` L:45201) | no | no; atoms: perm | perm (framing rows) |
| invariant of `do … while (0)`: `do_once` L:42650, None + `annot_` | **yes** | no | **yes** | no for `p`, yes for `p + i` | no | **yes** for elements read | perm |
| `check`: `stmt` L:29549, None + `annot_` | **yes** | **no** | **yes** | no for `p`; yes for `p + i` and for what the callee's atoms read | no | elements yes, plain argument no; atoms refused | perm |
| `pure` body: `pure_function` L:45620 (Method) and `wf_method` | no, dropped | refused (0088 item 1c) | not checked | no | no | n/a | perm |
| predicate body | value clauses hold integers and sequences only (`clause_operand` L:11249) | refused | n/a | n/a | n/a | n/a | n/a |
| instance; fold and unfold: `instance_node` L:11596, `fold_stmt` L:13270 | n/a | n/a | n/a | no; the `lv` cell stays beside the instance (0069 item 5) | n/a | n/a | n/a |
| ghost statement, lemma body: L:29738, L:43971 | **yes** | no | **yes** | as `check` | no | as `check` | perm |
| lemma call: `ghost_call` L:29715, then `call` | **yes** | no | **yes** | **yes** (L:26127) | no | perm | perm |
| `decreases`: L:39078, L:43786, `wf_method` | no | refused | no | no | n/a | n/a | perm |
| function without a body | as the first row; nobody proves the `ensures` | same | same | same | same | same | perm |
| function type | clauses as above; `ptr_use` is off in the dispatcher (L:8766) [clauses: inferred] | same | same | same | same | same | perm |
| `cerastes_old(..)`: L:22155 | lowers its operand in the current mode; in an invariant only an element under a binder (L:19388) | refused | as the mode | as the mode | n/a | n/a | perm, entry state |

**One place or many** [inferred]. `ptr_use` can hold the condition for `==`, `!=`, truth tests, `p + i` and `p - q`. Five paths need a call of their own: `member_addr`, `ptr_order_statement`, a plain pointer argument of an application (three `apply_*` functions), a plain pointer argument of `forall_expr`, and `StrLen`.

**The row cannot be one text in every mode:**
- **Inv:** `perm` may not stand in an invariant (record 0038: "No invariant or measure clause ever holds `perm`"; lint line 4559) [read]. The pattern to copy is `Framing` (L:3342), asserted at the entry (L:39215) and the back edge (L:39535 for a predicate loop, L:39576 otherwise).
- **Ret:** rows in `postconditions`, where the body still holds its permissions.
- **Wf:** there is no heap, so `perm(..) > none` would fail for every non-null pointer. It needs a condition over the atoms (as read framing does), or a stated argument that the call's argument row covers parameters.

## 3. Orderings

- **In an annotation:** `ptr_order_statement` (L:8909) returns one of two values and emits no row [read]:
  - `one_object && offsets compare`, where the clause states the ordering;
  - `one_complete_object && c_order(..)` under a negation, in a value position and in a `check`.
  `classify_ordering` (L:8996) decides which. The model functions are `block_of`, `offset_of`, `lvloc`, `index_of`, `parent_of`, `len` and `rank`.
- **Null operands:** both tests include `a != null && b != null`, so one null or two nulls make every ordering false and its negation provable [read].
- **Different complete objects:** also false, so `!(p < q)` is proved (`T/ptr_order_member_unrelated.c`) [read].
- **In code:** `ptr_order` (L:8874) emits two `lifetime` rows, then the `pointer-comparison` row "compares `p` and `q` for order, which may not point into one object" [read].
- **Cost of "not both null":** one `obl` in `ptr_order_statement` [inferred]. It holds no `perm`, so it works as an `f__wf` row, an invariant line and a `check` row.
- **A narrower form** [inferred]: a stated positive ordering of two nulls is false in the model, so proving it fails closed. Asking only where `ordering_today_` is false, and in a `check`, closes the gap with fewer refusals. That is less than the letter of 2354 (a).
- **Exactly one null:** today `!(p <= q)` is proved. C++ leaves the answer unspecified; code reports `pointer-comparison`.

## 4. The refusals already built

Function: `forall_site_read` (E:39956), with `opened` set at E:40053. Tag: `unsupported_annotation`. Repeated in `forall_node`, C:9791-9845. [read]

| Refusal | Text (start) | Tests in `T/negative/` (number of `rejected cerastes-unsupported_annotation` lines) | After S23 [inferred] |
|---|---|---|---|
| 2239, argument compares (E:40221) | "…with an argument that compares or converts a pointer (`p != NULL`)" | `forall_reject_pointer_argument_invariant.c` (7), `_do_while.c` (2), `_left_of_or.c` (3), `forall_reject_pointer_bool_left_of_or.cpp` (3) | liftable |
| 2243 (c) and 2350, moved pointer (E:40233) | "…with a pointer argument that is `p + c`, `&p[c]` or an array member reached through a pointer (`p->a`)" | `forall_reject_offset_dead.c` (3, L36 L46 L58), `forall_reject_member_array_dead.c` (3, L37 L54 L63), `forall_reject_offset_positions.c` (9), `forall_reject_offset_spellings.c` (6) | liftable once `member_addr` is covered |
| 2243 (c), length (E:40235) | "…with `cerastes_strlen` in an argument" | `forall_reject_strlen_positions.c` (9); `offset_dead` L58 | liftable once `StrLen` has a row |
| 2235 (c), pointer elements (E:40321) | "a quantifier over pointer elements under `||`…" | `forall_reject_pointer_elements_opened.c` (10), `forall_reject_pointer_reads_opened.c` (4) | only with a new quantified liveness row per element |
| 2239, body uses the argument (E:40335) | "…whose function compares, converts or passes on a pointer argument…" | `forall_reject_pointer_value_ensures_left_of_or.c` (7), `forall_reject_pointer_value_not_left_of_or.c` (2) | contracts only; `forall_loop_body_ok` refuses it elsewhere anyway |

If lifted, `offset_positions`, `offset_spellings` and `strlen_positions` hold right programs by their headers, so their 24 lines would become `verified`. The two `_dead` files would change to `error lifetime`. Built cases in `W/src/viper/selftest_cases120.inc` (from lines 464, 544, 716 and 776) pin the same refusals.

## 5. Blast radius

**How I searched.** Awk over all test and example files (15,533 `.c` and `.cpp` under `W/tests`; 4,154 say `verified`): contracts whose `ensures` compares a pointer parameter with no atom for it, annotations that name a pointer after a freeing call, and invariants that name a pointer the function frees.
- **Complete, up to unusual spellings:** the parameter-in-`ensures` list.
- **Samples:** loaded pointers and invariants. The invariant list was cut off by its output limit.
- **Not searched:** the built self-tests' annotations.

**Main finding:** I found no verified program whose `ensures` compares a parameter that its body frees, and no verified invariant that surely names a dead pointer. The risk is false alarms: pointers that are alive but not shown to be.

| Test (`verified` unless noted) | Why it could change |
|---|---|
| `T/heap_call_results_many.c:10`; `W/tests/vlibc/vlibc_alloc_pick.c:11` | no body, `r == a`, no atom |
| `T/trusted_ptr_cmp_desig_not_ne.c:11`, `trusted_ptr_cmp_null.c:11`, `trusted_ptr_cmp_weak.c:11,14` | same shape |
| `T/trusted_ptr_cmp_order_weak.c:11`, `ptr_order_member_trusted.c:18` | `!(a <= b)`, no atom: **both** new conditions |
| `T/ptr_order_member_lemma.c:14,22` | lemma, `p < q` and `p <= q`, no atom: both conditions |
| `T/cover_read_nobody_cell.c:15`, `cover_read_nobody_two_structs.c:14`, `owning_cover_body_param_caller.c:10`, `owning_cover_mixed_body.c:15` | `p != NULL` written before the implicit atom |
| `T/const_conv_fnptr_return.c:13` | `r == t`; the share of `live(t)` is not given back |
| `T/ptr_spec_result_add.c:38` | `r == p + -1`; `live(p)` is not given back |
| `T/marked_field_auto_site_fill.c:12`, `owning_field_loop_pointer_arg.c:24`, `trusted_ptr_cmp_tie_reads.c:12`, `owning_cover_mixed_nobody.c:16` | `*pp == cerastes_old(*pp)` with no atom behind the loaded pointer |
| `T/ptr_step_owner_alias.c:31` | `owns(*p) && p->q != NULL`, nothing about `p->q` |
| `T/const_obj_local_owning.c:25`, `heap_guard_ternary.c:9`, `heap_guard_inner.c:10`, `ptrptr_move.c:10` | the comparison stands before the atom that shows liveness |
| `T/forall_pointer_elements_positions.c`, `forall_pointer_elements.c` | `b[i] != NULL` in positions accepted today |
| `T/forall_offset_strlen_older.c` | `p + 1` and `cerastes_strlen(s)` in older positions |
| `T/forall_left_of_or_pure.c:18`, `forall_global_contract.c:95` | a `pure` body compares its parameter |
| `T/owning_loop_free_on_last.c:18`, `owning_field_loop_owning_local_free.c:23`, `owning_field_loop_owning_local_free_empty.c:23` | an owner freed in the loop and set to NULL; should pass at the back edge |
| `T/owning_loop_handoff_read.c:18`, `heap_array_loop_owner_handoff_read.c:18`, `owning_loop_alias_becomes_owned.c:18` | `i < 3 \|\| v != NULL`; needs the guard |
| `T/heap_struct_array_member_moved_read.c:30`, `loop_atom_read_back_edge.c:18`, `ptr_step_global_alias_loop.c:31`, `ptr_step_main_alias_loop.c:29` | the loop assigns or steps the compared pointer |

**Error tests that could gain a second error:**

| Test | `expect:` today |
|---|---|
| `T/negative/live_result_nolive.c` | `error lifetime @ L11` |
| `T/negative/heap_pick_live_lost.c` | `error invalid-free @ L32` |
| `W/tests/vlibc/negative/vlibc_alloc_pick_wrong_free.c` | `error invalid-free @ L25` |
| `T/negative/ptr_order_member_trusted_edge_wrong.c` | `error check @ L24` |
| `T/negative/trusted_ptr_cmp_order_weak_distinct.c`, `trusted_ptr_cmp_weak_distinct.c` | `error postcondition @ L18` |
| `T/negative/ptr_order_member_lemma_body_wrong.c` | `error check @ L17` |
| `T/negative/ptr_order_member_lemma_contract_wrong.c` | `error precondition @ L24` |

**Idiom counts** (files, all outcomes): `p == NULL ||` in a `requires`, 857; `p != NULL` in a `requires`, 787; NULL in an `ensures`, 1,585; NULL in an invariant, 606. Verified files with some `X == cerastes_old(X)`, integers included: 196.

**vlibc is present.** `free` says `REQUIRES(__ptr == nullptr || cerastes_owns_block(__ptr))` and has no `ensures`. `realloc` has no contract. `memcpy`, `memset`, `strcpy` and `strncpy` end in `__r == __dest` or `__r == __s` after an atom on it. No contract names a freed pointer. `cerastes.h` holds declarations only [not read in full].

**Tests that pin today's `lifetime` or the gap, on an annotation line, in `T/negative/`:**
- `do_while_pure_read_dangling.c` (L25) and `forall_or_right_check_dangling.c` (L24)
- `forall_opened_null.c` (L20, L28)
- `ptr_spec_check_offset_forall_frame_wrong.c` (L34) and `ptr_spec_check_offset_apply_frame_wrong.c` (L44)
- `const_ptr_init_reassigned_bodyless.c` (L22), `const_ptr_init_moved_wrong.c` (L29), `const_ptr_init_external_read.c` (L20) and `const_ptr_init_reassigned_loop.c` (L25)
- `pred_addr_getter_check_guard_false_alarm.c` (L82)

`T/ptr_order_member_dead.c` (`verified`) and `T/negative/ptr_order_member_dead_wrong.c` (`error lifetime @ L24`, `@ L37`) pin code only. I found no test that pins the gap itself.

## 6. Pages and records that state today's rule

| Place | Sentence |
|---|---|
| `annotations.adoc:1701-1706` | "*Known gap: an annotation can use a pointer whose object has ended, and the program is reported as verified.*" |
| `annotations.adoc:1691-1697` | the `forall` limits of section 4 |
| `memory.adoc:1865-1866` | "An ordering in an annotation does not say that the object still lives: it compares two places, and only code that uses a pointer is checked for that." |
| `memory.adoc:1869-1873` | "*Known gap: an annotation about two null pointers can be proved although it is false in C++.*" |
| `error-messages.adoc:994-996` | says where a use is reported; needs invariants and contracts |
| 0037 item 7 | "a pointer use no liveness check (there is no heap in `f__wf`)" |
| 0037 item 12 | "`==` and `!=` of pointers mean identity in the model …, with no check" |
| `0038…md:145-146` | "a pointer use has no liveness check" |
| 0065 item 7 | "No liveness row (a contract has no heap: 0037 item 7)"; an ordering "draws no row" |
| `0088…md:82` | "With two null pointers `check(!(p <= q))` verifies" |
| `0086…md:111` | the refusals stand "until it is decided" |
| `W/internal/encoding.md:447`, `:477` | "no flag, liveness or pointer-comparison obligations there"; "no liveness or flag obligation" |
| `questions.md`, 2344 | **settled the other way:** a `check` may order two dead members, "(a) Keep" |

**At run time:** `cerastes_run.h` has no liveness test. A comparison of two plain pointers runs as C++'s own operator; its overloads act only when one side is `unknown_` (lines 246-262). `cerastes_old(e)` (line 765) is an unknown, so a tie to an old value is not compared. An atom is only a null test (line 308) [read].

## 7. Silent traps

1. **Dropped obligations.** Method, Call and Ret lower into a `Full scratch` that is thrown away; `pure_full` (L:42850) only checks for effects. A row added there vanishes with no error (`postconditions`, `call`, `function`, `pure_function`, `pf_lines`).
2. **`member_addr`'s own gate** (L:22532), while `address_or_null` says a `MemberAddr` was "checked at the formation". In a contract neither one checks it.
3. **Plain arguments.** `apply_node`, `apply_check`, `apply_inv` and `forall_expr` lower an argument and never call `ptr_use`; so does `StrLen`.
4. **`CERASTES_KEEPS`:** an obligation that reads a permission is an internal error (L:28440), so exit 3. This one is loud.
5. **Guards beside a quantifier.** With a `forall` on the left of `||`, the right side loses its `!left` guard (L:22938), so `forall(..) || q == NULL` would ask too much.
6. **Clause order.** `prior` holds earlier clauses only, so `p == NULL || owns(*p)` asks before the atom is known.
7. **`cold_` under `cerastes_old`:** the row must read the right state.
8. **Encoder-made comparisons:** `not_invalidating` adds `E == cerastes_old(E)` (E:10176), which would report clauses the user never wrote.
9. **Function pointers** are integers here (`IntType::is_fn`), so `ptr_use` never sees them. Decide whether that is wanted.
10. **Walkers with a `default`:** `C:541` (contracts without a body), `C:8740` and `E:39675` (`forall_uses_pointer`), `C:8885` (`mark_forall_positions`). There are 30 switches over expression kinds in `check.cpp` and 23 in `lower.cpp`.

**Lint.** No rule reads the category; the rules read the row's text. `lint_viper.py` would need to learn or confirm:
- the `ARGV_LIVE` rule B (`argv_use_row_problem`, `use_live_forms`, line 35075), which accepts `assert` rows in the entry's body only;
- the read-only and literal rules (`ro_mask_computed_use`, line 31544; line 30817), which also accept `assert` rows only;
- the predicate-loop rule (line 9830), for the run of rows before the `while` and at the back edge;
- `lint_perm_locals` (line 4559), which refuses `perm` in an invariant: keep it;
- `__wf` rows, which may read no heap (line 27672);
- `lint_pointer_order`, for the "not both null" row.

## 8. Size estimate [inferred]

- **Lowering:** about 12 to 15 functions, 250 to 450 lines.
- **Encoder and checker:** 100 to 200 lines, mostly deletions if refusals are lifted.
- **Lint:** 100 to 250 lines.
- **Tests:** 20 to 40 new pairs and some 40 to 60 changed `expect:` lines, if the refusals go.

**Three biggest risks:**
1. **What "live" means in `f__wf`,** above all for the `ensures` of a function without a body and for loaded pointers. A strict reading refuses the tie idiom and many `requires`.
2. **A row that is silently dropped** (traps 1 to 3): the gap would look closed and not be.
3. **Verification cost and false alarms in loops:** two more rows per compared pointer, with global disjuncts, in the slowest part of the suite.

**Decisions the plan needs from the owner:** 2344 against 2235 (b); whether loaded pointers count; whether the null condition covers stated positive orderings.

## Corrections to the background

- **An ordering in a `check` has no liveness condition today.** Only `==`, `!=`, truth tests, `p ± i` and `p - q` do. Question 2344 settled this on purpose, so S23 reverses it.
- **"A loop invariant accepts it" is not true of `do … while (0)`:** its invariant is lowered like a `check` and does report `lifetime`.
- **The liveness check is only in `lower.cpp`,** which lowers VIR to Viper. `encode.cpp` turns EDG's tree into VIR and holds only the refusals.
- **The lint has no rule keyed on `lifetime`;** its rules match row text.
- **Test counts:** 15,533 `.c` and `.cpp` files under `W/tests`; `T/negative` alone has 7,824 entries.
