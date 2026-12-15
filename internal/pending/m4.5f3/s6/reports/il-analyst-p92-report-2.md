# il-analyst-p92 report 2 (final): the IL of `cerastes::seq<int>`, the header, the table

2026-12-15 13:10 UTC. Files under `build/m4.5f3/s6/p92/` (`P/`); nothing outside it was touched (`git status` shows only `src/backend/encode.cpp`, which is the edg-backend's). [R] = read in output I produced; [I] = inferred. Report 1 (`il-analyst-p92-report-1.md`) has the first draft of sections A to E; this report supersedes its line references (everything was regenerated with the final header: `P/all.sh`).

## Outcome

**Row 1 of the plan's P92 table applies: item 12 as written, the table below listing the shapes. No member needs to become a free function. A positive identification exists (section C): no STOP.** One amendment the orchestrator must accept or rule on: **a trivial copy of the class does not "name its routine".** EDG never records a call of the implicit copy/move constructor or of `operator=`; a copy is one of five value-forwarding node shapes (D2) that each carry the source sequence expression as an operand, so the reader can tie every copy to a sequence, which is what row 1 and row 2 are about; I read that as row 1 with a longer list of shapes, but the plan's wording ("a trivial copy that names its routine") does not hold literally [I judgement, evidence D2]. Everything else in the row holds [R]: every construction is a `dik_constructor` naming a header constructor, every member and operator is an `eok_dot_member_call` naming the member, and no null constant converts (18 uses, all three compilers agree).

## 1. The header (final candidate), Task 1

`P/cerastes.h` = `include/cerastes.h` plus **72 added lines and no changed line** (`diff P/cerastes.h.orig P/cerastes.h`: 0 lines removed [R]), inserted before "// Ghost code (decision 0074 items 13 to 18)". The block alone: `P/class-block.txt` (formatted by the pinned clang-format 23.1.3 with `include/.clang-format`: `P/fmt/`; the unformatted draft is `P/cerastes.h.preformat`). Text:

```cpp
// (five comment lines: the C++ spelling, by value, never defined, constructor takes integers, one conversion in, one out; see P/class-block.txt)
#if defined(__cplusplus) && __cplusplus >= 202002L
namespace cerastes {
namespace detail_ {
template <class A, class B>
inline constexpr bool same_ = false;
template <class A>
inline constexpr bool same_<A, A> = true;
template <class U>
inline constexpr bool integer_ = false;
template <>
inline constexpr bool integer_<bool> = true;    // and the same line for: char, signed char, unsigned char, wchar_t, char8_t, char16_t,
                                                //   char32_t, short, unsigned short, int, unsigned, long, unsigned long, long long, unsigned long long
template <class T>
using c_seq_t_ = T (*)(::cerastes_seq_tag_*);
} // namespace detail_

template <class T>
class seq
{
public:
    seq() noexcept;
    template <class... U>
        requires(sizeof...(U) >= 1 && (detail_::integer_<U> && ...))
    explicit seq(U... elements) noexcept;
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

Decisions (the orchestrator confirms or overrules; each is a one-line change in the header):
1. **`i`, `n`, `j`: member-template parameters of any integer type, not `size_t`.** With `decltype(sizeof 0)` parameters EDG wraps every non-`size_t` argument in a compiler-generated `eok_cast` to `unsigned long` (and folds a literal to `integer_value=0UL orig_type=int` with the cast under `.expr`), an implicit conversion the C spelling `cerastes_seq_at(s, i)` never has (its arguments pass through `...`): the reader would peel a conversion and decide what it means for item 6 (index/count are integers, length is mathematical). With template parameters the argument reaches the call node unchanged [R `P/out/p3_members.txt` `m_index_int`: operands `enk_routine operator[]` of type `int (*)(int) const noexcept`, the object, `enk_variable i` `<int>`; the `size_t` variant is `P/cerastes.h.varA`, whose IL had `eok_cast ... type=<unsigned long> compiler_generated=TRUE` around `i`]. Cost: `operator[]`, `first`, `last`, `subseq` are member function templates, like the constructors.
2. **The element constructor accepts exactly the 16 integer types** (`integer_<U>`; `bool`, `wchar_t`, `char8_t` included), a stricter reading of "no sequence and no pointer" (a sequence of either spelling, any pointer, `nullptr_t`, floats, enums are all excluded). Elements are converted to `T` by the reader: the IL keeps each element's own type (`seq<int>(x, y, z)` with `char`, `long long`, `unsigned`: `P/out/p1_construct.txt` `k_mixed`, `.args` of types `<char> <long long> <unsigned int>`; `seq<char>(65)`: arg `ck_integer 65` of type `<int>`, `k_char`). No `<type_traits>`: g++ 15.2 has no `__is_integral` built-in (measured: `g++:NO clang++:ok FE:ok`; `__is_same`, `__is_pointer` exist in all three).
3. **The implicit conversion in is a constrained template** (`P` deduced from the argument, must be exactly `T (*)(cerastes_seq_tag_*)`): a non-template `seq(T (*)(tag*))` would accept `nullptr`, `0`, `NULL` (all three are null pointer constants).
4. **No class-level constraint on `T`.** Tried (`P/cerastes.h.withclassreq`): `seq<bool>`, `seq<int*>`, `seq<E>`, `seq<const int>` then fail in g++, clang++ and EDG with "template constraint not satisfied" [R], and a partial specialization is refused at first use. Without it they compile and the reader refuses them (tag `sequence`, as `cerastes_seq(bool)`), item 12 as written. Your call.
5. By-value interface; members `const noexcept`; implicit trivial copy, move and assignment; **the class is empty** (`size 1`, `is_empty_class=TRUE`, `no_proper_data=TRUE`, `field_list: NULL`: `P/probes/p9_emptyarg.il` class block `kind: tk_class`), so no native warning has a data member to warn about. `operator==`/`operator+` members taking `seq` by value (no friend: g++'s `-Wpedantic` warns on non-template friends; with the member `==` g++ 15.2 gave no "ambiguous reversed" warning [R `P/probes/p3_members.cpp`, native_all]). **`f({})` is the empty sequence** (copy-list-init of `{}` calls the non-explicit default constructor); the reader sees `enk_temp_init` over `dik_constructor routine=seq` `is_braced_initializer=TRUE value_initialization=TRUE` (`P/out/p9_emptyarg.txt` `e1`, `e3`: no `is_explicit_cast`); `f({1, 2})` is an error (g++: `converting to 'cerastes::seq<int>' from initializer list would use explicit constructor`). `seq<int>(0)` is the element constructor with element 0, not a null constant.

**Native check [R].** `P/probes/native_all.cpp` (every member and operator, both conversions, `CERASTES_PURE` bodies, `CERASTES_REQUIRES/ENSURES/DECREASES`, a getter with `cerastes_unfolding`, a `main`) compiles, links and runs (exit 0) with `g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0` and `Ubuntu clang version 23.0.0 (++20260621082240+441725611d0e)`, at `-O0` and `-O2`, under `-std=c++20 -Wall -Wextra -Wpedantic -Werror -U__CERASTES__` and under the harness's exact flags (`-Wall -Wextra -Werror -U__CERASTES__ -I <dir> -I vlibc/include`, `scripts/run_tests.py:2165`). All 46 existing `tests/annotations/*.cpp` and `tests/memory/*.cpp` compile with my header under the harness's flags with both compilers, except `tests/memory/global_unnamed_namespace.cpp` under clang++, which fails identically with the original `include/` (so not caused by the block). The C side: `tests/annotations/{seq_,ghost_,lemma_}*.c`, `tests/memory/pred_seq_*.c` and `tests/scalar/*.c` compile under `-std=c23 -Wall -Wextra -Wpedantic -Werror` with gcc and clang, except files that fail the same way with the original header (`lemma_file_scope_ghost.c`: the stray `;`; `bit_int128.c` and four more: `__int128` under `-Wpedantic`, which the harness does not pass). `-std=c++17` does not see `cerastes::seq`. `scripts/format.sh --check` passes on the repo (my block is clang-format clean after the pinned formatter).

**Null constants [R] `P/out/null.txt`** (18 one-line files `P/probes/null/*.cpp`, g++ / clang++ / EDG): errors, all three compilers: `f(NULL)`, `f(nullptr)`, `f(0)`, `f(0L)`, `f({1, 2})`, `f({1})`, `s == nullptr`, `s == 0`, `nullptr == s`, `s != nullptr`, `s = nullptr`, `s = 0`, `seq<int> t = nullptr`, `seq<int> t = 0`, `seq<int> t(nullptr)`, `f(b ? s : nullptr)`. Accepted: `f({})` (empty sequence), `seq<int> t(0)` (the element constructor, `[0]`).

## 2. How EDG was made to read my header as `<cerastes.h>` (for the edg-backend)

A copy at another path **cannot** be `<cerastes.h>`: the front end's macro guard rejects its `#define CERASTES_H` ("the macro "CERASTES_H" cannot be defined here ... (decision 0008)", `annotation_macro_changed`), and the header's identity is its physical path (`CERASTES_SOURCE_INCLUDE_DIR/cerastes.h`: `src/backend/annotation_checks.cpp:1709`; `verify_config().cerastes_header`: `src/backend/encode.cpp:4655`, `src/driver/verify_main.cpp:661`, compile-time). `-I` loses to the tools' own `--sys_include=<include>`. `unshare -rm` (bind-mount) is refused (`write failed /proc/self/uid_map: Operation not permitted`). What I did: `P/inc/cerastes.h` = `#include "<abs>/include/cerastes.h"` then the class block (`P/mkwrap.py`), found first through `--sys_include` (`P/fe.sh`); the C part keeps its identity, the class is a different file (the seq-number table `P/probes/p9_emptyarg.il` ff `seq-number-lookup-entry`: `cerastes.h` wrapper 1..2, `include/cerastes.h` 3..248, wrapper 249..). For `build/cerastes verify` the probe is copied with its `#include <cerastes.h>` replaced by the wrapper (`P/today.sh`, line numbers unchanged). Consequences: (a) today's reader refuses the wrapper's own templates (`unsupported_declaration: a template is not supported`, lines of the wrapper) because the wrapper is not a system file; the real header is exempt: the "a template" refusal runs only for templates for which `in_verified_file(p)` holds (`src/backend/encode.cpp:38853..38863`) and `is_system_file` is true for the real header's canonical path (`src/backend/verify_config.cpp:148`) [R code, [I] effect]; (b) the first Part X test must confirm that the header's variable templates (`integer_`, `same_`) and member templates are skipped in the same way (I could not measure it). I filter the wrapper's lines out of every "today" result below.

## 3. The positive identification [R] (`python3 P/ilx.py <il> --chain <name>`; classes: `P/classes.py`)

- **The class.** `a_type kind=tk_class`, `is_template_class=TRUE`, `extra_info` = `class-type-supplement` with `assoc_template` (kind `templk_class`) and `template_arg_list` (`type: int`, `explicitly_specified: TRUE`) (`P/probes/p9_emptyarg.il:11049..11072`). Primary-template test: the `assoc_template` (through `canonical_template`/`definition_template`) is a template named `seq` whose `decl_position` resolves to `include/cerastes.h` and whose parent scope is namespace `cerastes` [I: `is_cerastes_namespace` exists, `annotation_checks.cpp` ~228..340]; **and the class has `is_specialized` FALSE** (for an explicit specialization the supplement's `assoc_template` is still the header's primary: `P/probes/ref/r3_explicit_spec.il:5219 is_specialized: TRUE`).
- **A routine.** For a called `a_routine r` of a sequence class: `special_kind` (`sfk_constructor` / `sfk_operator` / none), `is_class_member`, `parent_scope` = the instance's scope, `is_template_function=TRUE`, `defined=FALSE`, `storage_class=sc_extern`, **no `is_specialized`**; `assoc_template` (`templk_member_function` for the non-template members, `templk_function` for the member templates `operator[] first last subseq` and the two constructor templates) and `root_routine_of_template` (`annotation_il.h:251`, `prototype_template` chain then `routine`) ends at the prototype in the primary's prototype instance `seq<T#(1,1)>`, `defined=FALSE`, `decl@cerastes.h:<line>` in the header (`python3 P/ilx.py P/probes/p3_members.il --chain operator[]`: `chain: template@L12571 kind=templk_function decl@cerastes.h:70 scope_class=cerastes::seq<int>`, `chain: template@L19565 ... scope_class=cerastes::seq<T#(1,1)>`, `root routine L18479 decl@cerastes.h:72 defined=FALSE`; `cerastes.h:<n>` is a line of the wrapper). **Which member:** the root routine's name; the three constructors by shape: `seq()` (no parameters), `seq(U...)` (`is_explicit_constructor=TRUE`, all parameters integer types), `seq(P)` (not explicit, one parameter of the `cerastes_seq(T)` shape with the class's own `T`).
- **Refused lookalikes [R]** (all compile in EDG with rc 0: `P/probes/ref/r*.il`; only the reader can refuse them):
  | use | what tells it apart |
  |---|---|
  | `other::seq<int>` (r1), `cerastes::seq2<int>` (r2) | template `decl_position` resolves to the user file (r2: and another name); a user's free function `size(s)` (r15) is an `eok_call` of a plain routine, not an `eok_dot_member_call` |
  | explicit specialization `template <> class cerastes::seq<long>` (r3) | class `is_specialized=TRUE` (r3 IL:5219) |
  | partial specialization `template <class T> class cerastes::seq<T*>` (r4) | the instance's `assoc_template` is the user's template (`type: cerastes::seq<T#(1,1) *>`, `decl_position` in the user file, `canonical_template` itself) |
  | out-of-class member body (r5) | routine `defined=TRUE`, `decl_position` in the user file (`r5_member_body.il:5293`) |
  | explicit specialization of one member (r5b) | routine `is_specialized=TRUE defined=TRUE` (`r5b_member_spec.il:5313..5317`) |
  | explicit instantiation `template class cerastes::seq<int>;` (r13) | the same routines, `defined=FALSE`: harmless, reads as usual [R] |
  | `seq<bool>`, `seq<int*>`, `seq<E>` (enum), `seq<const int>` (r6*) | template argument fails the element test (the `seq_vtype` rule for the C spelling; item 1); note `seq<char>` is fine |
  | a class derived from `seq<int>` (r10) | the object operand is `eok_lvalue_adjust` over `eok_base_class_cast` over an `enk_variable` of the derived type: not a sequence-typed operand |
  | `seq<int>*`, `seq<int>&`, `const seq<int>&` (r8) | pointer/reference types; `eok_ref_indirect` over a `seq<int> &` variable |
  | a user's free `operator-(seq<int>, seq<int>)` (r14) | `eok_call` of a free routine, not a member |
  | `seq<int>` as global, member, local, `sizeof`, `decltype`, `new`, array (r7, r9, r12) | accepted by EDG; refused by the reader by place (as `sequence_place_text` does for C) |
- **Compiler-generated members.** The implicit copy and move constructors exist as routines with empty compiler-generated bodies (`function "seq"` regions at `P/probes/p2_copies.il:49404` and `:50438`: `statement compiler_generated=TRUE kind=stmk_return`) and are never named by a call [R]; the walker lists only the program's routines (`--cerastes_walk`: no `size`/`seq` entries) [R].
- **Types are not compared by address**: the C spelling's `cerastes_seq(int)` (`tk_typeref is_typeof_with_type_operand` over `int (*)(cerastes_seq_tag_ *)`) and the class's `c_seq()` result (`tk_typeref is_template_alias` over another node of the same text) are two blocks (`P/probes/p4_conv.il:7610` (`is_typeof_with_type_operand`) and `:5799` (`is_template_alias`)); `seq_shape`'s structural test reads both [I: it peels typerefs, `encode.cpp:4590..`].

## 4. The IL table (one row per use; `P/out/<probe>.txt` condensed, `L<n>` = raw line of `P/probes/<probe>.il`; abridged)

Common node vocabulary [R]: **member/operator call** = `enk_operation operation.kind=eok_dot_member_call`, operands in order: `enk_routine` (the member), the object, the arguments. **Object operand**: an lvalue sequence = `eok_lvalue_adjust` (`compiler_generated`, `type=<const cerastes::seq<int>>`, `is_lvalue`) over the variable; a prvalue sequence (member-call result, construction) = `eok_class_rvalue_adjust` (`compiler_generated`) directly over the call or over an `enk_temp_init`; a conditional of lvalues is itself an lvalue (`P/out/p12_objects.txt` `o_cond`: `eok_lvalue_adjust` over `eok_question is_lvalue=TRUE`); **no compiler temporary `a_variable` exists anywhere** (a scan of the `variable` blocks of the function regions of p2, p3, p4, p9, p10: only parameters and the programs' own locals) [R]; temporaries are `enk_temp_init` nodes with `dynamic-init has_temporary_lifetime=TRUE`.

| # | use | IL shape | read as (C spelling) |
|---|---|---|---|
| 1a | `seq<int>()`, `seq<int>{}`, `return {};`, `seq<int> e = {}` | `dik_constructor` of the default constructor, `value_initialization=TRUE`; `{}` adds `is_braced_initializer=TRUE`; `T()`: `is_explicit_cast=TRUE` (`out/p1_construct.txt` `k_default`, `k_braces`, `k_bracelist`, `k_copyinit_empty`); argument/operand position: under `enk_temp_init` | `cerastes_seq_empty(T)` |
| 1b | `seq<int>(1)`, `{1,2,3}`, `(x, y, z)`, `seq<char>(65)` | `dik_constructor routine=<element ctor instance>` (`is_explicit_constructor`), `.args` = the original element expressions (types `<int>`, `<char> <long long> <unsigned int>`), braces add `is_braced_initializer` (`k_one`, `k_list3`, `k_mixed`, `k_char`; object of a call: `o_ctor`: `eok_class_rvalue_adjust` over `enk_temp_init` `is_brace_notation_cast=TRUE`) | `cerastes_seq_of(T, e1, ..., en)`, each element converted to `T` with a `conversion` row (by the reader) |
| 2a | by-value argument from an lvalue | plain `enk_variable` (class type, not `is_lvalue`) (`c_lvalue`; `t` in `s + t`) | identity |
| 2b | by-value argument from a prvalue | the call node itself (`c_prvalue_call`, `c_prvalue_plus`, getter: `p10_getter_arg.attrs`); a construction: `enk_temp_init`+`dik_constructor` (`c_prvalue_ctor`) | identity |
| 2c | copy as `enk_constant ck_aggregate` | `enk_constant`/`dik_constant` of kind `ck_aggregate` with `.expr` (a field "for front end use only", `il_def.h:4782`; `local_expr_ref` may leave it NULL, `il_def.h:5006`) = the source: appears for the second operand of `p + p`, for a `const` local, for `l = p` initialization, for every `return` of a local (`p7_copyforms` `a_local_plus`, `a_local_init_param`; `p8_fold` `f3`, `f5`; `p2_copies` `r_local`; raw `L33117`, `L33472`, `L51901`); `.expr` was an `enk_variable`, or `eok_lvalue_adjust` over a `const` variable, or (return) `eok_ref_cast` (`compiler_generated`, `is_reference_cast=TRUE`) over the lvalue variable (`r_param`, raw `L50312`) in **every** case I measured. The same program shape gives `enk_variable` in one place and `ck_aggregate` in another (`take(l, l)`: both `enk_variable` (f1); `p + p`: second is `ck_aggregate`; `take(l, p)` with a modified `l`: both `enk_variable` (f4)): the reader may not depend on which | identity of `.expr`; **refuse a `ck_aggregate` of the class type whose `.expr` is NULL or is not a sequence-typed variable/adjust/ref_cast of one** |
| 2d | `return s + t;`, `return s.first(n);`, `b ? s : t` | `return_dynamic_init dik_expression` over the member call / `eok_question` with plain variable arms (`r_plus`, `r_cond`, `r_cond_prvalue`); `b ? s : seq<int>()`: arms `enk_temp_init` of `dik_expression` over the variable and of `dik_constructor` default (`r_cond_empty`; `master_entry` points at the return's dynamic-init) | `c ? s : t` |
| 2e | ghost local from each of those; `g0 = g0 + g1`, `g1 = g2` (item 15's copy assignment) | locals: `stmk_decl` + `stmk_init` `dynamic-init variable=<g>`: `dik_constructor` / `dik_expression` / `dik_constant ck_aggregate` as above (`out/p6_ghost.txt` function `use`). **Assignment: `enk_operation operation.kind=eok_assign operation.type_kind=tk_struct`, `is_lvalue`, `result_is_not_used`, `eval_right_to_left`, operands = the lvalue variable and the value; no call of `operator=`** (`out/p6_ghost.txt:135, :147, :153`) | ghost assignment of a sequence |
| 3a | `s.size()` | member call, routine `size` (`unsigned long (*)() const noexcept`) (`p3_members` `m_size`) | `cerastes_seq_len(s)` |
| 3b | `s.empty()`, `s.front()`, `s.back()` | member call, no arguments (type `<bool>`, `<int>`, `<int>`; the value is not an lvalue) | `len(s) == 0`; `_at(s, 0)`; `_at(s, len - 1)` with its row |
| 3c | `s[i]` | `operator[]` instance, argument unchanged (`m_index_sz`, `m_index_int`, `m_index_lit`), type `<int>`, no `is_lvalue` | `cerastes_seq_at(s, i)`, row `0 <= i < len` |
| 3d | `s.first(n)`, `s.last(n)`, `s.subseq(i, j)` | member calls; arguments unchanged (`m_first`, `m_first_int`, `m_last`, `m_subseq`) | `_take(s, n)`; `_drop(s, len - n)` with row `n <= len`; `_take(_drop(s, i), j - i)` with rows `0 <= i`, `i <= j`, `j <= len` (rows and the compositions are the reader's: the IL has one call) |
| 3e | `s + t` | `operator+` member call, the second operand the argument | `cerastes_seq_concat(s, t)` |
| 3f | `s == t` | member call of `operator==`, right operand as argument | `s == t` |
| 3g | `s != t` | **`eok_not` over a `compiler_generated` member call of `operator==`** (same operands) (`m_ne`, `out/p3_members.txt:210`) | `s != t` (`!(==)`, the same reading as a user's `!(s == t)`, which has the same shape without `compiler_generated`) [I] |
| 3h | `t == s`, `t != s` with `t` a C-spelling `cerastes_seq(int)` | the member `==` called on `s` with the C value converted in an `enk_temp_init` + `dik_constructor` (conversion ctor), `compiler_generated=TRUE`, **`eval_right_to_left=TRUE`** (`m_eq_mixed_lhs` `out/p3_members.txt:244`; `m_ne_mixed_lhs` `:264`: under `eok_not`) | `t == s`: the reader restores source order (swap operands when `eval_right_to_left` on a `compiler_generated` call) [I]; equality is symmetric, but "exactly the same VIR" |
| 3i | chains `(s + t).first(2).size()`, `s.first(2)[0]`, `(s + t).back()`, `s.first(1) == t`, `seq<int>().empty()`, `(b ? s : t).size()` | the inner call as the object under `eok_class_rvalue_adjust` (`m_chain1..3`, `o_prv_eq`, `o_default`, `o_cond`) | composition |
| 4a | `cerastes_seq(int)` where a class is expected (argument, `+`/`==` operand, return, initializer, explicit `seq<int>(c)`, `seq<int>{c}`, as an object `seq<int>(c)[0]`) | `enk_temp_init` of `dik_constructor routine=<conversion ctor instance>` (`void (int (*)(cerastes_seq_tag_ *)) noexcept`, not explicit), `.args` = the C value; initializer form: bare `dik_constructor` (`v_arg_in`, `v_plus_in`, `v_ret_in`, `v_init_in`, `v_init_direct`, `v_cast_in`, `v_cast_in_brace`, `o_conv_obj`; `out/p4_conv.txt`) | identity |
| 4b | `s.c_seq()` where a C value is expected | member call of `c_seq` returning `int (*)(cerastes_seq_tag_ *)`, as the operand of the macros' own `eok_cast` to `cerastes_seq_any_` (`v_out_len`, `v_out_at`, `v_c_concat`), as an argument of a C-spelling pure function (`v_out_arg`), returned (`v_out_ret`), as a conditional arm (`v_c_with_class_arm`) | identity |
| 4c | mixed spelling in one file | `takes_cpp(cerastes::seq<int>)` and `takes_c(cerastes_seq(int))` side by side: both ordinary `param`s (`p4_conv.il`) | |
| 5a | getter returning the class | body `eok_comma` over `cerastes_unfolding_(...)` and the value (`enk_temp_init` of `dik_expression` over `eok_question`, arms `enk_temp_init`s) (`out/p5_getter.txt` `node_values`) | the C getter |
| 5b | its application in an `ensures`/`decreases`/`invariant` | `eok_call` of the getter; as a member-call object under `eok_class_rvalue_adjust`; `decreases node_values(n).size()`: member call `size` (`out/p10_getter_arg.attrs.txt`) | |
| 5c | `cerastes_old_value(g(p))` | `eok_indirect` of type `<cerastes::seq<int>>` over `eok_cast` to `cerastes::seq<int> *` over `eok_call` of `cerastes_old_value_` (`const void *(*)(...) noexcept`, raw `out/p5_getter.attrs.txt:70`) with the getter call as its argument: **exactly the C shape with the type replaced**; as a by-value argument it is the `eok_indirect` directly | `cerastes_old_value` |
| 5d | `cerastes::old(g(p))` | `eok_call` of `old<seq<int>>` (`const seq<int> &(*)(const seq<int> &)`) with `eok_reference_to` over `eok_lvalue_adjust` over an `enk_temp_init` (`is_lvalue=TRUE`) of the getter call; result `eok_ref_indirect` -> `eok_lvalue_adjust` (`out/p5_getter.attrs.txt:130`): a reference bound to a temporary | **refuse** (not in item 12; the reader cannot tie a reference to a temporary to `cerastes_old_value`'s entry-value reading). The spelling in both languages is `cerastes_old_value` |
| 6a | ghost local of the class type | as 2e | |
| 6b | lemma parameter `lem(cerastes::seq<int> s)` | an ordinary by-value `param` of the class type; `requires`/`ensures` as any contract | |
| 6c | `lem(g2)`, `lem(g2.first(1))`, `lem(seq<int>(7))`, `lem2(g0, g1 + g2)` | `eok_call` of the lemma; arguments: plain `enk_variable`; the member call; `enk_temp_init`+`dik_constructor`; variable and `operator+` call (`out/p6_ghost.txt`) | the lemma call with sequence arguments |
| 7 | null constants | section 1 | all natively and in EDG errors |

Positions available for the rows [R] (`P/pos.py`, `p3_members`): a member call node's `position` is the `(` for `s.first(n)` (col 91), the `[` for `s[i]` (col 70), the operator token for `s + t` and `s == t` (cols 96, 80); `expr_range` spans the whole expression (`s.first(n)`: 84..93); the `enk_routine` operand is positioned at the member name (86..90); the object operand at its first character. `eok_not` of `!=` has the operator's position. Macro-expanded nodes (`cerastes_old_value`, `cerastes_unfolding`) carry `position.orig_seq` of the macro definition and the use position as `position` (as for the C spelling).

## 5. Item 9: what today's reader does [R] (`P/today/*.out`, wrapper's own lines filtered)

- Every `pure` function whose parameter or result is the class (all of p1, p2, p3, p4, p6's `mk`, `idp`): `error #cerastes-unsupported_declaration: a pure function or predicate that takes or returns a struct by value (a read `pure` function takes and returns scalars: M8, decisions 0044 item 4 and 0062 item 1)` at the function's line; its body is never read (`today1/t11`).
- An ordinary function with a `const seq<int>&` parameter: `unsupported_type: type "const cerastes::seq<int> &" is not supported ... only integer types, bool, the enumerations and the structs of the verified files, and pointers to them` (t10); a `seq<int>*` parameter: `unsupported_type ... a pointer to cerastes::seq<int> (an incomplete struct type), which is not a verified struct` (t9); a global `cerastes::seq<int> glob_seq;`: `unsupported_declaration: the type "cerastes::seq<int> (a struct used as a value outside a call argument, a return, a copy or a member access: M8, decision 0044 item 15)"` (t7); a lemma parameter: the same text (`p6_ghost.cpp` lines 7, 13); each ghost local: `error #cerastes-ghost: the ghost local "g0" of the type cerastes::seq<int> (a ghost local is an integer, not a `bool` or an enumeration, or a `cerastes_seq(T)`; every other ...` (`p6_ghost.out`).
- A member call in a body or ghost initializer: `unsupported_expression: a member function call is not supported by "cerastes verify" (decision 0012)` (t2, t6).
- In a contract, a construction: `unsupported_annotation_expression: this version cannot check this part of an annotation: an expression of kind enk_temp_init` (t3, t4, t5; `p5_getter.cpp` lines 17, 27).
- **NOT refused, no diagnostic in the user file (a Part X must-refuse):** a local `cerastes::seq<int> s;` in an ordinary function (`today1/t1`), a data member `struct holder { cerastes::seq<int> m; };` with a function taking `holder*` (`t8`): today's reader treats the class as an ordinary empty struct. The C spelling's `sequence_place_text` places (member, global, ordinary local, ordinary parameter/result, pointee) must be refused for the class too (rc 2 in these runs comes from the wrapper's template lines only). Also not refused: `cerastes_seq_len(cerastes::seq<int>().c_seq())` etc. in a pure function with no contract (`t12`: the body of an unapplied `pure` function is not read at all).
- The C-only control `t13` (`cerastes_seq_empty(int) == cerastes_seq_empty(int)` in an `ensures`) is accepted with the wrapper: the C spelling is unaffected.

## 6. IL fields the edg-backend will read (for `internal/il-inventory.md`)

`a_type`: `kind=tk_class`, `is_template_class`, `is_specialized`, `extra_info` (`class_type_supplement`): `assoc_template`, `template_arg_list` (`type`, `explicitly_specified`); `a_template`: `kind` (`templk_class`, `templk_member_function`, `templk_function`), `canonical_template`, `definition_template`, `prototype_template`, `routine`, `source_corresp.decl_position`/`parent_scope`; `a_routine`: `special_kind` (`sfk_constructor`, `sfk_operator`), `is_explicit_constructor`, `is_template_function`, `is_specialized`, `defined`, `storage_class`, `assoc_template`, `source_corresp.is_class_member`/`parent_scope`/`decl_position`; expression nodes: `eok_dot_member_call` (operand 1 `enk_routine`, operand 2 the object, rest arguments), `eok_lvalue_adjust`, `eok_class_rvalue_adjust`, `eok_ref_cast` (`is_reference_cast`), `eok_assign` (class type), `eok_not`, `eok_question`, `eok_indirect`/`eok_cast`/`eok_call` of `cerastes_old_value_`, `eok_reference_to` / `eok_ref_indirect` (refused), `eok_base_class_cast` (refused), `enk_temp_init` (`dynamic_init`), `enk_constant` with `constant.kind=ck_aggregate` and `constant.expr`, `compiler_generated`, `eval_right_to_left`, `is_lvalue`; `a_dynamic_init`: `kind` (`dik_constructor`, `dik_expression`, `dik_constant`), `routine`, `args`, `variable`, `is_braced_initializer`, `is_explicit_cast`, `value_initialization`, `has_temporary_lifetime`, `master_entry`; `a_statement` `stmk_return.return_dynamic_init`, `stmk_init.dynamic_init`.

## 7. Surprises and risks

1. **Copies are not calls** (outcome). In particular the `ck_aggregate`-with-`.expr` copy appears in one place and a plain `enk_variable` in another for the same source, depending on a context I could not pin down (`p + p`, `const`, initialization from a variable, return); a reader must accept the whole set and refuse a `ck_aggregate` without a usable `.expr`.
2. **Today's reader silently accepts a class local and a class data member** (section 5). Part X must refuse them by place, with a must-fail test each.
3. **Reversed `==`/`!=`** for mixed spellings (`eval_right_to_left`, `compiler_generated`): a positive shape; and `s != t` is `eok_not` over `==`.
4. **`cerastes::old(g(p))`** binds a reference to a temporary: refuse; `cerastes_old_value(g(p))` reads as in C.
5. A `c_seq()` call inside the macros' `__typeof__` copies (`cerastes_seq_concat(s.c_seq(), c)`, `_take`, `_drop`) is a routine node in a typeof, which record 0074 item 2's R4a excusal list does not name; the plan's design does not need it (the user writes `s + t`); in a mixed C/C++ file the R4a pass will report it as `spec_call_in_code` [I, not measured: today's reader stops at the member call first].
6. `P/probes/p5_getter.cpp`, `p6_ghost.cpp` stop in the front end's annotation checks (`unsupported_annotation_expression`, rc 2) in the cerastes configuration: the IL display is complete (the `.il` files are full), only the exit code is 2.
7. Machine: one verifier at a time (`today.sh` runs); no process left running; `P/` holds `.il` files of 1 to 3 MB each (scratch; delete after the session).

## 8. Files (all under `build/m4.5f3/s6/p92/`)

`cerastes.h` (full draft), `class-block.txt` (the proposed block, formatted), `inc/cerastes.h` + `mkwrap.py` + `fe.sh` (how EDG reads it), `ilx.py` `classes.py` `pos.py` (readers), `all.sh` (regenerates every `.il` and `out/*.txt`), `today.sh` + `today/` + `probes/today1/` (item 9), `probes/*.cpp` (p1 construct, p2 copies, p3 members, p4 conv, p5 getter, p6 ghost, p7 copyforms, p8 fold, p9 emptyarg, p10 getter_arg, p11 today, p12 objects, native_all, null/*), `probes/ref/r1..r15` (refusals), `out/` (condensed views), `fmt/` (formatter run), `cerastes.h.varA` (size_t parameters), `cerastes.h.withclassreq` (class-level constraint).
