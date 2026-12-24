# Re-read S2R: snapshots 206d8858d0 (834/835) and 43963b7387 (Part S2)

## Verdict: do not land 834 yet. One blocking hole, in C++ only, with a small fix.
- **834 (blocking):** the scan of a specification function's body passes over a variable that cerastes never registered. A system template's static member can hold the address of an internal function or of a file-scope global. The unread body goes through it, and a false `check` is still `verified`.
- **835:** I found no way past it.
- **S2's two changes since Audit S2:** I found nothing wrong.
- **The audit's own programs:** B1a to B1e, B2 1 to 4, O1, O2, P1, P2 and P5 are all refused.
- **The page sentence** is true once the hole is closed, with one wording change.

The hole is older than this session: `base` and `c834` verify the same program.

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. My probes are in `$S/audit-s2r/p/<name>/`, native output in `$S/audit-s2r/native.log`. I ran everything below unless it is marked [read] or [not run].

## Blocking

### R1. `mention_global` says nothing about a variable that is not in `gmap_`
**Place:** `src/backend/encode.cpp:20914` (`mention_global`), reached from `mention_expr` (21053) and from `abk_variable` in `mention_constant` (20944) [read]. `global_of(v)` is null for every variable declared in a system file, because `encode_named_constants` skips those. The scan then accepts the mention. This is "everything but" where the project's rule is positive identification. The reader of ordinary bodies already refuses the same variable ("a global declared in a system file", 17764).

**Form 1, an internal function: `t4_intconst_amp/this.cpp`**
```cpp
#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
extern "C" int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
[[cerastes::pure]] int *peek() { int *(*const *f)() = &std::integral_constant<int *(*)(), slot>::value; return (*f)(); }
int main()
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
```
`other.cpp`:
```cpp
#include <type_traits>
int *peek(void);
extern "C" int *get() { return peek(); }
```
- s2f, c834 and base: `verified (2 functions; ...)`, exit 0.
- gcc and clang, at -O0 and at -O2: exit 1, no text printed. So `*p` is not 3.

**Form 2, a file-scope global: `t10_gx_value/this.cpp`**
```cpp
#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek() { int *const *q = &std::integral_constant<int *, &gx>::value; **q = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
```
`other.cpp`:
```cpp
int peek(void);
extern "C" void tick() { peek(); }
```
- s2f: `verified (1 function; ...)`, exit 0. All four binaries: exit 1.

**Variants.** Each is `verified` by s2f under Silicon, and all four binaries exit 1:

| Probe | Form |
|---|---|
| `t12_gx_refparam` | `value` bound to a reference parameter of another `pure` function (global) |
| `t15_refparam` | the same, with `slot` |
| `t13_gx_alias` | through a file-scope `using C = ...` |
| `t14_gx_objmember` | `&c.value` of a local object |
| `t16_pred` | in a predicate |
| `e7_ns_scope_unnamed` | an alias in an unnamed namespace, bound to a reference |
| `u2_static_local_nttp` | the address of a structure member, `&gt.b` |

`t17_macro` (`CERASTES_PURE`) is also verified. Its binary does not link, because the unused C++ `inline` body is not emitted, so it is no counterexample.

What is caught: any use that the front end folds, such as `C::value()`, `C{}()` or `*C::value = 5` (`t1` to `t3`, `t5` to `t9`, `t11`).

**Fix I recommend:** in the scan, accept a variable only if it is a local or a parameter of this body, or a named constant that cerastes registered. Refuse every other one with the ordinary reader's words. A text search of the C++ tests and doc examples that contain `pure` or a predicate found no `std::...::member` or `_v<` in them, so I expect no flip [survey not run]. A must-fail test for each of the two forms should land with it.

## Should fix
1. **Page sentence, point 5.** Case (2) now counts only functions that this file calls. Write "and a function defined elsewhere **that this file calls** hands back a permission or heap memory". Two passages of `doc/modules/ROOT/pages/verifying.adoc` become false when S2 lands and must go: "An address handed out without a permission ... is trusted" and the "known gap" paragraph on heap memory.
2. **The two commits hold only `src/`.** They have no tests, no page and no flip. `tests/memory/static_local_ext_live_no_output.c` still says `expect: verified` in the snapshot, although the message names it as flipped. Invariants 2 and 8 need these in the same landing. il-analyst-e's 19 drafts all give the verdict, tag and line of their first `expect:` line on s2f; their twins are not written.

## Found sound
1. **834, everything else I tried is refused.**
   - *Variable length arrays:* in parameters (4 forms), nested blocks, typedefs, casts, `typeof`, `_Alignof`, `va_arg`, a `for` declaration and compound literals.
   - *Initializers and values:* designated and range designators, `_Atomic`, `_Generic`, `__builtin_choose_expr`, `constexpr` arrays, `static` in `for` and `if`, structured bindings, `std::array`, `std::ref`, `std::invoke`.
   - *Control flow:* a label's address with `goto`, `throw`, a function try block, a lambda.
   - *Default arguments:* of a spec function called by another one, and one added by a block declaration.
   - *Block-scope `extern`:* before the definition, in a namespace, with an alias attribute or an asm label.
   - *The mark:* on the first declaration only, on a later one, by macro, after the declarator. On a block-scope declaration it is refused as a declaration.
   - *Others:* `pure` on `main`, `constexpr` with `pure`, `__sync_fetch_and_add(&gx, ..)`.
   - Constant pointers, constant structures and references at file scope are refused where they are declared.
   - Functions merely named `cerastes_...` are encoded as ordinary ones, and the check fails, rightly.
   - Lemmas exist only inside an attribute in this version (`[[cerastes::ghost(void lem...)]]`), so no compiler sees their bodies.
2. **835.** Refused in C: `inline` on the first, a later or a block declaration; `extern inline`; `__inline`; `__inline__`; `int inline *`; through a macro; in a user header; `[[noreturn]] inline`; unused. `gnu_inline` and `always_inline` are refused as attributes. Accepted, rightly: `static inline`, `static` on the earlier declaration, `CERASTES_PURE`. C++ `extern "C" inline` is accepted under the stated one-definition trust.
3. **Called-only.** The giver was seen through a direct call, a function-pointer parameter, a function type whose value comes from another file, a C++ default argument, an overloaded operator, `*get()`, `get()[0]`, `?:`, a structure result, and a call only in another exported function. A call in a `check` and a dynamic `static` initializer are refused. `calls_in_stmt` visits every expression field the walk uses [read]. A call in a loop invariant was not tested: my probe had a syntax error.
4. **`p - buf`** lets nothing out. `&s + d` and `p + d` handed to another function are still seen.
5. **The fourth point.** Beyond R1 I found no unseen route to an internal function. In ordinary bodies every variable-length-array form, `_Generic` and `std::integral_constant` are refused; `using`, a default argument and a `constexpr` pointer verify no false check.
6. **Output kinds for the sentence.** `live`, a member's address and an element's address are refused at the local. Ranges and strings on a result are refused as annotations.
7. **Audit S2's 218 probe directories again,** without Silicon: 26 accepted. I built those natively; 10 linked and ran, and 16 have no other file or did not link. Of the five that a binary contradicts, Silicon gives an error on two (`q12`, `f10w`). The other three verify and were already reported: `c1_callback`, `c2_main_again`, `w10_cpp_inline_strong`.
8. **No new inhale, assume or axiom** in the diffs of `encode.cpp`, `check.cpp`, `vir.cpp` and `vir.h`. They add only refusals and marks [read].

## Notes (met by chance)
- **A `check` inside an unread `pure` body is accepted and never proved.** `[[cerastes::pure]] int f(int x) { CERASTES_CHECK(x == 0); return x; }` gives `verified` on s2f and on base (`u1_check_in_unread_body`). A user would take it as proved. I did not find it stated in records 0011 or 0062 or on the pages, by a short text search only.
- **Newly refused, by the rule:** an unread `pure` function that calls `std::numeric_limits<int>::max()` or `std::min` (`f02`, `f22`). The base accepts both. When such a function is read, the `numeric_limits` form is refused on the base too. Twelve ordinary specification functions (named constants, enumerators, `INT_MAX`, `sizeof`, chains, recursion) stay accepted.

## Not reached
- The survey over the whole corpus: `il-analyst-e-report-1.md` still has placeholders there.
- `lint_viper`, the VIR self-test, the full regeneration.
- c834 apart from `t4`. All other results are from s2f.
- A fix for R1 was not built or tried.

## Runs
About 95 verifier runs with Silicon allowed (some were refused before it started) and about 435 without, all through `memrun`, at most 5 provers at a time. No run was killed for memory. I stopped one stuck shell command of my own. No process of mine is left; the provers running at the end belong to a `run_tests` run on s2f. I wrote only under `$S/audit-s2r/` (9 MB) and changed no tracked file. I did not write a `auditor-report-<n>.md`, because my own instructions forbid report files: this message is the only copy.

