# il-analyst-p92b report 1: can the header remove shape (b)? (P92's follow-up)

2026-12-15, files under `build/m4.5f3/s6/p92b/` (`P/` below); frozen base binaries (`frozen/base/cerastes`, `cerastes-fe`) for every run; nothing outside `p92b/` was edited (one small header dir was also made in the harness scratchpad for the patched-tool test of Task 4 (b); it is listed at the end). [R] = read in output I produced; [I] = inferred. Compilers: `g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0`, `Ubuntu clang version 23.0.0`, and the harness's own pins (`CERASTES_GCC_CXX=g++-16`, `CERASTES_CLANG_CXX=clang++-21`, `build/env.sh`).

## Outcome

**Recommend V1: declare the copy constructor and the copy assignment (never define them), declare no move member, keep the class empty.** Row 1 of the P92 table then holds with its words changed in one place: *every copy of the class is a `dik_constructor` that names the header's copy constructor, every assignment a call of the header's `operator=`, and `enk_constant`/`ck_aggregate` of the class never appears* (0 in the 13 probe files, 174 function bodies; V0 had 76 [R]). The cost is real and small: the class is no longer trivially copyable, so the IL gains four shapes the reader must learn (section 1.4), and the ghost-assignment rule of the reader (`annotation_checks.cpp`, `encode.cpp`) must be extended to a call of `operator=` (section 1.3). No variant needed a decision from the owner; one question for the orchestrator is at the end.

| | V0 (P92 final) | V1 (recommended) | V1m (+move members) | V2 (data member, copy implicit) | V3 (V1 + data member) |
|---|---|---|---|---|---|
| `ck_aggregate` constants in the 13 probe files | **76** (none with a NULL `.expr`) | **0** | 0 | **0** | 0 |
| a copy | folded constant, plain variable, `dik_expression`, `ref_cast`: no routine | `dik_constructor` of the header's copy ctor (named) | copy ctor, or the move ctor after `return` of a local/param (two routines) | same value-forwarding shapes as V0 (no routine) | as V1 |
| an assignment | `eok_assign` (class type) | call of `operator=` | call of `operator=` | `eok_assign` | call of `operator=` |
| row 1 literally | no | **yes** | yes, longer list | no | yes |
| native (g++, g++-16, clang++, clang++-21; `-Wall -Wextra [-Wpedantic] -Werror`, `-O0`/`-O2`, compile, link, run `native_all.cpp`) | 16/16 OK | 16/16 OK | 16/16 OK | 16/16 OK | 16/16 OK |
| the 18 null-constant results | = P92's | **identical** | | identical | identical |
| ghost local, lemma parameter | reader's `cerastes-ghost` / `unsupported_declaration` | same | same | same | same |

## Task 1

### 1.1 What the variants are [R] (`P/mkvar.py`; headers in `P/<v>/cerastes.h` (full) and `P/<v>/inc/cerastes.h` (wrapper for EDG: the real header by absolute path, then the block, as in P92 §2))
- **V1** = P92's block plus, after `seq() noexcept;`: `seq(const seq& other) noexcept;` and `seq& operator=(const seq& other) noexcept;`. Nothing else changed.
- **V1m** = V1 plus `seq(seq&&) noexcept;` and `seq& operator=(seq&&) noexcept;`.
- **V2** = P92's block plus one public data member `detail_::c_seq_t_<T> rep_;`; **V2p** the same private; **V3** = V1 plus that member; **V4** (control) = V1 plus a declared destructor.
- Move members: **suppressed (not declared)** in V1. Why [R]: with V1m the `return` of a local or parameter becomes a call of the move constructor with a different argument shape (`ctor[seq:(S &&)](reference_to^cg(ref_cast^cg(V(s))))` against `ctor[seq:(const S &)](reference_to^cg(lvalue_adjust^cg,lv(V(s))))`; `P/sxo/v1m.p2_copies.sx` lines `r_param`, `r_local`; diff of the two files shows exactly those two lines), a second routine to identify for the same meaning. A user-declared copy constructor suppresses the implicit moves, and the copy ones then serve every copy; no `= delete` (a deleted move would be selected and make `return s;` ill-formed).

### 1.2 (i) The IL of every copy, V1 [R]
Tool: `P/sx.py` (one-line view of each statement; flags: `^cg` compiler_generated, `^lv` is_lvalue, `^rtl` eval_right_to_left, `^tmp` has_temporary_lifetime; `S` is `cerastes::seq<int>`); outputs `P/sxo/vf.<probe>.sx` (`vf` = the final formatted block; identical code to `v1`); raw IL `P/il/vf/<probe>.il`, `L<n>` below is the raw line of that file. Probes: P92's `p2_copies`, `p7_copyforms`, `p8_fold`, `p6_ghost`, `p9_emptyarg`, `p1`, `p3`, `p4`, `p5`, `p10`, `p12` copied unchanged, plus my `p13_forms` (44 functions: every form of a copy I could write: `S l = p`, `const S l = p`, `S l(p)`, `S l{p}`, `auto l = p`, `S(p)`, `S{p}`, `static_cast<S>(p)`, `(S)p`, `b ? p : q` as argument/object/initializer, `id(p)`, `l = l`, chains, `return` of every kind, ghost/unused uses, `p == p`, `p != q`, constants) and `p14_expr` (Task 2).
- **A copy of an lvalue** (initialization, by-value argument, `return`, `?:` arm): `dik_constructor routine=<copy ctor>`, one argument `eok_reference_to^cg` over `eok_lvalue_adjust^cg` (omitted for a `const` source) over the source lvalue (`enk_variable`, or `eok_question^lv` of lvalues): `init l = ctor[seq:(const S &)](reference_to^cg(lvalue_adjust^cg,lv(V(p)^lv)))` (`p13_forms` `a1`, L55923); as a by-value argument inside `enk_temp_init` (`a1` L56029 `return call(R(take), TI^lv{ctor[seq:(const S &)]^tmp(reference_to^cg(lvalue_adjust^cg,lv(V(l)^lv)))})`); as a `return`: `return ctor[seq:(const S &)](reference_to^cg(lvalue_adjust^cg,lv(V(s)^lv)))` (`id` L55657; `r1` L63782; `r2`, `r3`, `r8`, `a2`..`a19` alike); source `?:`: `a11` L59309 (`TI^lv{ctor[...](reference_to^cg(lvalue_adjust^cg,lv(question^lv(V(b), V(p)^lv, V(q)^lv))))}`), `r7` (return); explicit forms add flags only: `S(p)` `^xcast`, `S{p}` `^brace,xcast` (`a7`, `a8` L58446, `a9`, `a10`, `r5`, `r6`).
- **A prvalue is never copied** (guaranteed elision): `class_result_via_ctor(MC(...))` / `class_result_via_ctor(call(R(f), ...))` for a call's by-value result (a new `dynamic_init` kind, `dik_class_result_via_ctor`, with `.expression` = the call: `init l = class_result_via_ctor(call(R(id), ...))` `a14` L60534; `return class_result_via_ctor(MC(R(operator+), ...))` `r4`), and as an object or argument wrapped `TI{class_result_via_ctor^tmp(MC(...))}` (`a15` L60947, `a19` L63557); a construction stays `ctor[seq:(int)]` etc. (`p6_ghost` `use`, `mk`).
- **An assignment**: `expr ref_indirect^cg,lv(MC^rtl(R(operator=:S &(const S &)), V(l)^lv, reference_to^cg(lvalue_adjust^cg,lv(<value>))))`: an `eok_ref_indirect` (compiler_generated, is_lvalue, `result_is_not_used` on the statement) over an `eok_dot_member_call` with `eval_right_to_left`, operands `enk_routine operator=`, the object variable, the argument; `<value>` is a variable, a `TI{class_result_via_ctor(MC ...)}` (`g0 = g0 + g1`, `p6_ghost` L52439), or `TI{ctor[seq:(int)](5)}` (`g1 = seq<int>(5)`, L52767), `l = q` (`p13` `a17` L62015), self-assignment (`a16` L61323). No `eok_assign` of the class type remains.
- **Conversions in** unchanged in kind: `ctor[seq:(int (*)(cerastes_seq_tag_ *))](V(c))` (`p4_conv` `v_arg_in`, `v_init_in`, `v_plus_in`: `sxo/vf.p4_conv.sx`); mixed `==` still `MC^cg,rtl(R(operator==), ..., TI^lv{ctor[conv](V(t))})` (`m_eq_mixed_lhs`), `!=` still `not(MC^cg(...))` (`m_ne_mixed_*`).
- **Member and operator calls** unchanged: `MC(R(size), lvalue_adjust^cg,lv(V(s)^lv))`, `MC(R(operator+), obj, arg)` where `arg` is now `TI^lv{ctor[copy](reference_to^cg(lvalue_adjust^cg,lv(V(t)^lv)))}` for an lvalue `t` (`take2` L55457; `p8_fold` `take`).
- **`cerastes_old_value(g(p))`**: `ctor[seq:(const S &)](reference_to^cg(lvalue_adjust^cg,lv(indirect^lv,par(cast(call(R(cerastes_old_value_), TI^par{class_result_via_ctor(call(R(node_values), ...))}))))))` (`p5_getter` attribute `ensures` L69367 via `P/sx.py il/vf/p5_getter.il --attrs ensures`): the copy source is `eok_indirect` over `eok_cast` over the `cerastes_old_value_` call (the C shape with the type replaced); `cerastes::old(g(p))` is a call of `old<seq<int>>` returning a `const seq&` bound to a temporary (`ref_indirect^cg,lv(call(R(old), reference_to^cg(lvalue_adjust^cg,lv(TI^lv{...}))))`, L70479): refuse, as in P92.
- **Any `ck_aggregate` left: none.** `cat P/sxo/vf.*.sx | grep -o 'AGG{' | wc -l` prints 0 (same for `v1`, `v1m`, `v2`, `v2p`, `v3`; V0 prints 76 over the same probes: 39 in `p13_forms`, 18 in `p14_expr`, 19 in the others).
- **Identification of the copy constructor (positive) [R for the fields, I for the comparison]**: the routine named by the `dik_constructor` has `special_kind=sfk_constructor` (L5391), `is_class_member=TRUE`, type `void (const cerastes::seq<int> &) noexcept` (L5386), `defined=FALSE`, `is_template_function=TRUE`, and a `root_routine_of_template` chain ending at the header's prototype instance `seq<T#(1,1)>` at the header's line of `seq(const seq& other)` (`python3 ../p92/ilx.py il/vf/p2_copies.il --chain seq`: `chain: template@L16923 kind=templk_member_function decl@cerastes.h:62 scope_class=cerastes::seq<T#(1,1)>`; `cerastes.h:62` is a line of the wrapper): a copy constructor = exactly one parameter whose type is a reference to `const` of the routine's own class. The other three constructors differ by their parameter lists (none; integers, `explicit`; `int (*)(cerastes_seq_tag_ *)`). The same chain for `operator=` (`p6_ghost.il` routine L5487: `special_kind=sfk_operator`, type `cerastes::seq<int> &(const cerastes::seq<int> &) noexcept`, `root routine ... decl@cerastes.h:61`).
- **Semantics to read (the meaning of a copy = the identity)**: a copy ctor call's single argument, after peeling `reference_to` and `lvalue_adjust`, is the source: any sequence-valued lvalue the reader already reads (variable, `?:` of lvalues, `eok_indirect` of the old-value cast, a `TI` of a call or construction in the argument of `operator=`). Anything else is refused.

### 1.3 (ii) The ghost-local class rule [R]
- **The fork's rule** is `spec_only_variable_type_is_ok` (`third_party/edg/src/attribute.c:2997`): a class-typed spec-only variable is accepted when its destructor is trivial (record 0074's rule (vii) of session 2: the constructors are no reason to refuse). No variant declares a destructor, so the fork **accepts** the ghost local of V0, V1, V1m, V2, V2p and V3: the `cerastes-fe` run of `P/probes/g1_local.cpp` prints only the three "ghost code is read only by `cerastes verify`" errors (item 18) for each variant. Control V4 (V1 plus `~seq() noexcept;`): `error: variable "g0" has a class type with a non-trivial destructor: a spec-only variable cannot have a destructor` for each ghost local (`V=v4 P/fe.sh --c++20 P/probes/g1_local.cpp`). **So: never declare a destructor.** The "trivial class required" of session 1 is not what the pin does.
- **Today's `cerastes-ghost` error on ghost locals is the reader's, not the fork's** (`src/backend/encode.cpp:28741`, "a ghost local is an integer, not a `bool` or an enumeration, or a `cerastes_seq(T)`; every other type is M8"): `today.sh <v> g1_local` prints for V0, V1 and V2 alike `error #cerastes-ghost: the ghost local "g0" of the type cerastes::seq<int> (a ghost local is an integer ...)` at lines 5, 6 and 7 (`P/today/<v>/g1_local.out`). A lemma parameter of the class: reader's `error #cerastes-unsupported_declaration: the type "cerastes::seq<int> (a struct used as a value outside a call argument, a return, a copy or a member access: M8, decision 0044 item 15)"` at the lemma's line (`g2_lemma`, line 3) in all three; the fork accepts it.
- **New with V1 (reader, not fork):** the ghost assignment `CERASTES_GHOST(g0 = g0 + g1);` is refused today by the reader's shape rule: `error #cerastes-ghost: a ghost statement that is not a simple assignment `g = e` to a ghost local ...` (`today/v1/g3_assign.out` line 6; also `cerastes-fe` of `p6_ghost` lines 29 to 31), because the statement expression is `ref_indirect(MC(operator=))`, not `eok_assign`. The tests that check the shape: `ghost_assignment_value` (`annotation_checks.cpp:3945`, takes only `eok_assign`), its two callers (`annotation_checks.cpp` about 4549 and 4643: `kGhostShapeText`), and `ghost_marked_statement` (`encode.cpp` about 28806, `e->variant.operation.kind != eok_assign`). They need one added shape: `eok_ref_indirect` (compiler_generated) over an `eok_dot_member_call` of the header's `operator=` whose operands are the ghost local and `reference_to(lvalue_adjust(value))`; V0 and V2 keep `eok_assign` (so under V0/V2 no change is needed).

### 1.4 New shapes V1 asks the reader to learn (the cost) [R]
1. `dynamic_init` kind `dik_class_result_via_ctor` (`.expression`), also as a `return` and `init` initializer, and under `enk_temp_init` as the object of a member call or an argument: not seen in V0, where a call's class result stood plain.
2. `enk_temp_init` + `dik_constructor` of the copy ctor around every lvalue passed by value (V0: the bare variable): the annotation-expression check refuses `enk_temp_init` today ("this version cannot check this part of an annotation: an expression of kind enk_temp_init": `cerastes-fe` prints 2 such errors for `p6_ghost`, 3 for `p10_getter_arg`, 7 for `p5_getter` with V1, against 0, 0 and 2 with V0: `grep -c 'an expression of kind' P/il/<v>/<probe>.il`). V0 had the same refusal for constructions (`seq<int>(1)` in a contract: P92 report 2 §5), so the work is the same kind, wider.
3. `eok_reference_to` (compiler_generated) as the single argument of a constructor or of `operator=`.
4. The statement-level `eok_ref_indirect` over `operator=` (1.3).
No destructor call, no cleanup frame and no `eval_order` surprise appears (the destructor is trivial: no `dik_`/statement for it in any `sx` output).

### 1.5 (iii) Native checks [R]
- `P/native.sh <v> P/probes/native_all.cpp`: 4 compilers × `-Wall -Wextra -Wpedantic -Werror` and `-Wall -Wextra -Werror` × `-O0`/`-O2`, compiled, linked and run (exit 0): **16 of 16 OK for each of V0, V1, V1m, V2, V2p, V3 and for the final formatted V1 (`vf`)**; `-Wdeprecated-copy` and `-Wunused-private-field` (V2p) did not fire.
- The harness's own command (`scripts/run_tests.py:2165`: `-x c++ -std=c++20 -Wall -Wextra -Werror -U__CERASTES__ -I <include> -I <vlibc include> -c -o /dev/null`) with g++-16 and clang++-21 (and the default g++/clang++): all 46 `tests/annotations/*.cpp` and `tests/memory/*.cpp` compile with V1, V1m, V2 and V3 (46 files × 2 compilers each; no failure). The 13 probe files compile under the same flags except for uses that are user warnings in the probe itself (`p;` "statement has no effect", `l = l` clang `-Wself-assign-overloaded`, a set-but-unused local): the same under V0 (`probes/p13_forms.cpp`: V0 and V1 print the same errors with g++-16 and clang++-21). **V1 is quieter than V0 on clang++-21 for an unused local of the class** (V0, V2: `unused variable 'a' [-Wunused-variable]` on `P/probes/p14_expr.cpp`; V1: none) [R].
- The C side: 40 `tests/annotations/seq_*.c` compile with gcc and clang `-std=c23 -Wall -Wextra -Werror` against V1's and V2's header: no failure (the block is under `#if defined(__cplusplus) && __cplusplus >= 202002L`).

### 1.6 (iv) The 18 null-constant results [R]
`P/null.sh <v>` (natively g++, clang++ with `-Wpedantic`; EDG with the frozen `cerastes-fe`): the 18 lines of `P/nullout/v0.txt`, `v1.txt`, `v2.txt`, `v3.txt`, `vf.txt` are identical to each other and to P92's `p92/out/null.txt` (`diff` empty): 16 uses error in all three compilers, `f({})` and `seq<int> t(0)` accepted. With V1 the error texts are the right causes, e.g. `s = 0`: g++ "no match for 'operator=' (operand types are 'cerastes::seq<int>' and 'int')"; `f(0)`: EDG "no suitable constructor exists to convert from "int" to "cerastes::seq<int>"" (`nullout/vf/assign_0.g++.out`, `f_0.edg.out`).

### 1.7 V2 (one data member) [R]
- It **does** remove the folding: 0 `ck_aggregate` (V0: 76) with only the member added. The cause is the trivial, empty (literal, constant-foldable) class [I from V0/V1/V2: V1 is still empty and has 0, so emptiness alone is not what folds; a trivial copy of an empty class is].
- It does **not** make a copy name a routine: the copies are the same value-forwarding shapes as V0 (`init l = expression(V(p))`, `return call(R(take), V(l))`, `return expression(ref_cast^cg(V(p)^lv))`, `expr assign^rtl,lv(V(l)^lv, V(p))`: `P/sxo/v2.p13_forms.sx`, `p7`, `p8`), so row 1's "names its routine" is still not literal. The member costs an unused-field surface (`-Wunused-private-field` did not fire with clang 23 and clang++-21; `-Wmissing-field-initializers` neither) and every `seq<int>` object gets a pointer's size. **Not recommended**: it replaces a rare shape by plainer ones but removes none of the identification work, and V3 (member plus declared copy members) has the same IL as V1 with extra cost.

## Task 2: is `.expr` per use? (shape (b) does not survive in V1; V0 measured as the fall-back) [R]
`P/probes/p14_expr.cpp` (`p + q` and `q + p`, `p + p`/`q + q`, two `const` locals used in both orders, two `return`s of different locals in one function, three functions each returning its own local) in **V0**: 18 `ck_aggregate` constants, all 18 constant blocks distinct, 18 distinct `.expr` nodes, none NULL, none referenced by two nodes (script output: "18 ck_aggregate constant blocks; distinct addrs: 18 ; distinct .expr addrs: 18 ; NULL .expr: 0"; "constants referenced by >1 node: []"). Each `.expr` names its own source: `consts`: `init a = AGG{.expr=V(p)}`, `init b = AGG{.expr=V(q)}`, `two(a,b)` = `AGG{.expr=lvalue_adjust^cg(V(a))}, AGG{...V(b)}` and swapped for `two(b,a)`; `ret2`: `return AGG{.expr=ref_cast^cg(V(a))}` and `...V(b)`; `ret_b`: `AGG{.expr=ref_cast^cg(V(b))}` and `ret_c`: `AGG{.expr=lvalue_adjust^cg(V(a))}` (`P/sxo/v0.p14_expr.sx`, raw IL `P/il/v0/p14_expr.il`). Across all V0 probes (76 constants) every `.expr` is `V(x)`, `lvalue_adjust(V(x))` or `ref_cast(V(x))` with the true source. **No failure found** (no shared node, no NULL, no wrong source). That still rests on a field EDG documents as "for front end use only", and the same source appeared in other probes as a plain variable in another context (P92 §7.1), so V1 (no constant at all) is the safer answer; Task 2 is moot for V1.

## Task 3: `back()` and `last(n)` in the C spelling (frozen `cerastes verify`, Silicon; `P/t3/*.c`, kept Viper `P/t3/*.vpr`) [R]
(a) no bound, (b) `1 <= len` (resp. `n <= len`), (c) also `len < 1000000`. Verdicts verbatim (file:line: category: text):
| file | construct | (a) | (b) | (c) |
|---|---|---|---|---|
| `back_*.c` (`pure` fn, body `return cerastes_seq_at(s, cerastes_seq_len(s) - 1);`, ensures the same expression) | `s[size()-1]` | line 14: `conversion: in cerastes_seq_len(...): the length of the sequence may not fit in unsigned long`; line 14: `overflow: unsigned unsigned long subtraction may overflow (cerastes does not wrap)` | line 14: the `conversion` error only | **verified** |
| `last_*.c` (body `return cerastes_seq_drop(s, cerastes_seq_len(s) - n);`, ensures the same) | `_drop(s, size()-n)` | line 14: the same two errors | line 14: the `conversion` error only | **verified** |
| `lchk_back_*.c`, `lchk_last_*.c` (the same in a `CERASTES_CHECK` inside a `CERASTES_LEMMA` over its sequence parameter) | | `conversion` at **the lemma's own line** (6 / 5), `overflow` at the check's line (9 / 8) | `conversion` at the lemma's line | **verified** |
Further facts: `back_d.c` (`len < 1000000` only, the sequence may be empty): only line 8 `overflow: unsigned ... subtraction may overflow`; `last_d.c` (same, `n` free): the same one error; `last_int_d.c` (`int n`, `0 <= n <= len < 1000000`): verified; `last_int_e.c` (`int n`, `n <= len < 1000000`, n may be negative): `line 6: conversion: the value may not fit in unsigned long (a conversion must be exact)` (the `n` to `size_t`); `last_uint_f.c` (`unsigned n`): verified; `first_int.c` (`_take(s, n)`, `int n`, `0 <= n <= len`): verified; `subseq` as `_take(_drop(s, i), j - i)` with `size_t i, j`: unbounded `sub_a.c` line 8: `out-of-bounds` (in `cerastes_seq_drop`: count may be negative or larger than the length), `out-of-bounds` (in `cerastes_seq_take(cerastes_seq_drop(...), ...)`), `overflow` (`j - i`); `sub_b.c` (`i <= j && j <= len`): **verified** (no upper bound needed: `len` appears only as a comparison operand); `sub_c.c` verified. `ens_b.c`/`ens_c.c` (the arithmetic in an `ensures` only): the `conversion` (and `overflow`) errors are at the **ensures line** (7 / 6); `ens_a.c`: with the same expression in the body, only the body line is reported, not the ensures line (not investigated why); a callee's `requires` (`ens_a.c` `req_use`): at the `requires` line (13). `chk_any.c`: a `check` over a sequence of unknown length cannot be written in an ordinary function (a `pure` function with no body is refused: `unsupported_annotation`), so the unbounded check is a lemma's.
What this tells the edg-backend [I from the above]: (1) the row for `back()` and `last(n)` is **the existing arithmetic rows**: reading `size() - 1` / `size() - n` into `SeqLen` under `Sub` gives item 6's `conversion` row ("the length of the sequence may not fit in `unsigned long`") plus the unsigned-subtraction `overflow` row, and **no separate `out-of-bounds` row ever reaches the user for `back()` or `last(n)`** because the `overflow` row (which fails first) is assumed afterwards; an empty `s.back()` and an `n > size()` in `last(n)` therefore report `overflow`, not `out-of-bounds`. The twins' expectations: `back()` unbounded `error conversion` and `error overflow` at the call's line (two errors: a twin names one; pick (b), which gives `conversion` only, or `back_d`, which gives `overflow` only); verified needs both `1 <= size()` and an upper bound such as `size() < 1000000`. (2) A user can discharge every row with a stated bound (as for `len(s)/2`: `tests/annotations/seq_len_arith.c`). (3) If the orchestrator wants `back()` on an empty sequence reported as `out-of-bounds` (the row of item 12 names `n <= size()`), the reader must add an explicit row before the subtraction; that is a design choice, not a consequence of the IL. (4) The class's `size()` type is `unsigned long` like the C `cerastes_seq_len`, so `s.size() - 1` typed by the user and the reader's synthesized `size() - 1` give the same rows.

## Task 4: P92's two inferences, measured
**(a) `s.c_seq()` inside the macros' `__typeof__` copies [R].** `P/probes/t4a.cpp` (contract: `cerastes_seq_concat(s.c_seq(), c)`, `_take(s.c_seq(), 1)`, `_at(s.c_seq(), 0)` in `requires` and `ensures` of a `pure` function with a class parameter) and `t4b.cpp` (each in a `pure` body): `cerastes-fe` (the annotation passes, `V=v1 P/fe.sh --c++20 ...`) exits 0 with **no output** (`P/t4_t4a.fe.out`, `t4_t4b.fe.out`: 0 lines). So today's R4a pass (`spec_call_in_code`, `annotation_checks.cpp:3626`) does **not** report a member call inside the `typeof` copy; the pass names spec functions by the list `is_spec_name` (`old owns reads live forall owns_range reads_range owns_block`, `annotation_checks.cpp:229`) and the `cerastes_*_` routines, and `c_seq` is neither (P92's inference 5, that R4a would report it, is not borne out: the pass reports nothing here; [I] the reason is that `c_seq` is not a spec name). Control (the pass runs): `t4d.cpp`, `cerastes_seq_len(...)` in ordinary code: `error: specification function "cerastes_seq_len_" cannot be called from ordinary code`. `verify` on t4a/t4b stops earlier at the reader's refusal of a `pure` function that takes a struct by value (the class), same for V0 (`today/v1/t4a.out` line 4). `t4c.cpp` (the macros over `cerastes::seq<int>(7).c_seq()` in an ordinary function's `ensures`): `error: this version cannot check this part of an annotation: an expression of kind enk_temp_init` at the construction, in V0 and V1 alike: it is the construction, not the member call.
**(b) The real header's templates are exempt from the reader's template refusal [R].** There is no option: the header's path is compiled in (`CERASTES_TOOL_INCLUDE_DIR`, `verify_main.cpp:509`, `:661`; `CERASTES_SOURCE_INCLUDE_DIR`, `annotation_checks.cpp:1711`; no `--cerastes_header`). To measure it I byte-patched **a copy** of the frozen binary (`P/patched/cerastes`: the one 75-byte string `<worktree>/include` replaced by `/tmp/////.../scratchpad/hi/include`, same length, slashes as padding) and put V1's full header there as `cerastes.h` (a one-file directory in the harness scratchpad). With it, `P/patched/cerastes verify P/probes/t4e.cpp --cerastes_verify_selftest=silicon_timeout` (a plain function, `#include <cerastes.h>`) ends at the hook's own "cerastes: error: Silicon did not finish within 0 seconds (--timeout)": no `unsupported_declaration: a template` and no `variable template` refusal for the class template, its member templates, `same_`, `integer_` and its 16 explicit specializations, and the `requires` clauses. The other probes under the patched tool give only the expected refusals of the class's own uses (`t4a`, `p13_forms`: "a pure function ... takes or returns a struct by value"; `g1_local`: the ghost-local error; `g3_assign`: the ghost-statement shape error). The wrapper (not the real header) gets the refusals (P92 §2), as expected: [R] the predicate `is_system_file` is true for the canonical header path (`verify_config.cpp:154`).

## Recommendation
1. **Adopt V1.** Row 1 of the P92 table, amended: "every use is a constructor call (a construction, a conversion from `cerastes_seq(T)`, **a copy**), a member call, an operator call (**`operator=` included**), and no null constant converts; a copy names the header's copy constructor." The "trivial copy that names its routine" of the plan is not what V1 gives (the copy is a call of a user-provided constructor, not a trivial copy), but it is the stronger statement the plan's wording wanted: every copy names a routine, and the reader never depends on `constant.expr`. **No member needs to become a free function.**
2. The reader work V1 adds beyond P92 (section 1.4): the `dik_class_result_via_ctor` kind, the `enk_temp_init` + copy-constructor argument shape and `eok_reference_to`, an `operator=` call as the ghost assignment (three places), and (as for V0) the annotation-expression checker accepting `enk_temp_init`. Refuse every other shape (a `ck_aggregate` of the class type, a `ref_cast`-argument move constructor, a reference to the class anywhere else, a user `operator=`) with `internal error` or a refusal, never read.
3. If the owner prefers a header without declared copy members: V0 with the five value-forwarding shapes plus `ck_aggregate`-with-`.expr` (P92's table), whose `.expr` I could not make fail (Task 2); V2 gives no gain.
4. For the twins of Task 3: use `back_b`-style (one `conversion` error) and `back_d`-style (one `overflow` error) programs, each `error <category> @ line`; the lemma's conversion row sits at the lemma's line.
5. Class block (formatted with the pinned `clang-format 23.1.3` and `include/.clang-format`, `diff` against `include/cerastes.h`: 0 lines removed, the block inserted before "// Ghost code (decision 0074 items 13 to 18)"): `P/class-block-v1.txt` (92 lines) and the whole header `P/final/cerastes.formatted.h`; its text:

```cpp
// The C++ spelling of a ghost sequence (decision 0074 item 12): `cerastes::seq<T>`, `T` as for `cerastes_seq(T)`.  Every member is declared and
// never defined, and means the C operation of the same name: the front end reads each by its routine and reads the class as the sequence type, so
// a function over it compiles to the same Viper as the C spelling.  No sequence is ever evaluated by a compiled program (a `pure` function's body
// is never called), so only the declarations are needed.  Every parameter and result is a sequence or an integer by value, except in the copy
// constructor and the copy assignment (they take a reference, as C++ requires): they are declared, never defaulted, so that every copy of a
// sequence is a call that names a routine of this header, and no move member is declared, so that the copy ones serve every copy.  The element
// constructor takes integers and nothing else (not a sequence of either spelling, not a pointer, not a null constant) and is `explicit`; the only
// implicit conversion is from `cerastes_seq(T)`, and the only conversion out is the member `c_seq()`.
#if defined(__cplusplus) && __cplusplus >= 202002L
namespace cerastes {
namespace detail_ {
template <class A, class B>
inline constexpr bool same_ = false;
template <class A>
inline constexpr bool same_<A, A> = true;
// the integer types a sequence's element constructor takes (a reserved name: no standard header may be included here)
template <class U>
inline constexpr bool integer_ = false;
template <>
inline constexpr bool integer_<bool> = true;
template <>
inline constexpr bool integer_<char> = true;
template <>
inline constexpr bool integer_<signed char> = true;
template <>
inline constexpr bool integer_<unsigned char> = true;
template <>
inline constexpr bool integer_<wchar_t> = true;
template <>
inline constexpr bool integer_<char8_t> = true;
template <>
inline constexpr bool integer_<char16_t> = true;
template <>
inline constexpr bool integer_<char32_t> = true;
template <>
inline constexpr bool integer_<short> = true;
template <>
inline constexpr bool integer_<unsigned short> = true;
template <>
inline constexpr bool integer_<int> = true;
template <>
inline constexpr bool integer_<unsigned> = true;
template <>
inline constexpr bool integer_<long> = true;
template <>
inline constexpr bool integer_<unsigned long> = true;
template <>
inline constexpr bool integer_<long long> = true;
template <>
inline constexpr bool integer_<unsigned long long> = true;
// the type of `cerastes_seq(T)`
template <class T>
using c_seq_t_ = T (*)(::cerastes_seq_tag_*);
} // namespace detail_

template <class T>
class seq
{
public:
    seq() noexcept;
    seq(const seq& other) noexcept;
    seq& operator=(const seq& other) noexcept;
    template <class... U>
        requires(sizeof...(U) >= 1 && (detail_::integer_<U> && ...))
    explicit seq(U... elements) noexcept;
    // the one implicit conversion in: exactly `cerastes_seq(T)`, never a null constant (a template parameter deduced from the argument)
    template <class P>
        requires(detail_::same_<P, detail_::c_seq_t_<T>>)
    seq(P sequence) noexcept;
    detail_::c_seq_t_<T> c_seq() const noexcept;
    decltype(sizeof 0) size() const noexcept;
    bool empty() const noexcept;
    template <class I>
        requires(detail_::integer_<I>)
    T operator[](I index) const noexcept;
    T front() const noexcept;
    T back() const noexcept;
    template <class N>
        requires(detail_::integer_<N>)
    seq first(N count) const noexcept;
    template <class N>
        requires(detail_::integer_<N>)
    seq last(N count) const noexcept;
    template <class I, class J>
        requires(detail_::integer_<I> && detail_::integer_<J>)
    seq subseq(I from, J to) const noexcept;
    seq operator+(seq other) const noexcept;
    bool operator==(seq other) const noexcept;
};
} // namespace cerastes
#endif

```

Two changes against P92's block, nothing else: the two copy members (lines 61 and 62), and the header comment (the sentence "no reference stands in the interface" becomes "... except in the copy constructor and the copy assignment (they take a reference, as C++ requires) ...").

## For the orchestrator
- **Decision needed:** V1 adds references to the class's interface (the copy members), which P92's briefing had ruled out; they cannot be avoided for a copy constructor. If the orchestrator wants P92's table kept literally, V0 stands and Task 2's fall-back applies.
- Not investigated (no time/need): why `ens_a.c` reports the ensures-line row only when the body has none; behaviour of the `sub`/`first` C twins beyond the cases above; the reader's refusal of class locals/members/globals (P92 §5, unchanged).
- Windows/macOS: not run (Linux workstation only).

## Files and processes
`build/m4.5f3/s6/p92b/`: `mkvar.py` (variants `v0 v1 v1m v2 v2p v3 v4`, directories of the same names; `vf` = the final), `fe.sh` (`V=<v>`), `all.sh`, `sx.py`, `today.sh`, `native.sh`, `null.sh`, `probes/` (copies of P92's plus `p13_forms`, `p14_expr`, `g1_local`, `g2_lemma`, `g3_assign`, `t4a`..`t4e`), `il/<v>/`, `sxo/`, `out/`, `today/`, `nullout/`, `native/`, `t3/` (Task 3 programs and kept Viper), `patched/cerastes` (byte-patched copy of the frozen binary, 99 MB: delete after the session), `final/`, `class-block-v1.txt`. Outside `p92b/`: `/tmp/claude-1000/s/363616074010/scratchpad/hi/include/cerastes.h` (the patched tool's header, 100 KB) and `rep_head.md` there (report assembly); both deletable. No process of mine is left running (the `java`/`z3` seen in `ps` belong to the `m4.5f3-audit` worktree).
