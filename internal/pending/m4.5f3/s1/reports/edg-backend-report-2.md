# edg-backend report 2: P91 (2026-12-10, ~18:25 UTC)

Outcome: **(a) selects "each positively identifiable in both modes" (items 1 and 2 as written, no distinguishing parameter needed). (b) correct code is silent in all four native configurations; mistyped operands are refused natively only partly (list below), and one header change (concat) widens that without touching the IL. (c) the method case gives exactly one id and reason at the `decreases` line; a loop with an instance measure could not be made to fail the same way (4 variants), so item 20's "and of a loop" has no witness.** No STOP row of the table is hit by (a) or (b); (c)'s loop half is a gap the orchestrator decides. Files: `build/m4.5f3/s1/p91/`. [R] = output of this session.

## (a) the IL shape (cerastes-fe `--cerastes_walk` and `--il_display`, C23 and C++20; files `a2.c`/`a2.cpp`, `a3.c`/`a3.cpp`, walker listings `walkc-*.txt`, `walkc3-*.txt`, dumps `il-*.txt`, tree printer `tree.py`)
The header under test is `p91/seq.h` (the planning's `cand_b.h`, `cerastes_seq_len_` returning `__typeof__(sizeof 0)`; no ghost macros, see (b)). Command: `scripts/cerastes-fe.sh --c23|--c++20 --cerastes_walk|--il_display build/m4.5f3/s1/p91/a2.c|a2.cpp`. The walker prints contract, invariant and `check` arguments but no function bodies, so pure bodies were read in `--il_display` (`python3 build/m4.5f3/s1/p91/tree.py build/m4.5f3/s1/p91/il-c23.txt 7 14` prints the return expression trees); the nodes are the same kinds as in the contracts. [R]

| Item | IL shape (identical in C23 and C++20 except where said) | Source |
|---|---|---|
| the type | `tk_pointer` to `tk_routine` (return type `T`, possibly a `tk_typeref` `is_typeof_with_type_`; one prototyped parameter) whose parameter is `tk_pointer` to `tk_struct` `cerastes_seq_tag_`, `incomplete: TRUE`, `decl_position.seq: 192, column 8` = the header's own declaration (`il-c23.txt:490,516,540`; `il-c++20.txt:1978-2069`). Printed `int (*)(struct cerastes_seq_tag_ *)` in C, `int (*)(cerastes_seq_tag_ *)` in C++. `__typeof__(T (*)(...))` resolves to the pointer type; both the walker and the il_display show the plain pointer type | il_def.h `tk_pointer`, `tk_routine`, `tk_struct`, `incomplete` |
| `_len(s)` | `eok_call` of the routine `cerastes_seq_len_` (`unsigned long (*)(cerastes_seq_any_)`, `extern "C"`), one operand: `eok_cast` c-style to `cerastes_seq_any_` of `s`. Result `unsigned long` (the `__typeof__(sizeof 0)` is a `tk_typeref`) | `walkc-c23.txt` g, requires, line 1 |
| `_at(s, i)` | `eok_indirect` over `eok_cast` c-style to `const T *` over `eok_call` of `cerastes_seq_at_` (`const void *(*)(cerastes_seq_any_, ...)`); operands: the cast of `s`, and `i` **raw** (`...`: `a3`: a `char` or `unsigned char` index gets an implicit `eok_cast` to `int`, a `long` stays `long`) | `walkc3-c23.txt` |
| `_empty(T)` | `eok_cast` c-style to the sequence type over `eok_call` of `cerastes_seq_new_` (`cerastes_seq_any_ (*)(int, ...)`) with ONE operand, the constant `0` | |
| `_of(T, e1..en)` | the same cast over `cerastes_seq_new_` with first operand the constant `1`, then the `ek` raw through `...`: `char`, `bool`, `unsigned char` promoted by an implicit `eok_cast` to `int`; `3000000000u` stays `unsigned int`; `-1L` stays `long`; a `float` gets `eok_cast` to `double` (the reader refuses it); a pointer or a sequence stays as it is (the reader refuses them) | `walkc3-c23.txt` |
| `_concat`, `_take`, `_drop` | the cast to the first operand's type (to the type of the conditional, in the v2 header) over `eok_call` of `cerastes_seq_op_` (`cerastes_seq_any_ (*)(int, ...)`) whose FIRST operand is the integer constant **0, 1 or 2** (`enk_constant`, not folded), then `s` and `t` (concat) or `s` and `n` raw (take, drop) | `tree.py ... 9` |
| `==`, `!=` | `eok_eq`/`eok_ne`, `type_kind=tk_pointer`, two operands of the sequence type; result `int` in C, `bool` in C++ | |
| `c ? s : t` | `eok_question`, result the sequence type; in C++ the condition is wrapped in `eok_bool_cast` for an `int` | |
| contexts | the same trees in a `requires`, an `ensures`, a loop `invariant`, a `check` and a `decreases`, in a pure body (`return` of the expression) in both languages. Differences between C23 and C++20: type spelling (`struct` tag), `int` vs `bool` for comparisons and `&&`, and the C++ `eok_bool_cast` on `?:`'s condition. Nothing is folded away | `diff` of the normalised listings: only those |

**Answer to the question of the table: yes, each operation and the type are identifiable positively in both modes**: an operation is its routine (`cerastes_seq_len_`, `_at_`, `_new_`, `_op_`, declared in the real header: the tag and each routine carry a `decl_position` that `physical_path()` can compare with `real_cerastes_header()` as `annotation_checks.cpp:1674-1695` already does for macros), `new_` and `op_` further by their constant first operand (new_: 0 empty, 1 of; op_: 0 concat, 1 take, 2 drop; anything else, or a non-constant, is refused); the type is a pointer to a routine type with exactly one parameter, a pointer to the incomplete `tk_struct` named `cerastes_seq_tag_` whose declaration is in the real header. No two operations give one IL shape, so no function needs a distinguishing parameter. The call `cerastes_seq_op_(0, a, b)` written by hand gives the same IL as the macro (so the reader must also require that the result is cast to a sequence type, which the macro does).

**Two facts for Part A2 [R]:**
1. Today's checks flag a `pure` function applied INSIDE a sequence macro's argument: `a2.c` with `p_nest(cerastes_seq_drop(s, 1))` gives `error: specification function "p_nest" cannot be called from ordinary code` (`spec_call_in_code`, `annotation_checks.cpp:2609/2871`) in both modes, because `cerastes_seq_new_`, `_op_`, `_at_`, `_len_` are not on the specification-function list (`src/backend/il_query.cpp:55-70`, where `cerastes_old_value_` was added by 0069) so their argument trees are not "exempt" (R4a). A2 adds the four names there.
2. `is_protected_macro_name` (`annotation_checks.cpp:1658-1685`) protects the exact names listed and the prefix `CERASTES_`; the new `cerastes_seq`, `cerastes_seq_empty`, `_of`, `_len`, `_at`, `_concat`, `_take`, `_drop` and the routines `cerastes_seq_*_` must be added (a user `#define cerastes_seq_len(s) 0` would otherwise change what a contract means). The front end also refuses `CERASTES_GHOST`/`CERASTES_LEMMA` defined in any header but the real `<cerastes.h>` (message `annotation_macro_changed`), so the draft can only be tried by editing `include/cerastes.h`; that is why (a) ran without the ghost macros.

## (b) native compilers (gcc-16, clang-21; C23, C++20; `-Wall -Wextra -Wpedantic -Werror -U__CERASTES__ -I include`)
- Correct code: `seq_native.c` (the planning's `cand_b.c` with the lemma in the `CERASTES_LEMMA(...)` form), `ghost_final.c` (including `cand_b.h`), `ops_all.c` (empty/of/len/at/concat/take/drop/==/!=/?: over `long`, `char`, `unsigned char`): **12 of 12 runs rc=0** (`native-good.txt`); the first two also at `-O0` and `-O2`, linked with a `main` and run: **16 of 16 rc=0** (`link-good.txt`). [R]
- Mistyped operands (`bad/01..22`, `native-bad.txt`, `nb.sh`; the draft header unchanged): refused by all four compilers: `_len` of an integer (int-to-pointer-cast), `==` of two element types, `?:` of two element types, `a + b`, `a[0]`, `*a`, a sequence to `int`, a pointer to a sequence, `_at` of a non-sequence; gcc in C only (pedantic): `_len` of a pointer, `_concat` of two object pointers. **Accepted by all four: `_concat(long-seq, int-seq)`, `_concat(a, int)`, `_at(a, seq)`, `_take(a, seq)`, `_drop(a, ptr)`, `_of(int, ptr)`, `_of(int, seq)`, `cerastes_seq(int *)`, `_of(int *, p)`, `a(0)`.** [R]
- **The open part: can a macro make the compiler refuse the operands that go through `...`?**
  - `_concat`: yes, with no IL change beyond the type of the cast: `#define cerastes_seq_concat(a, b) ((__typeof__(1 ? (a) : (b)))cerastes_seq_op_(0, (a), (b)))` (`v2/cand_b.h`). Tried: correct code silent in all four (`v2/native-v2.txt`: `seq_native.c`, `ghost_final.c`, `ops_all.c` 4 of 4 each) and `bad/01` (long with int) and `bad/02` (sequence with an integer) refused by all four (`-Wincompatible-pointer-types`, `-Wint-conversion`, "conditional expression between distinct pointer types", "incompatible operand types"). The walker listing of `a2.c`/`a2.cpp` with this header is **byte-identical** to the draft's (`v2/walkc-*.txt` against `walkc-*.txt`): the conditional only sits in the cast's type (`tk_typeref`, `is_typeof_with_expression`), which the reader strips as it strips `__typeof__(e)` of `cerastes_old`. Two object pointers (`bad/21`) are still accepted by clang, g++ and clang++ (gcc refuses in C). I recommend this change: it costs one line.
  - `_take`/`_drop`/`_at` (index, count) and `_of` (elements): **no**, not without an extra IL node. A wrapper such as `cerastes_seq_idx_(long long)` around `n` would refuse a pointer or a sequence natively but adds a call node the reader must accept, and it changes what `...` gives the reader (a converted type). I do not recommend it: the reader types these operands itself (item 2), and a native refusal there is a convenience, not soundness.
  - `_len` of an object pointer in clang and C++ (`bad/10`, `bad/11`): not refusable without an extra node either.
  So native refusal stays partial, as record item 2 already says: **the reader is the check for `_take`/`_drop`/`_at` operands, `_of` elements and `cerastes_seq(T)` with a non-integer T.**

## (c) the unmapped Silicon error (`build/cerastes verify ... --keep-vpr`, Silicon `--exhaleMode=2`; files `c/`)
| Probe | Command | Output | Outcome |
|---|---|---|---|
| `P3_both_swapped.c`, C23 | `build/cerastes verify build/m4.5f3/s1/p91/c/P3_both_swapped.c --std=c23 --keep-vpr=.../P3.vpr` | exit 3: `cerastes: error: Silicon reported an error that is not a known kind: Accessing predicate instance might fail. There might be insufficient permission to access PL_tree__0(p_t__0) (program.vpr@162.13--162.31)` and the termination error at `P3_both_swapped.c:35`, note at `:29` (12 s) | one error unmapped, one mapped |
| the same, C++20 (`P3cpp.cpp`) | `--std=c++20` | the same two lines, exit 3 | same |
| raw Silicon on `P3.vpr` | `java -Xss128m -jar silicon.jar --z3Exe ... --numberOfErrorsToReport 0 --numberOfParallelVerifiers 2 --exhaleMode=2 program.vpr` | `[0] Accessing predicate instance might fail. There might be insufficient permission to access PL_tree__0(p_t__0) (program.vpr@162.13--162.31)` and `[1] Method might not terminate. Termination measure might not decrease or might not be bounded. (program.vpr@286.3--286.45)` | |
- The id and the reason: the text is the `text` of Silver's `PredicateInstanceNoAccess` (`third_party/silicon/silver/src/main/scala/viper/silver/plugin/standard/predicateinstance/PredicateInstanceErrors.scala:14-19`: `id` = **`predicateinstance.no.access`**) with the reason `insufficient.permission` (the driver's own table, `src/driver/silicon_output.cpp:62`, recognises the reason; the error text "Accessing predicate instance might fail." is not in its kind table, hence `unknown`). The raw output prints no id; the id is from the source [R: read], the message from Silicon [R: run].
- The position: `.vpr` line **162**, columns 13 to 31 = `PL_tree__0(p_t__0)` of the line `  decreases PL_tree__0(p_t__0)` in `method f_tree_both__2` (`sed -n 162p P3.vpr`). The map has a row for that line: `162 termination.failed termination ... P3_both_swapped.c 29 5 the measure of tree_both, the tree t owns, may not get smaller at a recursive call`; the second Silicon error, 286.3--286.45, is the call `f_tree_both__2(v_u__1, v_t_x2d_x3eleft__2)` (a map row exists for it: the mapped termination error at line 35). So: **one id (`predicateinstance.no.access`), one reason (`insufficient.permission`), at the method's `decreases` line: the table's outcome row for the method case.**
- **The loop half: not reproduced.** `L1_swapped_loop.c` (the two-list loop with the measured list swapped for the other, so the measure's instance is not nested), `L2` (write, advance, keep `a`), `L3` (swap with `free` after), `L4` (swap without `free`): each ends `exit 1` with one mapped error (termination at the loop's `decreases` for L1 and L3, leak for L2 and L4); no Silicon error without a kind, no exit 3. The loop's Viper is a `while (true)` with `decreases PL_node__0(v_a__0)` at `.vpr` line 102 whose map row is `termination.failed`; Silicon reads the loop measure at the loop head with the invariant held, not at a call with the node open, so the P3 mechanism (the caller's measure read at a call while the measured node is unfolded) has no loop analogue that I could build in four tries [R for the runs; I that none exists]. **Decision for the orchestrator:** item 20's "and of a loop" has no must-fail witness (invariant 2); I propose the second row for methods (and for a function's recursive call) only, and leave loops as they are, unless a probe finds a witness. This is outside the table's outcomes, so I stop here on it.

## Proposed header text for record 0074 items 1 and 2 (into `include/cerastes.h`; not written there)
```c
// ---- ghost sequences (decision 0074) ----
struct cerastes_seq_tag_;
typedef void (*cerastes_seq_any_)(void);
#define cerastes_seq(T) __typeof__(T (*)(struct cerastes_seq_tag_ *))
#ifdef __cplusplus
extern "C" {
#endif
cerastes_seq_any_ cerastes_seq_new_(int, ...);
cerastes_seq_any_ cerastes_seq_op_(int, ...);
const void *cerastes_seq_at_(cerastes_seq_any_, ...);
__typeof__(sizeof 0) cerastes_seq_len_(cerastes_seq_any_);
#ifdef __cplusplus
}
#endif
#define cerastes_seq_empty(T) ((cerastes_seq(T))cerastes_seq_new_(0))
#define cerastes_seq_of(T, ...) ((cerastes_seq(T))cerastes_seq_new_(1, __VA_ARGS__))
#define cerastes_seq_len(s) (cerastes_seq_len_((cerastes_seq_any_)(s)))
#define cerastes_seq_at(s, i) (*(__typeof__((s)(0)) const *)cerastes_seq_at_((cerastes_seq_any_)(s), (i)))
#define cerastes_seq_concat(a, b) ((__typeof__(1 ? (a) : (b)))cerastes_seq_op_(0, (a), (b)))
#define cerastes_seq_take(a, n) ((__typeof__(a))cerastes_seq_op_(1, (a), (n)))
#define cerastes_seq_drop(a, n) ((__typeof__(a))cerastes_seq_op_(2, (a), (n)))
#ifdef CERASTES_ATTRIBUTES_
#  define CERASTES_GHOST(...) [[cerastes::ghost(__VA_ARGS__)]]
#  define CERASTES_LEMMA(...) [[cerastes::ghost(__VA_ARGS__)]];
#else
#  define CERASTES_GHOST(...)
#  define CERASTES_LEMMA(...)
#endif
```
Notes on the text: the header includes no other header (`__typeof__(sizeof 0)` for `size_t`); the placement is after the annotation macros, outside the `CERASTES_ATTRIBUTES_` branch for the type and operations (they must compile natively), inside it for the ghost attribute (the fork's `ghost` attribute is the FP's; today's EDG says "unknown attribute `cerastes::ghost`", syntax.md §1). Everything above except the `_concat` line is the planning's `cand_b.h` unchanged; the `_concat` line is the one-line change of (b). With it all of `seq_native.c`, `ghost_final.c`, `ops_all.c` stay silent in the four configurations. In C++ mode the same text is read (item 12 adds the class under `__cplusplus >= 202002L`).

## State
Nothing of mine is running (the `java` processes visible in `ps` are another agent's: they run `a_rev_v2.vpr`). `edg-backend-state.md` is current. Waiting for record 0074 and the A2 briefing.
