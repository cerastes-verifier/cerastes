# il-analyst-p92 report 1 (probe P92, the IL of `cerastes::seq<int>`): the header draft and the table so far

Written 2026-12-15 ~13:00 UTC. All files under `build/m4.5f3/s6/p92/` (call it `P/`). [R] = read in output I produced this session; [I] = inferred.

## Outcome so far

**Row 1 of the plan's P92 table applies, with one amendment the orchestrator must see (copies).** Every construction is a
`dik_constructor` naming its routine, every member and operator is an `eok_dot_member_call` whose first operand is an
`enk_routine` naming the member, no null constant converts (18 uses, g++, clang++ and EDG agree), and the reader can tie every
temporary to a sequence. **But a trivial copy does not "name its routine"**: EDG never records a call of the copy constructor or
of `operator=`; a copy is one of four value-forwarding shapes (section D). The reader must read those shapes by positive
identification (they carry the sequence operand inside the node). I judge that row 1, not row 2 ("a temporary or reference the
reader cannot tie to a sequence"), still applies, because every one of the shapes holds the source sequence expression as an
operand [R]; but this is a judgement for the orchestrator (the plan's wording says copy "names its routine").
No member needs to become a free function. No STOP (positive identification exists, section C).

## A. How EDG reads my header as `<cerastes.h>` (needed by the edg-backend)

- A **full copy** of the header at another path cannot be read as `<cerastes.h>`: the front end's macro guard rejects it
  ([R] `scripts/cerastes-fe.sh --c++20 -I P --il_display` ... with my copy gives `error: the macro "CERASTES_H" cannot be defined here: the annotations and <cerastes.h> depend on it (decision 0008)`,
  `P/probes/c1.il` earlier run); the guard and `seq_shape`/`real_cerastes_header()` identify the header by the physical path
  (`CERASTES_SOURCE_INCLUDE_DIR/cerastes.h`, `src/backend/annotation_checks.cpp:1709`, `src/backend/encode.cpp:4655`).
  Also `scripts/cerastes-fe.sh`'s `-I` loses to the script's `--sys_include=include` for `<cerastes.h>`.
- What I do instead: `P/inc/cerastes.h` = `#include "<abs>/include/cerastes.h"` followed by the class block of `P/cerastes.h`
  (`P/mkwrap.py`); `P/fe.sh` puts `P/inc` first as `--sys_include`. The C part keeps its true identity; the class is in the wrapper file
  ([R] seq-number table: `cerastes.h` (wrapper) lines 48 ff, `include/cerastes.h` first=3 last=248, `P/probes/p9_emptyarg.il:30956` ff).
  Consequence: the class's own declarations are in a non-header file. For the final text the class is in `include/cerastes.h`
  itself, so every "declared in the header" test is by that path.
- `unshare -rm` (bind-mount my header over `include/`) is refused: `unshare: write failed /proc/self/uid_map: Operation not permitted` [R].
  So for **today's reader** (`build/cerastes verify`, compile-time include dir) I can only use the wrapper, and today's reader refuses the wrapper's own templates
  as `unsupported_declaration: a template is not supported` (header lines 11..66 of the wrapper) [R `P/today/p1_construct.out`]; those lines are an artifact
  of the wrapper (the real header's templates are exempt as a system file) and I filter them out below.

## B. The draft header (Task 1): `P/cerastes.h` (class block: from "// The C++ spelling of a ghost sequence" to the `#endif` before "// Ghost code")

```cpp
#if defined(__cplusplus) && __cplusplus >= 202002L
namespace cerastes {
namespace detail_ {
template <class A, class B> inline constexpr bool same_ = false;
template <class A> inline constexpr bool same_<A, A> = true;
template <class U> inline constexpr bool integer_ = false;            // + 16 explicit specializations: bool char signed char unsigned char wchar_t
template <> inline constexpr bool integer_<bool> = true;              //   char8_t char16_t char32_t short unsigned short int unsigned long long long ...
/* ... */
template <class T> using c_seq_t_ = T (*)(::cerastes_seq_tag_*);
} // namespace detail_
template <class T> class seq {
public:
    seq() noexcept;
    template <class... U> requires(sizeof...(U) >= 1 && (detail_::integer_<U> && ...)) explicit seq(U... elements) noexcept;
    template <class P> requires(detail_::same_<P, detail_::c_seq_t_<T>>) seq(P sequence) noexcept;   // the one implicit conversion in
    detail_::c_seq_t_<T> c_seq() const noexcept;                                                      // the conversion out
    decltype(sizeof 0) size() const noexcept;   bool empty() const noexcept;
    template <class I> requires(detail_::integer_<I>) T operator[](I index) const noexcept;
    T front() const noexcept;  T back() const noexcept;
    template <class N> requires(detail_::integer_<N>) seq first(N count) const noexcept;
    template <class N> requires(detail_::integer_<N>) seq last(N count) const noexcept;
    template <class I, class J> requires(detail_::integer_<I> && detail_::integer_<J>) seq subseq(I from, J to) const noexcept;
    seq operator+(seq other) const noexcept;   bool operator==(seq other) const noexcept;
};
} // namespace cerastes
#endif
```
(the full text is in `P/cerastes.h`; no standard header is included; `wchar_t` and `char8_t` are language keywords in C++20.)

Design decisions (for the orchestrator to confirm):
1. **`i`, `n`, `j` are member-template parameters of any integer type, not `size_t`** [decision]. Why: item 6 (the length is the mathematical
   length; the index and count of `_at/_take/_drop` are integers read by the rows). With `decltype(sizeof 0)` parameters EDG puts an
   `eok_cast` to `unsigned long` around every argument of another type (`s[i]` with `int i`: `P/out/p3_members.txt`, function `m_index_int` before
   the change: `enk_operation operation.kind=eok_cast ... type=<unsigned long> compiler_generated=TRUE`; a literal `s[0]` becomes a folded constant `integer_value=0UL orig_type=int` with the cast kept under `.expr`),
   so the reader would have to peel an implicit conversion the C spelling does not have. With the template parameter the argument reaches the call unchanged
   [R] `P/out/p3_members.txt` `m_index_int`: operands `enk_routine operator[]` (`type=<int (*)(int) const noexcept>`), the object, `enk_variable i` of `<int>`. The cost: each of `operator[]`, `first`, `last`, `subseq` is a member
   function template (like the constructors, which must be templates anyway).
2. **The element constructor takes only integer types** (`detail_::integer_<U>`: the 16 integer types incl. `bool`, `wchar_t`, `char8_t`), not just "no sequence and no pointer": stricter than item 12's text, which it implies (a sequence class, a function pointer and `nullptr_t` are not in the list; an enumeration and a floating type are refused natively too).
   No `__is_integral` (g++ 15.2 has no such built-in: measured `g++:NO clang++:ok FE:ok`), no standard header. Elements are converted to `T` by the reader (the argument node is the original expression: `seq<int>(x, y, z)` with `char, long long, unsigned` keeps their types in the call: `P/out/p1_construct.txt` `k_mixed`).
3. **The implicit conversion in is a constrained template** `seq(P)` with `P` exactly `T (*)(cerastes_seq_tag_*)`: this is what keeps every null constant out (a non-template `seq(T (*)(tag*))` would accept `nullptr`, `0`, `NULL`).
4. **No class-level `requires` on `T`** (I tried it: `seq<bool>`, `seq<int*>`, `seq<E>`, `seq<const int>` then fail natively and in EDG with "template constraint not satisfied", file `P/cerastes.h.withclassreq`). Without it they compile and the reader refuses them with the tag `sequence` as for `cerastes_seq(bool)`, which keeps item 12 as written. Say if you prefer the constraint (a native error is stricter, but the user sees a compiler's text, not a cerastes tag; it also makes the P92 refusal tests for `bool`/pointer element types front-end errors).
5. Members `const noexcept`, everything by value (`T operator[]`, `seq first(...)`); the implicit `this` is the only pointer/reference in the interface. Copy, move and assignment are the implicit trivial ones (the class is empty: `size 1`, `is_empty_class=TRUE`, `no_proper_data=TRUE`, [R] `P/probes/p9_emptyarg.il` class block `type@...: cerastes::seq<int>`, no data member, so no native warning has a member to warn about).
6. `operator==` and `operator+` are members taking `seq` by value (no friends, no g++ warning). `s != t`, `t == s` (mixed) are C++20 rewrites of the member `==` (section D).

**Native check [R]**: `P/probes/native_all.cpp` (every member, the conversions both ways, `CERASTES_PURE` bodies, `CERASTES_REQUIRES/ENSURES/DECREASES` erased by `-U__CERASTES__`, a getter with `cerastes_unfolding`, a `main`) compiles, links and runs (exit 0) with
`g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0` and `Ubuntu clang version 23.0.0 (++20260621...)` under `-std=c++20 -Wall -Wextra -Wpedantic -Werror -U__CERASTES__` (the harness's `native_command` is `-Wall -Wextra -Werror -U__CERASTES__ -I include -I vlibc/include`, `scripts/run_tests.py:2165`; I added `-Wpedantic`), and also at `-O2`.
The same header compiles the C tests natively: `tests/annotations/{seq_,ghost_,lemma_}*.c` and `tests/memory/pred_seq_*.c` under `-std=c23 -Wall -Wextra -Wpedantic -Werror` with gcc and clang: all pass except `tests/annotations/lemma_file_scope_ghost.c` (a stray `;` after `CERASTES_LEMMA(...)`: `ISO C does not allow extra ';'`, not native-ok by design [I], unrelated to my block, which is under `#if __cplusplus >= 202002L`). `-std=c++17` sees no `cerastes::seq` (the `#if` works).

**Null constants [R] `P/out/null.txt`** (each a one-line file `P/probes/null/<name>.cpp`; same verdict from g++, clang++ and EDG): `f(NULL)`, `f(nullptr)`, `f(0)`, `f(0L)`, `f({1,2})`, `f({1})`, `s == nullptr`, `s == 0`, `nullptr == s`, `s != nullptr`, `s = nullptr`, `s = 0`, `seq<int> t = nullptr`, `seq<int> t = 0`, `seq<int> t(nullptr)`, `f(b ? s : nullptr)`: **all errors**. `f({})` is **accepted** everywhere: copy-list-init of the empty braces calls `seq()` (the default constructor is not explicit): the empty sequence. `seq<int> t(0)` is accepted: it is the element constructor with the element `0` (the sequence `[0]`), not a null constant. g++'s reason for `f(2-element list)`: `converting to 'cerastes::seq<int>' from initializer list would use explicit constructor` [R].
In EDG the empty-braces argument is `enk_temp_init` over a `dik_constructor` of the default constructor with `is_braced_initializer=TRUE value_initialization=TRUE` (`P/out/p9_emptyarg.txt`, `e1`); `return {};` is a bare `dik_constructor` ... `is_braced_initializer=TRUE value_initialization=TRUE` in `return_dynamic_init` (`k_bracelist`, `P/out/p1_construct.txt`).

## C. How a reader identifies the header's own routines and class positively [R]

Evidence file: `python3 P/ilx.py <il> --chain <name>` (reads `a_routine.assoc_template` and the `prototype_template` chain as `root_routine_of_template` does, `src/backend/annotation_il.h:251`):

- Class: `a_type` `kind=tk_class`, `is_template_class=TRUE`, its `extra_info` (`class-type-supplement`) holds `assoc_template` (the class template block, `kind=templk_class`) and `template_arg_list` (`type: int`, `explicitly_specified: TRUE`): `P/probes/p9_emptyarg.il:11049..11072` (`assoc_template` line 11069, `template_arg_list` 11070 to 11072). The primary-template test: the `assoc_template`'s `canonical_template`/`definition_template` is the template whose declaration position (`source_corresp.decl_position.seq`, resolved through the seq-number table) lies in `include/cerastes.h`, named `seq`, in namespace `cerastes` (the wrapper's seq range 3..248 resolves to `include/cerastes.h`, `P/probes/p9_emptyarg.il:30956` ff).
- **Refused lookalikes** and what tells them apart [R] (probe files `P/probes/ref/r*.cpp`, all accepted by EDG without error, i.e. only the reader can refuse them):
  | use | IL difference |
  |---|---|
  | a user's `other::seq<int>` (`r1_other_ns`) and `cerastes::seq2<int>` (`r2`) | the class template's `decl_position` resolves to the user file; (`seq2`: also another name) |
  | explicit specialization `template <> class cerastes::seq<long>` (`r3`) | class `a_type` has `is_specialized=TRUE` (`P/probes/ref/r3_explicit_spec.il:5219` `is_specialized:          TRUE`); its `assoc_template` is still the header's primary template, so the test must read `is_specialized` |
  | partial specialization `template <class T> class cerastes::seq<T*>` (`r4`) | the instance `seq<int*>`'s `assoc_template` is the user's partial-specialization template (`type: cerastes::seq<T#(1,1) *>`, `decl_position.seq 318` in the user file, `canonical_template` itself) |
  | a member with a body, `template <class T> size_t cerastes::seq<T>::size() const {...}` (`r5`) | the called routine has `defined=TRUE` (`P/probes/ref/r5_member_body.il:5293`) and its `decl_position` resolves to the user's file (`decl@r5_member_body.cpp:2`, `python3 P/ilx.py ... --routine size`); the header's own has `defined=FALSE storage_class=sc_extern` (`P/probes/p9_emptyarg.il` routine `size`) |
  | an explicit specialization of one member `template <> size_t seq<int>::size() const {...}` (`r5b`) | routine `is_specialized=TRUE defined=TRUE` (`P/probes/ref/r5b_member_spec.il:5313..5317`, decl in the user file) |
  | `seq<bool>`, `seq<int*>`, `seq<E>`, `seq<const int>` (`r6*`) | same class, template argument `bool` / pointer / enumeration / const: the reader's element-type test (as `seq_vtype`) |
  | class derived from `seq<int>`, `s.size()` on it (`r10`) | the object operand of the member call is `eok_lvalue_adjust` over `eok_base_class_cast` over `enk_variable` of type `d`: not a seq-typed operand |
  | a `seq<int>*`, `seq<int>&`, `const seq<int>&` (`r8`) | pointer/reference types (`eok_ref_indirect` of a `seq<int> &` variable, `enk_variable` of `seq<int> *`), not the class |
  | `seq<int>` as a global, member, local, `sizeof(seq<int>)`, `decltype`, `new`, array (`r7`, `r9`, `r12`) | the class type occurs where only a pure function parameter/result, a lemma parameter or a ghost local may; `sizeof`/`decltype` yield `enk_constant`/types. All accepted by EDG [R]; the reader refuses by place (as `sequence_place_text` does for `cerastes_seq(T)`) |
- A called member routine `r` (e.g. `size`): `special_kind` none/`sfk_operator`/`sfk_constructor`, `is_class_member=TRUE`, `parent_scope` = the instance class's scope, `is_template_function=TRUE`, `assoc_template` (kind `templk_member_function` for non-template members, `templk_function` for the member templates) and `root_routine_of_template` gives the prototype in `seq<T#(1,1)>` with `defined=FALSE`, `decl@cerastes.h:<line>` in the header [R `python3 P/ilx.py P/probes/p3_members.il --chain size` / `operator[]` / `operator==`]. The root routine's name, parameter count and explicit-ness tell which member (three constructors: `seq()`, `seq(U...)` explicit, `seq(P)` one function-pointer parameter).
- The compiler-generated copy and move constructors exist as routines with empty compiler-generated bodies (`function "seq"` regions at `P/probes/p2_copies.il:49404` and `:50438`, `compiler_generated=TRUE`, `defined` TRUE) and are never named by a call [R]: a declaration walk over the instance's routines must skip them (or refuse).

## D. The IL table, uses 1 to 6 (condensed views: `P/out/<probe>.txt`, `L<n>` = raw line of `P/probes/<probe>.il`; abridged)

**D1 construction (`p1_construct`).** All are `return_dynamic_init` / `stmk_init` `dynamic-init kind=dik_constructor routine=<seq>`:
`seq<int>()`: `dik_constructor ... is_explicit_cast=TRUE ... value_initialization=TRUE`, no args, routine = the default constructor (`void () noexcept`, `special_kind=sfk_constructor`); `seq<int>{}` the same plus `is_braced_initializer=TRUE`;
`seq<int>(1)`: `dik_constructor routine=seq` (type `void (int) noexcept`, `is_explicit_constructor=TRUE`) with `.args` = `enk_constant ck_integer integer_value=1`; `seq<int>{1,2,3}`: one `dik_constructor` with three args (routine type `void (int, int, int)`, an instance per argument list); `seq<int>(x, y, z)`: args are the original `enk_variable`s of `<char>`, `<long long>`, `<unsigned int>`, routine type `void (char, long long, unsigned int)` [R `P/out/p1_construct.txt`, functions `k_one`, `k_list3`, `k_mixed`]; `seq<char>(65)`: routine type `void (int)` of the `seq<char>` instance, arg `ck_integer 65` of type `<int>` (the conversion to `char` is not in the IL: the reader makes it, with the row) [R `k_char`].
In a call argument or contract the same dynamic-init sits under an `enk_temp_init` (`has_temporary_lifetime=TRUE`; e.g. `c_prvalue_ctor`, `P/out/p2_copies.txt`).
Identification: `dik_constructor` whose `routine` is an instance of one of the three header constructors (section C) and whose class is a primary-template instance. C meaning: `seq()` = `cerastes_seq_empty(T)`, `seq(e1..en)` = `cerastes_seq_of(T, e1..en)`.

**D2 copies (`p2_copies`, `p7_copyforms`, `p8_fold`).** A copy is never a call. Observed value-forwarding shapes, each carrying the source expression:
 (a) a by-value argument or operand that is a variable: plain `enk_variable` of the class type, *not* `is_lvalue` (`c_lvalue`; the `t` of `s + t`, `m_plus`);
 (b) an argument/initializer that is `enk_constant` of `ck_aggregate` with the source in `.expr` (the `constant` block has `expr`; **front-end-use-only field, il_def.h:4782**): appears for `p + p` (second operand), a `const` local copied (`f3`, `f5` in `p8_fold`), and a local initialized from another variable (`dik_constant` with the aggregate: `r_local`, `P/out/p2_copies.txt:183..`; `a_local_init_param` in `p7_copyforms`); `.expr` was the variable (`enk_variable`) or `eok_lvalue_adjust` over a `const` variable in every case I saw [R `P/out/p7_copyforms.txt`, `P/out/p8_fold.txt`]; **the reader must refuse a `ck_aggregate` of the class type whose `.expr` is null or not one of these** (`local_expr_ref` can leave it null, il_def.h:5006 ff);
 (c) `return s;` / `return u;` of an lvalue: `return_dynamic_init kind=dik_constant` with a `ck_aggregate` whose `.expr` is `eok_ref_cast` (`compiler_generated`, `is_reference_cast=TRUE`) over the lvalue `enk_variable` (`r_param`, `P/out/p2_copies.txt:83..`);
 (d) a conditional arm that has to be a temporary: `enk_temp_init` of `dik_expression` over the variable (`r_cond_empty`: `b ? s : seq<int>()`); the other arm is the `dik_constructor` default construction;
 (e) an assignment `g1 = g2` / `g0 = g0 + g1`: **`enk_operation` `eok_assign`** of the class type (`is_lvalue`, `result_is_not_used`, `eval_right_to_left`) with operands = the lvalue variable and the value expression: **no call of `operator=`** (`P/out/p6_ghost.txt:135`, `:147`, `:153`: `expr-node type=<cerastes::seq<int>> is_lvalue=TRUE result_is_not_used=TRUE kind=enk_operation operation.kind=eok_assign operation.type_kind=tk_struct`, source lines 29 to 31 of `p6_ghost.cpp`).
 `return s + t;`, `return s.first(n);`, `b ? s : t`: `return_dynamic_init kind=dik_expression` over the `eok_dot_member_call` / `eok_question` (arms plain `enk_variable`s) [R `r_plus`, `r_cond`, `r_cond_prvalue`]. A prvalue member-call result passed on is the call node itself as the argument (`c_prvalue_call`, `c_prvalue_plus`); a getter application is the `eok_call` node itself (`P/out/p10_getter_arg.txt`, `attrs`).
 Identification: the reader looks through exactly: `enk_variable` (class type), `enk_constant ck_aggregate` with `.expr`, `eok_lvalue_adjust`, `eok_class_rvalue_adjust`, `eok_ref_cast` (`compiler_generated`), `enk_temp_init` + `dik_expression`/`dik_constant`, to a sequence-typed operand; anything else is refused. C meaning: the identity.

**D3 members and operators (`p3_members`).** Every one is `enk_operation operation.kind=eok_dot_member_call`; operands (in order): the `enk_routine` node naming the member (its type e.g. `unsigned long (*)() const noexcept`), the object expression, then the arguments.
 - Object operand: an lvalue sequence: `eok_lvalue_adjust` (`compiler_generated`, `type=<const cerastes::seq<int>>`, `is_lvalue`) over `enk_variable`; a prvalue sequence (`(s + t).first(2)`, `s.first(2)[0]`): **`eok_class_rvalue_adjust`** (`compiler_generated`) directly over the inner `eok_dot_member_call`, **no temporary variable and no `enk_temp_init`** (`m_chain1`, `m_chain2`, `m_chain3`, `P/out/p3_members.txt`; `(s + t)` shows `is_parenthesized=TRUE`); a constructed object: `enk_temp_init` (the object of `seq<int>(1).size()` not probed separately, [I] same).
 - `size()` = `cerastes_seq_len`; `empty()`, `front()`, `back()` have no arguments; `s[i]`: `operator[]` routine, argument `i` unchanged (variant B); `first(n)`, `last(n)`, `subseq(i, j)`: arguments unchanged (`m_first_int`, `m_last`, `m_subseq`); `s + t`: `operator+`, argument the second operand (a variable, plain; a prvalue as above).
 - `s == t`: `eok_dot_member_call` of `operator==` with the right operand as the argument. `s != t`: **`eok_not` over a `compiler_generated` `eok_dot_member_call` of `operator==`** (`m_ne`, `P/out/p3_members.txt:203..`). Mixed spellings (`t == s` with `t` a `cerastes_seq(int)`): `compiler_generated` call of the member `==` on `s` with **`eval_right_to_left=TRUE`**, the C value converted in an `enk_temp_init` (`m_eq_mixed_lhs`, `P/out/p3_members.txt:237..`): a reversed candidate, operands swapped, so the reader must restore source order if it ever matters ([I] `==` is symmetric; for "exactly the same VIR" the reader swaps them back when `eval_right_to_left` is set on a `compiler_generated` call). `!=` with a mixed left operand: `eok_not` over that reversed call (`m_ne_mixed_lhs`).
 - Meanings per item 12; `first(n)` = `_take`; `last(n)` and `subseq` are reader-side compositions with the extra rows (the IL gives only the call).

**D4 conversions (`p4_conv`).** In: `enk_temp_init` of `dik_constructor routine=<seq>` (the conversion constructor instance, routine type `void (int (*)(cerastes_seq_tag_ *)) noexcept`, one parameter of the `cerastes_seq(int)` type, not explicit) with the C value as `.args`, in an argument (`v_arg_in`), an operand of `+`/`==` (`v_plus_in`, `m_eq_mixed_rhs`), a return (`v_ret_in`: the temp directly in `.expr`), an initializer (`v_init_in`: `dik_constructor` with the variable), an explicit `seq<int>(c)` / `seq<int>{c}` (`v_cast_in`, `v_cast_in_brace`: `dik_constructor ... is_explicit_cast=TRUE` over the same routine) [R `P/out/p4_conv.txt`]. Out: `eok_dot_member_call` of `c_seq` (type `int (*(*)() const noexcept)(cerastes_seq_tag_ *)`), result of type `int (*)(cerastes_seq_tag_ *)`: as the argument of the C operations (`v_out_len`: under the macro's own `eok_cast` to `cerastes_seq_any_` inside `cerastes_seq_len_`, `v_out_at`, `v_c_concat`, `v_c_with_class_arm`) and of a C-spelling pure function (`v_out_arg`, `v_out_ret`) [R]. Both are identities in the VIR.
 Note for the edg-backend [I]: `cerastes_seq_concat(s.c_seq(), c)` puts the member call inside the macro's `__typeof__(1 ? (a) : (b))` copy (record 0074 item 2's R4a typeof scan reports a routine node there): a `c_seq()` call inside a typeof copy is a case the typeof excusal rule does not list; the plan's design does not need it (the user writes `s + t`), but a mixed C/C++ file may write it.

**D5 getters (`p5_getter`, `p10_getter_arg`).** A getter whose value is the class: its body `cerastes_unfolding(P, c ? seq<int>() : seq<int>(v) + g(p->next))`: `eok_comma` over `cerastes_unfolding_` and the value `enk_temp_init` (`master_entry`) of `dik_expression` over `eok_question` whose arms are `enk_temp_init`s (`dik_constructor` default; `dik_expression` over `operator+`) [R `P/out/p5_getter.txt`, `node_values`]. In an `ensures`: `node_values(r) == seq<int>(value) + cerastes_old_value(node_values(rest))` is `eok_land` ... `eok_dot_member_call` of `operator==` with object `eok_class_rvalue_adjust` over the `eok_call` of the getter and argument the `operator+` call whose object is `eok_class_rvalue_adjust` over `enk_temp_init`/`dik_constructor`, **and argument `eok_indirect` of type `<cerastes::seq<int>>` over `eok_cast` to `cerastes::seq<int> *` over `eok_call` of `cerastes_old_value_` (type `const void *(*)(...) noexcept`) with the getter call as its argument**: exactly the C spelling's shape, only the type is the class [R `P/out/p5_getter.attrs.txt` and `P/out/p10_getter_arg.attrs.txt`, `L68871`-style nodes]. A getter application as a by-value argument of a pure function: the `eok_call` node itself (`sum(node_values(n))`, `p10_getter_arg`). A getter in `decreases node_values(n).size()`: `eok_dot_member_call size` over `eok_class_rvalue_adjust` of the getter call.
 **`cerastes::old(g(p))`** (the C++ function template): the argument is bound to `const seq<int> &`: `eok_call old` with operand `eok_reference_to` (`compiler_generated`) over `eok_lvalue_adjust` over **`enk_temp_init` `is_lvalue=TRUE` of `dik_expression` over the getter call**, its result `eok_ref_indirect` -> `eok_lvalue_adjust` as the by-value argument [R `P/out/p5_getter.attrs.txt`, the second `ensures`]. That is a reference bound to a temporary: the reader cannot tie it to `cerastes_old_value`'s entry-value reading and **should refuse it**; item 12 does not need it (`cerastes_old_value` is the C spelling in both languages, `doc/.../annotations.adoc:953`). [recommendation]

**D6 ghost local, lemma parameter, ghost call (`p6_ghost`).** After the fork series the ghost statements are plain statements in the function body: a ghost local initializer is `stmk_decl` + `stmk_init` with `dynamic-init variable=<g> kind=dik_constructor` (from `seq<int>(1)`, `seq<int>{k, 2}`, `{}`, `seq<int>()`), `dik_expression` over `operator+` (`g0 + g1`; the second operand is `enk_constant ck_aggregate` with `.expr` the variable: shape (b)), `dik_constant ck_aggregate` over a variable (`g3 = g2`), `dik_expression` (`g2.first(1)`, `mk(k)`), `eok_question` with plain variable arms (`k > 0 ? g0 : g1`); ghost assignments `eok_assign` (D2 e); a lemma call: `eok_call` of the lemma routine with the argument either `enk_variable` (`lem(g2)`), `eok_dot_member_call first` (`lem(g2.first(1))`), or `enk_temp_init` `dik_constructor` (`lem(seq<int>(7))`), with `lem2(g0, g1 + g2)` a variable then the `operator+` call [R `P/out/p6_ghost.txt`, function `use`]. A lemma parameter of the class type is an ordinary `param` of `<cerastes::seq<int>>` (by value, no reference).
 No compiler temporary `a_variable` appears in any function region [R: a scan of the blocks of kind `variable` in the function regions of p2, p3, p4, p9, p10 finds only parameters and the programs' own named locals, `P/classes.py`-style scan in report 2's tools]; temporaries are `enk_temp_init` expression nodes with a `dynamic-init has_temporary_lifetime=TRUE`.

## E. Today's reader (item 9), no Silicon, `P/today/<probe>.out` [R]
(`today.sh`: the include is replaced by the wrapper; lines of the wrapper's own templates filtered out.)
- p1, p2, p3, p4, p6 pure functions: every signature fails first: `unsupported_declaration: a pure function or predicate that takes or returns a struct by value (a read `pure` function takes and returns scalars: M8, decisions 0044 item 4 and 0062 item 1)` at each function's line; no body is read.
- p6 lemma parameters (`p6_ghost.cpp` lines 7, 13): `unsupported_declaration: the type "cerastes::seq<int> (a struct used as a value outside a call argument, a return, a copy or a member access: M8, decision 0044 item 15)"`; ghost locals (lines 20..): `error #cerastes-ghost: the ghost local "g0" of the type cerastes::seq<int> (a ghost local is an integer, not a `bool` or an enumeration, or a `cerastes_seq(T)`; ...`.
- p5 (getter + contracts): the front end's annotation check stops first: `error: this version cannot check this part of an annotation: an expression of kind enk_temp_init` (tag `unsupported_annotation_expression`) at the `seq<int>(value)` temporary in the `ensures` lines 17 and 27.
- Item 9 is only partly isolated; the remaining isolated probes are in progress (report 2).

## F. Things for the orchestrator
1. The copy-shape judgement (outcome section).
2. The i/n/j design (member templates) and the integer-only element constructor (B 1, 2); the class-level `requires` alternative (B 4).
3. The reverse-operand shape for mixed `==` (D3) and the `ck_aggregate`-with-`.expr` copy (D2 b): both are positive shapes the reader must build rules for.
4. For the edg-backend: today's reader refuses the wrapper's templates (A); the final text in `include/cerastes.h` is exempt as the real header is a system file ([I]: `is_system_file` returns true for `c == cerastes_header`, `src/backend/verify_config.cpp:148`). Whether the system-file exemption also skips the header's own `requires` clauses, partial/explicit variable-template specializations and member templates in the declaration walk is not measurable without the real path: first thing to test in Part X.
