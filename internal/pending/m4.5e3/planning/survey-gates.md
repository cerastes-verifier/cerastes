# M4.5e3 encoder and checker survey (main `c29229d6fd`)

By reading only; nothing was built or run. `E` = `src/backend/encode.cpp`, `C` = `src/vir/check.cpp`, `V` = `src/vir/vir.{h,cpp}`, `L` = `src/vir/lower.cpp` (read only where it backs a claim). One slip: an early command contained `cd /`. The harness resets the directory per call, and nothing was read outside the repo or under `.claude/worktrees/`.

**Headlines**
1. Every old site survives under its old name. `subscript_address` was split (`element_base` is new).
2. Seven functions compute a class key in E and C, not five. With L's three that is ten, not eight.
3. Trap 8 is still true and wider: neither guard sees a marked parameter behind `p + 1`, already today.
4. Trap 2 is worse than written: the `index` field of a `MemberAddr` is a member number, so `p->a` would take the ghost of formal *k*, not formal 0.
5. New hazards for F2/F3: `pure` contracts (their quantifiers are not examined), `const` arrays, and record 0065's "argument at an offset" rules, which misread the decay `ElemAddr(MemberAddr, 0)`.
6. A heap array of structures has no plain `p[e].x` loop-invariant read today, so F1b has nothing to stand on there.

## 1. Site table

**Encoder**

| Old name | Today | What it does; does the old description hold |
|---|---|---|
| `read_forall_function` | E 27386-27539, leaf test 27495-27504 | Strips all pointers; leaf must be `bool` or integer. Holds. |
| `contract_element_address` | E 1967-2159; struct + `ForallArg` 2131-2148 | Holds. New: `form`, `strict_what`, `as_value` parameters (0065). Index and marker work moved to `contract_element_finish` E 2262-2329. |
| `subscript_address` | E 2808-2948 | Base classification moved to `element_base` E 2589-2804 (struct gate 2779-2787). Range test stays at 2862-2880. |
| `struct_range_carried` | E 2517-2546 | Needs a `Local` that is a parameter copy; a `ForallArg` gives false, hence a misleading text. Holds. |
| `contract_struct_element_base_ok` | E 24052-24080, used 24153 | Accepts a `Formal`, `GlobalAddr` or member chain; not `ForallArg`. Holds. |
| `forall_body_ok` | E 27543-27582 | Whitelist without `MemberAddr`. Holds. |
| `forall_loop_body_ok` | E 27613-27672 | An `ElemAddr` not directly under a `Deref` is "used as a value". Holds. |
| `reject_named_array_in_contract` | E 1664-1690; callers 16336, 27952 | Members refused in **every** position, globals only in contracts. Holds. |
| `application` | E 16136-16685 | Named arrays 16340-16398; root test 16639-16660. The dead code is now 16349-16355 (behind the return at 16149). |
| `forall_base_ok` / `forall_deref_ok` | E 27086-27118 / 27120-27136 | Now test `argument_root(a)`. Contract: `Formal` only. |
| `forall_site` | E 27790-27796, body in `forall_site_read` 27797-28140 | Split in two. |
| `forall_classes_in` | E 27226-27249 | Key (arg, c). Holds. |
| `forall_multi_class_why` | E 27252-27316 | Holds. |
| `forall_class_order` | E 27675-27702 | Holds. |
| `forall_later_class_arithmetic` | E 27725-27770 | Now excepts `forall_widened_read`. |
| `reject_marked_read` | E 8495-8533 | Resolves a `ForallArg` to its argument, then needs a bare `Formal` (8499-8508). |
| `pure_function_rules` | E 15228-15356, leaf test 15320-15331 | New exception: a structure pointer that is an instance's argument (a getter). Text already says M8. |

**Checker**

| Old name | Today | Note |
|---|---|---|
| `marked_reads` | C 7513-7563, quantifier branch 7529-7540 | Peels one `ElemAddr` only. Holds. |
| `array_of_named` / `forall_loop_base` | C 8095-8110 / 8113-8124 | `AddrOf` and `GlobalAddr` arrays; no member. |
| `forall_shape` | C 8167-8272 | Now also carries the offset-argument rules 8179-8186, 8210-8215. |
| `forall_classes_in` / `forall_first_class` | C 8274-8297 / 8301-8326 | Hold. |
| body whitelist | C 9754-9780 | Hold. |
| `Deref` rule | C 10148-10156 | Hold. |
| `MemberAddr` contract root | C 10628-10642 | Hold. |
| `contract_struct_element` | C 11279-11292 | `Formal`, global or member base only. |
| `apply` | C 13830-14070 | Longer: offsets 13962-13983, quantified-callee rule 14056-14069. |
| texts at old 1433, 6135 | C 6357, C 14636 | See part 5. |

**New sites the old list lacks**
- `element_base` E 2589; `argument_root` E 27027; `argument_form_node` E 26983; `offset_argument_form` E 27005; `offset_argument_ok` E 27035-27080 (its text already sends "a member" to M8).
- `forall_widened_read` E 27707-27720 and C 8330-8343 (0075, `char`/`short` promotion): matches the same key pattern.
- `old_element_in_quantifier` E 26693-26759 and `old_in_invariant` C 12490-12535: exactly `a[k]`. `cerastes_old(p[i].x)` in an invariant stays rejected (text E 26701).
- C: `forall_arg_root` 8126; `read_not_indexed_by_bound` 8135; `forall_node` argument rules 8462-8511; `array_decay_of` 8088 with the `ForallArg` type rule 10769-10774; `ElemAddr` contract rules 10800-10812 and 10848-10863; struct-element rules 10975-10990; `loop_struct_elem_ok_` 10214-10221 with `holds_struct_range_on` 12536.
- `const` arrays: E 27965-27972 and 16356-16363 (non-contract only); C backstop 13093, 13176.
- `quantified_callee_offset` V.cpp 4640; `collect_quantified_formals` V.cpp 4590.
- Function pointers: C 2152-2198 (`in_forall_`). A structure leaf of function type should pass `value_rule` (Deref case 2227); not confirmed by a run.
- Sequences are refused under a binder: E 34543. Kept-walk clauses: not surveyed.
- `loaded_read` E 15865 and `value_reads_memory` E 15747: both skip `Forall` nodes (part 8).

## 2. Gate chain per form

Body rejections are reported at the quantifier's line (E 5918-5921). Tags: FF = `forall_function`, UA = `unsupported_annotation`, UE = `unsupported_expression`, PF = `pure_function`.

**First gate for (a) to (e): E 27502-27503, FF:** "a parameter is not a `bool`, an integer, an enumeration or a pointer to one of those or to a pointer (a pointer to a structure: M4.5e1e2 (continuation), Part F, decision 0064 item 14)".

- **(a) Contract, `p[i].x`.** Behind it, in order:
  1. E 2136-2141 UA "an element of a pointer to a structure in the function of a quantifier (… Part F …)".
  2. E 2143, `struct_element_pointee_reason` (stays).
  3. E 24153-24158 UA "a member of an element of anything but a pointer parameter to verified structures…".
  4. E 27561-27565 UE "this expression in the function of a quantifier…".
  5. C 9775; C 10148; the root test C 10276; C 10635; C 10858 passes; C 10975; C 8517 (no class found).
- **(b) `check` or invariant.** Behind it:
  1. E 2781-2787 UE (same wording as E 2140).
  2. E 2788 (stays).
  3. Invariant only: E 2870-2877 UE "a member of an element of a pointer (`p[e].x`) in a loop invariant … that is not a parameter with an `owns_range`…".
  4. E 27561.
  5. E 27649-27652 UA "…the address of an element used as a value".
  6. C 9775, C 10148, C 8173 and 8187, C 8517; invariant also C 10984.
- **(c) Two leaves.** Same chain. If only the whitelists are lifted, no walker counts a member read. The encoder's multi-class limits (E 28109-28131) are then skipped, and `p[i].x + p[i].y` reaches the checker. With the key widened but no path, `x` and `y` are one class.
- **(d) `v[i].t.x`.** Same chain; `contract_struct_element` already follows nested members.
- **(e) Local `struct P v[4]`.** Same first gate. The argument itself is already accepted (E 27956-28002, `AddrOf`). E 2870 would then reject the invariant, because the base is a `ForallArg` and `named_local` is false.
- **(f) `p->a` or `s.a`, any position.** First: E 1669-1672 UA "an argument of a quantifier of the array member `p->a` (a member as the argument of a quantifier or a `pure` function: M4.5e1e2, decision 0063 item 1)".
  - Behind, contract: E 3414-3417 UE (`member_array_decay`), E 27114 UA, C 10807 and 10850, C 8222-8228.
  - Behind, code: the argument builds as `ElemAddr(MemberAddr, 0)`; then E 27115 UA, C 8222-8226.
- **(g) Global array in a contract.** `int`: first E 1685-1688 UA "…of the global array `g` in a contract (only a `check` or a loop invariant takes a named global array: M4.5e1e2…)". Behind: E 3352-3355 UE, E 27114, and in C 9795 (type), 8209. Structures: the FF gate first, then the same.
- **(h) `sum(p->a, 4)`, `sum(s.a, 4)`, `sum(g, 4)`.** First: E 16336, the same two texts with "an argument of \"sum\"". It fires whether or not the callee reads through the parameter. Behind: E 3414 or 3352; E 16646-16652 UA "…that is none of: a bare pointer parameter…"; C 14037-14045. With a quantified clause in the callee, also C 14058 if the argument is an `ElemAddr`.
- **(i) Declined forms**
  - `m[i][j]`, row-pointer parameter: FF 27503, whose text wrongly talks about structures. Global matrix named in the body: E 2076 UA or 2725 UE, both M8.
  - Row `m[1]` as argument: contract E 3450-3454 UE (M8); code E 27115 UA, whose text does not name rows.
  - `p->v` (structures): FF 27503, then E 1669.
  - Scalar global in the body: E 19191-19196 UE, no session named. Global array: E 2013 UA or 2626 UE. `gs.x`: E 27561. `gs.a[i]`: E 2033 or 2690.
  - `p->q`: E 28036-28041 UA "an argument of a quantifier that reads memory … M8".
  - `p->q->a`: E 1669 today. Once lifted, code falls to E 28036; a contract falls to E 3414.
- **(j) Heap array of structures.** `check`: as (b). Invariant: E 2870 and C 10214-10218 accept only a parameter copy with a range atom, so even the plain `p[e].x` is refused for `struct P *p = malloc(...)`. The scalar form is accepted (`tests/memory/heap_array_fill_read.c` L24).
- **(k) `pure` function over `struct P *`.** First: E 15327-15330 PF "…(a structure by value, or a pointer to one that is no instance's argument: M8)". Backstop for ranges: C 6353-6357. Accepted today: only a parameter that is the argument of a predicate instance in the function's own `requires` (0069 item 8), reading `p->m` in `cerastes_unfolding`. `p[i].x` there would be refused by `loaded_read` (E 15873-15883, 15624); by reading, not run.

## 3. Trap 8

**Still true.** C 7531 reduces `Deref(MemberAddr(ElemAddr(ForallArg)))` to a `MemberAddr`, so nothing is recorded. The encoder catches the read at the element step (E 2310-2318). Its member-level calls (E 34076, 26599) pass an `ElemAddr` root and do nothing.

**Wider than recorded**
- `cerastes_forall(f, p + 1, n - 1)` with `p` marked: both guards need a bare `Formal` argument (E 8504, C 7535), so neither fires **today**.
- `p->a` with `p` marked (F2) would escape the same way.
- L 16647-16651 still refuses to frame a pre-state read by a marked site. The expected result is a `permission` error, not a proof. Not confirmed by a run.

## 4. Every walker of the read class

All match exactly `Deref(ElemAddr(ForallArg, i±c))`.

| Role | Encoder | Checker | Lowering |
|---|---|---|---|
| Computes the key | `forall_classes_in` 27226, `forall_class_order` 27675 | `forall_shape` 8199-8247, `forall_classes_in` 8274, `forall_first_class` 8301 | `fq_base_formals` 15562, `fq_collect` 15658, `fq_binder_class` 15701 |
| Matches the pattern, no key | `forall_widened_read` 27707 | `forall_widened_read` 8330 | – |
| Compares keys | `forall_multi_class_why` 27252, `forall_later_class_arithmetic` 27725, site 28109-28125 | `forall_multi_class` 8346 (`other_class` 8360) | `fq_collect` 15678-15681 |
| Mirrors the shape | `forall_loop_body_ok` 27622-27652, `old_element_in_quantifier` 26751, `forall_body_ok` 27543 | `marked_reads` 7529, `Deref` rule 10148, `old_in_invariant` 12494, `read_not_indexed_by_bound` 8135 | – |

- The old five are E `forall_classes_in`, E `forall_class_order` and the three C key functions. The two `forall_widened_read` are new. If they miss the path, `p[i].x <= p[i].y` with a `short y` is refused in loops and checks.
- The encoder's `read_classes` counter (E 2306, 2909) looks at the index only and already counts member reads. It therefore hides an empty class set.

## 5. Stale texts

| Line | Really guards | Disposition |
|---|---|---|
| E 1672 | all array-member arguments, both constructs | Lift for scalars; M8 for `p->v`, `p->q->a` and the open cases of part 8 |
| E 1688 | global array argument in a contract | Lift (F3) |
| E 2140 / E 2785 | element of a structure pointer under a binder | Lift, F1a / F1b |
| E 27503 | structure pointer; also `double`, a row pointer, `struct P **` | Lift the first; re-point the rest to M8 |
| E 27115 | code: member, row, conditional | Drop "M4.5e3"; rows and loaded pointers M8 |
| E 27114 | contract: result, conditional; says "a global: M8" | Reword for F3 |
| E 2017, 2630, 3384 | global array named in the body | M8 |
| E 16353 | nothing (dead code) | Delete |
| E 2037, 2694, 3431, 3514 | array member named in the body, also `p[i].a[j]` | M8 |
| E 24157 | "Part D, Part E" base text | Reword |
| C 6357, C 14636, comment C 12455 | `pure` over structures, or over a row | M8 |
| C 10154 | members and globals under a binder | Lift members; globals M8 |
| C 8226, 8227, 14044 | text calls globals and members M8 | Reword; 8226 already contradicts the accepted global case |

- Self-tests pinning these texts: `selftest_cases37.inc:916`, `selftest_cases43.inc:5974` and `:6000`.
- `forall(f, g, 4)` prints as `forall(f, ..., 4)`, because `count_text` has no case for `GlobalAddr`, `MemberAddr` or `ElemAddr` (E 25098, 1880, 28135). F2 and F3 will show this in messages.

## 6. VIR types

- `Forall`: body `a`, `args`, `bound_id`, `bound_type`, `forall_name` (V.h 636, 753-757). `ForallArg`: `bound_id`, `arg_index`, the parameter's type (V.h 644, 760). `ElemAddr`: `a`, `b`, `elem_form`. `MemberAddr`: `a`, `index` = member number. `GlobalAddr`: `global`. `Apply`: `callee`, `args`.
- **No new field is needed.** The member path is the `MemberAddr` chain between the `Deref` and the `ElemAddr`. An argument may already be any expression.
- **One representation choice matters.** Named arrays are passed collapsed (`AddrOf` or `GlobalAddr`, type pointer-to-array; `array_decay_of` C 8088). `member_array_decay` builds `ElemAddr(MemberAddr, 0)` (E 3441), which 0065's rules read as "an argument at an offset":
  - an unindexed read is refused (C 8211), and so is use as a value (C 8179);
  - any callee with a quantified clause is refused (C 14058).
  
  The collapsed form avoids this but needs `array_of_named`, C 8492, 9795, 10770, 13955 and 13988 widened. Three of those are limited to loops and checks today.
- `Expr::index` is overloaded: L 16799 reads `roots[...]->index`. For a `MemberAddr` that is the member number, for a `GlobalAddr` 0.

## 7. Size

The old table has one row for all of F: `src/` 1,550-2,600, lint 500-900, with no split. My estimates, without self-tests:

| Slice | `src/backend` | `check.cpp` |
|---|---|---|
| F1a | 100-170 | 90-150 |
| F1b | 40-70 | 40-70 |
| F2 | 90-165 | 55-100 |
| F3 | 20-45 | 25-50 |
| Sum | 250-450 | 210-370 |

- **Larger than on 2026-12-01:** two more walkers, the offset forms, `apply`'s new rules, `const` arrays, more texts. The files themselves went from 30,679 to 53,125 lines (E) and from 7,305 to 15,810 (C).
- **Smaller:** the generated-cast peel already exists for both constructs (E 27905, 16279). The argument-root notion exists in E, C and L. Contract reads of `p[e].x`, `g[e].x` and `p->v[e].x` are built.
- F1b grows if it must also create the loop reads of (j).

## 8. Contradictions and risks

1. **Class key.** Item 14 says (argument, member steps); "Before Part F" says (argument, offset, path). The second is right. The argument's own offset (0065 item 10) is a third part, already in L (`ac`, L 15687).
2. **Unsound if gates are lifted first.** Traps 1 and 2 stand as written: one ghost per (formal, state) at L 15475, 15815 and 16799-16801, with the member-number twist of part 6.
3. **`pure` contracts are an open door.** `cx_.contract` is also true in a `pure` body and contract. `loaded_read` and `value_reads_memory` skip `Forall`, assuming its arguments are formals. After F3, `requires(cerastes_forall(f, g, 4))` or `sum(g, 4)` inside a `pure` function would pass those tests. F3 must exclude `pure` functions explicitly, in E and in C 14032.
4. **`const` arrays.** Only the non-contract paths refuse them in E. Lifting E 1685 leaves C 13093 alone, which should reject them as a tool error rather than a C-line diagnostic.
5. **Unindexed member reads** (`p->x`, `p[0].x`, `p[r].x` under a binder) are not mentioned in item 14. In a contract, whitelisting `MemberAddr` without a base test lets `p->x` through the encoder.
6. **Element types.** The old plan says "structure of scalar leaves"; item 14 does not. `struct_element_pointee_reason` also admits an element with a direct array member of scalars.
7. **Arguments item 14 leaves open:** `gs.a` in a contract, `r->a` of the result, by-value `s.a` in a contract, `v[1].a`, and `p->a + 1` (M8 by 0065's text at E 27060). `array_member_of_decay` accepts the node shape of the first four, so each needs an explicit answer.
8. **Stale homes.** Item 14 and "Before Part F" name M4.5e2 and M4.5f1 for the rejected forms. The code and `m8.md` say M8. A `pure` function that reads a structure is M8 except as a getter.
9. **"Marked rule."** The rejection itself is 0061 item **4**, last bullet; item 7 holds the framing half.
10. **Not confirmed:** whether C folds the decay of `gs.a` to an address constant in an annotation. If it does, `array_member_of_decay` (E 1792) misses it.
11. **`plan.md` 217-218 still lists M4.5e3 as moved to M8**; there is no live row for it.
