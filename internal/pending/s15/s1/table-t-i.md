# Table T-I: where the initialization of a `const` local ends (il-analyst-i, S15 session 1)

Code: `W/src/backend/encode.cpp` at `cac04e8c37` (read from the worktree while others edit it; line numbers may drift).
IL: `scripts/cerastes-fe.sh --c23|--c++20 --il_display`, read with `il-analyst-i/dump.py`. VIR order: the Viper that
`cerastes verify --cerastes_verify_selftest=silicon_timeout --keep-vpr` wrote (no Silicon) from the accepted forms.
Probes `P = il-analyst-i/probes/`, verifiable variants `V = il-analyst-i/v/`, dumps `il-analyst-i/out/`, Viper `il-analyst-i/vpr/`.

## Answers

1. **Every block-scope `const`/`constexpr` local with an initializer is `initk_dynamic`, with `stmk_decl` then one `stmk_init`
   per declarator**, in C23 and C++20, constant or not (`= 7`, `{1,2,3}`, `"ab"`, `{}`, `constexpr`). [R: 100+ autos in the
   probes, none `initk_static`; `P/scalar.c` L8 `decl k1` / `init k1: dik_constant int 7`; `P/all.cpp` L11 the same for
   `constexpr int k1`.] So the constant-at-declaration branches of `declaration()` (42466-42499, `initk_static`) are not reached
   by an auto local; the end is at `init_statement` (44699), or at the declaration where there is nothing later.
2. **Scalar, pointer, function pointer:** `declaration()` pushes nothing (`pending`, 42501); `initializer()` pushes exactly one
   `Decl(var, x)` **last** (42807). Everything before it (unfolds, `flush_pending_decls`, `instance_result_local`, C list
   temporaries) precedes it. Control flow of `?:`, `&&`, `x++`, the comma is inside the one VIR statement's expression (it becomes
   several Viper statements and `if`s in the lowering; the freeze goes after the whole of it). **One statement: yes.**
3. **Array and structure:** the `Decl` is pushed at `stmk_decl` (42469); the stores, copies and fills are pushed at `stmk_init`
   in straight line (no `if`/loop VIR statement). **One definite last statement: yes, with three traps (below).**
4. **No kind found whose end is an `if`, a loop, several paths, or a later write of a call's result.** The only `if_stmt`
   the reader makes from an expression is for a `void` `?:` in statement position (45776), never for an initializer.

## Traps (read before writing `freezes`)

- **T1. Another declarator's statement stands between an array's or structure's `Decl` and its stores.** One `stmk_decl` lists
  all declarators (`P/scalar.c` L21: `entities: a, b`); `declaration()` emits the arrays'/structs' `Decl`s in that loop, the stores
  come at each `stmk_init`. `const int m1 = 1, m2[2] = {1,2}, m3 = m2[0];` (`V/edge2.c`) lowers as alloc m2 (its `Decl`), then
  `m1 := 1`, then m2's two stores, then m3. Likewise `const int a[2] = {1,2}, b = a[0];` and `const struct S s1 = {1}, s2 = s1;`.
  The plan's `frozen_rules` wording "one `freezes` per frozen local's declaration, in its block, **before any statement that is
  not of its initialization**" does not hold for these; the rule has to allow other declarators' statements in between.
- **T2. An array whose initializer writes no element has no statement at `stmk_init`.** `const int a4[3] = {};`,
  C++ `const int arrz[2]{};`: `array_initializer` (4729) collects no element, pushes nothing and only sets
  `var->zero_filled = true` (4882); the lowering does the zero fill at the `Decl` (`lower.cpp` `stmt()` 23309ff; `V/edge2.c`
  Viper: `zero_arr_int(v_a5__8, 3)` and no store). The `freezes` belongs on the `Decl` **already pushed** (mark it after the
  fact, from `init_statement`, or decide at `declaration()`). The same for `dik_zero` (4757; not produced by any probe).
  A structure always pushes at least one statement (a leaf store or `ArrayZero`).
- **T3. A structure without an initializer stays refused today's way once the struct gate goes.** The plan says "the
  declaration itself where there is none (a C array or structure)". For a structure, 42413 (`initk_none && is_const_object`:
  "a const local variable without an initializer") is reached after the gate at 42328 is removed; only the gate stands before it
  now. An array passes it (`is_const_object` reads the array's own qualifiers: `const int a5[3];` is accepted today, nothing is
  emitted for it, the end is its `Decl`). Record 0078 item 2 says a structure without an initializer is frozen at its
  declaration with its flags false: that needs 42413 to let a `const` structure through (a scalar keeps the refusal).

## Rows

Mode `both` = C23 and C++20 behave alike. "End" = the statement that should carry `freezes`.

| Kind | Mode, probe | IL facts [R] | VIR statements [R code] | End | One? | Folding of later uses / note |
|---|---|---|---|---|---|---|
| scalar, constant `= 7`, `= (CI) 5`, `constexpr`, `{3}`, `{}`, `(x)` | both; `P/scalar.c` k1,t; `P/all.cpp` k1,v1,v3; `V/edge.c` z1,z2 | `const int` on the variable (`TQ_CONST`); `constexpr` sets `is_constexpr` too; `dik_constant` (C++ `v2(x)`: `dik_expression`); `= {}`/`{0}`: `dik_constant int 0` | `Decl(k, lit)` 42807; also `local_const_inits[k]` set at 44752 | that `Decl` | yes | read folded in IL (`const[int 7 {expr=k1}]`), the reader re-encodes `expr` (18344ff, `expr(original)`): a read of the cell |
| scalar, dynamic `f()`, `x+1`, `*p`, `c?a:*p`, `(c&&f())?f():3`, `(x++, f()+x)` | both; `P/scalar.c` k2-k7 | `dik_expression` | `Decl(k, expr)`; Viper has `if`s and several assigns for k6, k7 but one VIR statement (`vpr/scalar.c.vpr`) | that `Decl` | yes | not folded |
| pointer `int *const`, `constexpr int *` (nullptr), `const char *const = "ab"` | both; `P/scalar.c` q,q2; `P/all.cpp` cq; `V/edge2.c` p0,s0 | `int *const` (top-level `TQ_CONST`); constant address: `dik_constant` | `Decl(q, x)` | that `Decl` | yes | literal pointer is also tied (`str_roots`), no extra statement |
| function pointer, address taken `fp_t const g = h`, `constexpr` | both; `P/scalar.c` g; `P/all.cpp` g,g2 | `const fp_t`, `address_taken`, `dik_constant addr abk_routine` | **refused today** at 42432 (flip `fnptr_const_address_taken.c`); otherwise `Decl(g, fnvalue)` | that `Decl` | yes | `V/scalar.c` shows the non-const form: one store |
| `auto`, `__typeof__`, typedef `CI` | both; t, t2, au | `const` present on the variable's type (`type: const int` or typedef name) | as scalar | `Decl` | yes | |
| two declarators `const int a = 1, b = f(&a);` | both; `P/scalar.c` a,b; b2,c2 | one `stmk_decl` with both, then `stmk_init a`, `stmk_init b`; `c2 = b2+1` is `dik_constant int 4 {expr=b2+1}` | `Decl a`, `Decl b`, in order (scalars) | each its own | yes | T1 applies when one declarator is an array or structure |
| integer/char array: full list, partial list, `{0}` | both; `P/arr.c` a1,a2,a9; `P/all.cpp` a1,a2 | `TQ_CONST` on the **element** type (`const int [3]`), variable's own qualifiers none; `dik_constant` aggregate | `Decl` (42469); at init: one `Store` per written element (4885); zero rest is `zero_filled` on the `Decl` (4882) | last element store | yes | subscripts fold in C++ `constexpr` (`const[int 2 {expr=a1[1]}]`), re-encoded from `expr` |
| array `{}` | both; `P/arr.c` a4; `P/all.cpp` a4,arrz | `agg{}` | `Decl` only | **the `Decl`** (T2) | yes | |
| array from a string, full or shorter `"ab"`, `{""}` | both; s1,s2; `V/edge2.c` a3,a4 | `dik_constant string: char [N]` (C `char`, C++ `const char`) | `Decl`; stores of the bytes (4885); shorter: `zero_filled` + stores | last store | yes | at least one store (the NUL or a byte) unless the literal writes none: not produced |
| array, no initializer `const int a5[3];` | C only (a C++ error by [I]: not probed for an array); `P/arr.c` a5 | `initk_none` | `Decl` only | the `Decl` | yes | accepted today |
| array with a dynamic element `{x, 2, f()}` | both; a6,a7; `P/all.cpp` a5,a6 | `dik_nonconstant_aggregate` | C: `Decl init_i` temporaries, then all stores (4885); C++: store by store | last store | yes | C refuses two elements with a side effect (unsequenced) |
| designated array list `{[2]=5}` | both | | **refused today** (M8, 0059 item 3) | - | - | stays refused |
| array of rows `const int m[2][2]` | C; `P/arr.c` a8 | `const int [2][2]` | **refused today** (`const` row, record 0075 item 11; S15 Part A) | - | - | not Part L; the non-const form ends at the last store (`matrix_initializer`, 5102) |
| table of function pointers `fp_t const tab[2] = {h,h}`, `constexpr` | both; `P/arr.c` tab; `P/all.cpp` tab | `const fp_t [2]` | `Decl`; 2 stores | last store | yes | element at a constant index is folded (`fn_table_element`: statics only) |
| structure: list, partial, `.y = 1`, nested, with array member | both; `P/str.c` s1,s2,n1,n2; `P/all.cpp` st1,st2,st7 | `TQ_CONST` on the variable (`const struct S`); `dik_constant`/`dik_nonconstant_aggregate` | **refused today** (42328). Code path (non-const, `vpr/str.c.vpr`): `Decl`; `ArrayZero` for array members not fully written (44492-44552), element stores, zero-leaf stores (44625) | last of these (a store or an `ArrayZero`) | yes | C: `s1.x` not folded (`eok_dot_field`); C++ `constexpr` member folded, re-encoded |
| structure `{}` | both; s7,n3 | `agg{}` | stores of zero per leaf, `ArrayZero` for array members | last one | yes | |
| structure from a copy `= t`, `= *p`, `= d1` | both; `P/str.c` s4,s6,d2; st4,st5 | `dik_expression` of an lvalue (C++ under `eok_lvalue_adjust`) | `copy_struct` (43831): temporaries `copy_i`, then leaf `Store`s (44124), aggregate-cell stores (44129), `ArrayCopy` (44135) | last store/`ArrayCopy` | yes | |
| structure from a call `= f()`, C++ `S{..}`, `S()` | both; s5, st6 | `dik_expression eok_call` / temp | `struct_store_value` (44142): one `Store` of the struct value (44194) | that `Store` | yes | |
| structure from compound literal `(struct S){3,4}` | C; s10 | `dik_expression enk_temp_init(dik_constant is_compound_literal)` | value path; lowering: temporaries then leaf stores (`vpr/str.c.vpr` t__29..t__32) | the one statement pushed | yes | 1509 refuses `const` compound literals as objects; this one initializes a named object |
| structure `= c ? t : *p` | C; s9 | `eok_question` | refused today (`reject_other_struct_value`, `copy_struct`) | - | - | |
| structure, no initializer `const struct S s8;` | C; s8 | `initk_none` | **refused today** (42328; then 42413, T3) | - | - | |
| `for (const int i = 0; ...)`, `for (const int j = n; ...)` | both; `P/scalar.c` fo | `for` initialization is a block `decl i; init i` | as scalar, inside the loop's wrapping block (47930ff) | the `Decl` | yes | |
| in a `switch` block or a loop body (braced) | both; fo | ordinary `decl`/`init` in the block | as above | | yes | a `case` past an initialized declaration is refused (47555 area) |
| `if (const int z = n; ...)`, `if (const int c = n)`, `switch (const int y = n; y)` | C++; `P/all.cpp` fo | `enk_condition` with `initialization` | **refused today** (47813, 47343: declaration in a condition) | - | - | |
| `const` parameter (scalar, pointer, structure) | both; `P/par.c` p1,p3 | definition's variable is `const int`/`int *const`/`const struct S`, `initk_none`, even when an earlier declaration lacks `const`; `void p2(const int k); void p2(int k)` gives a non-`const` variable | no encoder statement: the copy-in is the lowering's (il-analyst-L); struct by value refused today ("a `const` struct by value") | after the copy-in | - | `var_quals` (7282, 10344) ORs the declaration's `const` into the signature type; freeze by the definition's variable |

## Self-reference in its own initializer (plan item 2)

[R `V/own.c`, today's binary] Refused "used in its own initializer": `const int k = h(&k);`, `const int k[2] = {h(k), 1};`,
`struct S s = {hs(&s)};`, `const int k = *(&k);`. Accepted: `const int k = sizeof(k);`. `h((int *)&k)` and
`const int *const p = (const int *)&p;` are refused today at the **conversion**, so after Part C the own-initializer check is
what must refuse the first; not testable until then.

## Case values (C++)

[R `V/cpp.cpp`, today's binary] `case k8:` of an address-taken `const int`: "a case value that names a constant whose address
is taken" (19317; Part L's flip). `case a1[2]:` of a `const` array and `case st1.y + 10:`: refused by another rule
(0032 item 10: "a pointer (or a variable whose address is taken) in ... a case value"); accepting a frozen **scalar** in
`local_const_use` leaves those two refused. `local_const_inits` is filled only for `dik_constant` (44752), so a `const` local
with a dynamic initializer is never a case value.

## Fields (`third_party/edg/src/il_def.h`)

`a_variable.address_taken` 11389; `init_kind` 11747 (`initk_none/static/dynamic` 11018-11020); `is_constexpr` 11535;
`TQ_CONST` 6286; `dik_zero/constant/expression/nonconstant_aggregate` 3964-3983; `stmk_init` 15835, `stmk_decl` 15845;
`enk_condition` 13595.

## Not checked

`dik_zero` for a `const` array or structure was not produced by any probe. `volatile`, `_Atomic`, VLAs and the ghost
locals were not probed. No probe ran Silicon.
