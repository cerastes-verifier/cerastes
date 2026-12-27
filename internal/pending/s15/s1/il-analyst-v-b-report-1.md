# il-analyst-v-b report 1 (S15 session 1): T-C over the encoder, the site map of Part C, item 3's objects

## Outcome
- Item 3 "sound only if": **no `const` object kind with neither a gate nor a place below `write` found** (140 probes, frozen base 25b1b3e113, no Silicon). [R]
- **FIRST for the orchestrator: item 3 changes `expect:` lines of 5 pins that are NOT in the plan's §2 flip lists** (owner question before Commit 2; invariant 1). Table D.
- No encoder reader of `const` leans on "a contract never crosses `const`": each either changes by item 3, stays (compares objects or IL types), or rests on permission. Table: `$S/table-t-c-encoder.md` (sites C1-C17 = the site map, and the sites that stay).

## A. Order and soundness
- Once Commit 1 is in, every edit of the map only removes a gate in front of rows that ask `write` (stores, `owns*`, `owning` hand-over, `free` = write + token). So **no order among C1-C17 makes a build unsound**. [I, from the rows named in the record and T-C check.cpp]
- Practical order: C1, C16 (helpers); C2+C3+C4; C15+C17 in the same step (without them `take((int *)K)` is refused with the read-only text: fail closed); C5-C14 (the atom, owning, free, view gates).
- One helper serves all sites: `pointees_differ_only_in_const(a_type_ptr, a_type_ptr)` (C1) and `is_const_only_pointer_cast(an_expr_node_ptr)` (C16).
- `cx_.byte_defn != nullptr` must keep today's behaviour (record item 3: byte-range definitions). [R code 28757-28893]
- Array pointee: test `skip_typerefs(x)->kind == tk_array` explicitly; qualifiers alone do not see it (typedef'd rows give TQ_CONST, declarator rows give 0). [R types.c 4400-4436]

## B. IL facts used (probe, `il/conv.c.il`, `il/conv.cpp.il`, `--il_display`) [R]
- `(int *)cp`, `const_cast`, `static_cast`, `reinterpret_cast`: a written `eok_cast` (no `compiler_generated`); C's `int *b = cp;` is the same node with `compiler_generated`.
- `(int *)K`, `(char *)"abc"`, `const_cast<int *>(K)`, `(int *)&K[1]`: a `ck_address` constant whose `expr` is the written `eok_cast` over the compiler-generated decay (or over `&K[i]`). `ro_site_key` / `literal_node_of` stop at that cast today.
- `free(cp)` (C, front-end warning only) is a compiler-generated `void *` cast; `free((void *)(int *)cp)` two written casts.
- `const_cast<int &>(x)` is `eok_ref_cast`: not a pointer conversion; stays refused.
- Today `(const char *)"abc"` and `(const int *)K` (adding `const`, written) are refused (probes u1, u2): C15/C17 newly accept both.

## C. Refusals that stay whose text goes stale (reword; tag and line unchanged)
- read-only atom (24750): "explicit atom on a `const` place: S15" -> M8 (pins const_array_reject_{owns,reads}_atom.c).
- "`const` or `volatile`" (C8, C11-C14): volatile only (text also shows in reject_owning_field_volatile_pointee.c, reject_owning_global_volatile.c).
- literal text (`refuse_literal`): "a cast of a literal" -> "a cast of a literal that changes more than `const`".
- comparison / contract conversion texts (C2, C4). vir.h "check_program refuses owning over const" comments are stale (predecessor's note).
- Record 0078 item 9 says the markers on a pointer to `const` "keep today's refusal", naming `not_invalidating`: **it is accepted today** (encode.cpp 7798-7800, decision 0058 item 2; test reject_not_invalidating_const_consumed.c). Wording only; no code change. [R]

## D. Pins that change and are not in the plan's lists (predicted from the refusal text of the baseline, `$S/base/rej-out`, plus the site; not measured on a Part C build)
| pin (tests/memory/negative/) | expect line(s) that go | site | note |
|---|---|---|---|
| lit_reject_cast_char.c | L10 (whole pin; twin program verifies) | C15 | `(const char *)"abc"`, question 638's "a cast". Keeping it refused means: no literal peel for an ADDING cast, against item 3 "added or dropped". In C++ mode the cast changes no qualifier: peeling only when `tq != fq` keeps c++20 refused and splits the pin |
| ptr_spec_reject_elem_forms.c | L67 only (`f_const`, `owns(p[1])`) | C5 | multi-error pin; other lines stay |
| ptr_spec_reject_range_forms.c | L111 only (`owns_range(p + 1, n)`) | C5 | same |
| reject_owns_range_pointer.cpp | L9 (whole pin; verifies) | C5 | c++20 only |
| fnptr_kconst_reject_owns.c | L14, L15 (whole pin) | C6 | `owns(*pp)` over `K const *`; not in the plan's `fnptr_kconst_reject_{cast,...}` list |
The plan's listed pins: every one's baseline refusal comes from a site of the map (C2-C14), except as below.
- Predicted NOT to change [I]: const_array_reject_const_cast_store.cpp (`eok_ref_cast`), fnptr_kconst_reject_void.c (through `void`), ..._drop_const_return_deep.c (below the top), ..._drop_const.c and ..._return_cpp.cpp (front-end errors).
- const_array_reject_free_cast.c [I]: stays `unsupported_expression @ L13`, but the text will be the read-only ADDRESS text (`heap_call` reads the decay with no site registered), not check.cpp's "owns what it is passed" as table-t-c.md predicted.
- fnptr_kconst_reject_cast.c needs C17 (`unop *q = (unop *)table;`); without it it stays refused with the address text.

## E. Item 3's list against the code (probe -> outcome; dirs `il-analyst-v-b/{p,q,r,s,t,u,v}`, outputs `*o/`) [R]
Held below `write`:
- literals: `program_start` at a fixed share (c26); `const`/`static const` arrays of static storage, block-scope `extern const` of one defined with a list, `const A` / `ci a[2]` typedef forms: `write / 2` (c27, r08, q1, q2, q6).
Cells at `write` today, all named by `is_const_object`/`is_const_array_object` (Part L must freeze): scalar, pointer, typedef chain, typeof, `__auto_type`, C++ constexpr, enum, bool, for-declaration, do-body, switch case block, `a, b[2], c = b[0]` (c01-c04, c06, c07, s03, s05, x06, s07, r01-r04, s02, s13, s14, q3, q4); params: `const int x`, typedef, `int *const p`, `int a[const 2]` (type is `int *const`, IL), proto-less def `const`, default argument, `main(const int argc, ...)`, `char **const argv` (c13, c30, c31, s16, r05, r19, v1, v2); `const` table of function pointers, `const K *` to it (c37, s01).
Refused at the declaration or use:
- `&K` of a const scalar of static storage: global, extern, block-scope extern, namespace, anonymous, inline, constexpr (c10, c38, x01, x03, x04, r23); `static const` scalar/struct local, also in an inline function (r10-r12, s08); `const` struct global, constexpr struct (r32); pointer global (c28); thread_local (c39).
- `const` member: scalar, typedef'd struct member, struct member of `const` struct typedef, array, array of struct, pointer array, fnptr, fnptr array, matrix, 3-D matrix, heap type (c11, r13, r14, t01-t03, t07-t10, t13); anonymous member (M8, r15).
- `const` array of struct / pointer / string table (c21, c33, c34); matrix local, typedef row, global, static local, bool, 3-D (c18-c20, t04-t06, t11, t12: refused by `array_vtype`'s row recursion, as the advisor said); no initializer, static (r09).
- compound literal: array decay, `&`, file scope, member of one (c14, c15, r20, r21, r30, r31). By VALUE they are accepted (c16, c17): no pointer to them can exist.
- struct local and by-value param/result (Part L lifts the first two: c12, c32, r17, r18, s06, s10, x07, x16); union (c22); volatile, `_Atomic` (c23, c24); fnptr with address taken, local and param (c36, r28).
- references, templates, class features, lambdas, range-for, declarations in conditions (x08-x12, x15, x17, r06, r07, r24, r25).
Not reachable: C `constexpr` (front end rejects, c05).

## F. Notes for Part L (seen on the way; edg-backend's)
- `signature_vtype`'s const test (723) serves results too: lifting it for parameters must not lift a `const struct S` result (s06), which is in no plan list.
- `main`'s `const` parameters with the address taken are accepted today and need the freeze mark (v1, v2).

## Counsel
No calls.

## Files
`$S/table-t-c-encoder.md`; `$S/il-analyst-v-b/` (probes, IL dumps, `run_probes.sh`, `fe.sh`); `$S/il-analyst-v-b-state.md`. No source edited; no process left running.
