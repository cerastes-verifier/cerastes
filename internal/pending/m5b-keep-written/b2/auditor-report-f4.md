# Re-read F4: the fork's last commits (c885d4b1c2..8e3972783a)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b2; F = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork; A = S/auditor-F4 (probes, scripts, build; 753 MB).

**Build used.** `S/edg-backend-F3/out` was linked at 11:22, but F/src/il.c was last written at 11:55:35. So I exported `8e3972783a` and built `cerastes` and `cerastes-fe` from it, with the sources of S/asm, into A/out ("new" below). "asm2" is S/frozen/asm2, "base" is S/frozen/base. The stock `cpfe` is S/edg-backend-F/edg/bin/cpfe, linked at 11:55:42.

## Verdict

**Do not pin `8e3972783a` yet.** `b624218d9f` and `62ca67cbd3` are good. The commit for question 2039 has two kinds of problem:
- **Two new crashes of the front end** (items 1 and 2). They fail closed, and `cerastes verify` already refused both constructs. The crash replaces a diagnostic.
- **Three roads on which a second, different contract is still dropped** (items 3 to 5). Silicon says `verified` in each, and the second contract is false for clang 21, in two of them for gcc 16 too. They are not regressions: the encoder lets all three through on base too (hook only). But they mean that 2039 is not closed, and that "everything it does not know differs" is not true of the code.

## Blocking

**1. Segmentation fault: `_Generic` with `default` at another place, or in one of the two texts only.** Program A/v/gendef.c:
```c
#include <cerastes.h>
int f(int n) CERASTES_ENSURES(r, r == _Generic(1, int: 4, default: 5));
int f(int n) CERASTES_ENSURES(r, r == _Generic(1, default: 5, int: 4)) { return 4; }
int main(void) { return f(3) == 4 ? 0 : 9; }
```
- **Command:** `A/fe.sh new A/v/gendef.c`.
- **Answer:** signal 11. `cerastes verify` says "internal error in the front end". asm2 and base refuse `_Generic` by name.
- **Cause** (backtrace): il_def.h documents that `default:` is an `enk_type_operand` with a NULL type. `types_alike_for_options` hands that NULL to `f_identical_types` (F/src/il.c, `case enk_type_operand`).
- **Fix I suggest (not built):** two NULL types are alike, one is not, tested before `identical_types_full`.

**2. Internal error: the same text twice, with a class that has a default member initializer.** Program A/v/aggr.cpp:
```cpp
#include <cerastes.h>
struct Ag { int a; int c = 8; };
int f(int n) CERASTES_ENSURES(r, r == Ag{1}.c);
int f(int n) CERASTES_ENSURES(r, r == Ag{1}.c) { return 8; }
int main() { return f(3) == 8 ? 0 : 9; }
```
- **Answer:** `assertion failed: compare_expressions: bad expr kind (il.c, line 8845)`, exit 4.
- **Stock `cpfe` too** (A/p/ag.cpp, with `edg::r_pre`): 134, where the pin's build exits 0. The front end of asm2 accepts the pair. `cerastes verify` refuses such a struct (M7).
- **Reach:** all 17 texts I tried with such a class, among them `Ag{}.c`, `sizeof(Ag{1,2})`, `Dv{1}.x`.
- **Cause** (debugger): the node is `enk_initializer`, the backing expression of a folded initializer. Nothing compared it before.
- **Fix I suggest (not built):** compare its `dyn_init`. With CC_AS_WRITTEN, a kind that is not handled should mean "differs", not an assertion.

**3. The typedef road still compares by value.** Program A/v/typedefens.c:
```c
#include <cerastes.h>
int g;
typedef int F(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
typedef int F(int n) CERASTES_ENSURES(r, r == (int)sizeof(*(1 ? (void *)(0 && g) : (int *)0)));
int f(int n) CERASTES_ENSURES(r, r == 4) { return 4; }
int main(void) { F *p = f; return p(3) == 4 ? 0 : 9; }
```
- **Answer:** `verified`, exit 0. The second `sizeof` is 1 for gcc 16 and clang 21.
- **Cause:** `typedef_function_types_differ` (F/src/attribute.c:5472) calls `equivalent_attributes`, which passes `CC_NO_OPTIONS`.
- **Fix I suggest (not built):** compare with `CC_AS_WRITTEN` there, with a test.

**4. In C, a `u8` string is taken for a plain one.** Program A/v/u8ty.c:
```c
#include <cerastes.h>
int f(int n) CERASTES_ENSURES(r, r == ((__typeof__(*"a"))-1 < 0 ? 4 : 5));
int f(int n) CERASTES_ENSURES(r, r == ((__typeof__(*u8"a"))-1 < 0 ? 4 : 5)) { return 4; }
int main(void) { return f(3) == 4 ? 0 : 9; }
```
- **Answer:** `verified`. Both compilers give 5 for the second text. Written as the only contract, that text is refused under C7 (A/v/u8ty2.c).
- **Cause:** `case ck_string` in `compare_constants` compares length and bytes only; both types are `char [n]` here.
- **Fix I suggest (not built):** compare `literal_kind` too under `CC_AS_WRITTEN`. `--il_display` shows that the constant records it ("UTF8 string literal" against "ordinary string literal").

**5. In C++, what is written in a template argument is never compared.** Program A/v/libt3.cpp:
```cpp
#include <cerastes.h>
#include <type_traits>
int hh(char*, int); char hh(long, long);
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<decltype(hh(int{}, 1))>::type)) { return 4; }
int main() { return f(3) == 4 ? 0 : 9; }
```
- **Answer:** `verified`; the same with `std::remove_const_t` (A/v/libt.cpp). The second text is 1 for clang 21 and 4 for g++ 16. Alone, the `_t` form is refused, "an overload picked by a zero ..." (A/v/libt2.cpp).
- **Cause:** both texts name one instance, so `types_written_alike` stops at `type1 == type2`.
- **Same hole, refused by `cerastes verify` today:** `cA<4>::v` against `cA<sizeof(int)>::v`, `sizeof(cA<..>)`, `vt<..>`, `ft<..>()`, concepts, `al<..>`, and the library's non-type arguments and `::value`. User templates come with M5.
- **Fix, two ways (not built):** treat a type, routine or variable that belongs to a template instance as not known to be written alike; then a contract that names one cannot be repeated. Or let cerastes judge the text of every declaration, option (b) of 2039, which also covers items 3 and 4.

If the owner wants the pin before items 3 to 5 are closed, items 1 and 2 are the minimum, and 2039 should be recorded as closed for constants and types only, with these three roads open.

## Should fix

**6. An explicit specialization can no longer repeat its primary's contract word for word** when that has a folded constant or a computed type:
```cpp
template <class T, int N> int f(T n) CERASTES_REQUIRES(n < (int)sizeof(int));
template <> int f<int, 4>(int m) CERASTES_REQUIRES(m < (int)sizeof(int)) { return 1; }
```
- This is the mismatch error now; asm2's front end accepts it. 9 of my 31 forms changed so (also `sizeof(T[3])`, `decltype(n)(4)`, `cv + (int)sizeof(cv)`).
- Fail closed, and templates are refused by `verify` today. Record 0006 says that a specialization may repeat the contract. Fix it before M5, or say in the record and in doc/ that it should carry none.

**7. Inside templates, dependent operands are still compared without the new rule.** Taken for the same:
- `sizeof(T[4])` and `sizeof(T[sizeof(int)])`
- `sizeof(T)` and `sizeof(T){}`
- `sizeof(T)` and `sizeof(decltype(n))`
- `Y<sizeof(T) + 4>::v` and `Y<sizeof(T) + sizeof(int)>::v`

The `tpck_sizeof` group in `compare_constants` ignores `CC_AS_WRITTEN`. Not reachable through `verify` today; it belongs on M5's list.

## Notes

8. **`type_has_computed_part` answers "no" for kinds it does not name.** `_BitInt(32)` against `_BitInt(8*W)`, and `vector_size` with two expressions, are taken for the same. C7's list refuses both types, so I see no way to a wrong `verified`; I did not run these two through `verify`. A list of kinds that are known to be harmless would match the rule as stated.
9. **More pairs taken for the same; none ends in `verified` today:**
   - `sd.v()` and `sd.SD::v()`, and `((const S&)sd).v()` and `((const S&)sd).S::v()`, which can call another function; virtual functions are refused (M7).
   - Two prototype-scope `struct Q1` with other bounds; refused, "a struct defined in a parameter list".
   - Two typedefs with other `aligned(...)` arguments; the attribute is refused.
   - `const int&` and `const volatile int&` casts.
   - Two enumerators with one literal value. An enumerator computed from a doubtful `sizeof` is refused where it is defined.
10. **The text in doc/source/ext_intf.rst says too much for a stock build.** "Every operand of a generic selection counts" holds only where the `_Generic` node is in the IL. Stock `cpfe` accepts `_Generic(1, int: 4, default: 5)` against `default: 6` in silence.
11. **The new tests do not cover items 1 to 5.** GH-attr-match-written-c has `_Generic` pairs only with equal order, or against a literal.

## Your questions

**1. The alias regression is fixed; I found no crash and no missed operand.**
- 110 generated programs (10 shapes with 11 bounds: namespace, class, nested, member templates, specializations, concepts, default arguments, local classes, variable templates, deduction guides and friends): base, new, and both stock builds exit 0.
- 41 more: F3's m/ and g/ programs, e6.cpp among them, and the fork's three GH-sizeof-operand tests. All exit 0 in cerastes-fe. In stock, 5 stopped in both builds for want of `<typeinfo>`. With the system headers, y1 to y4 exit 0; the lambda test I did not repeat.
- The three imported tests exit 2 in all four builds again.
- The pointer checker found no pointer from file scope into a function. Its "dangling" lines exist on base too. In the one program I compared line by line, the extra ones are the newly kept operands.

**2. The unsound direction:** about 230 pairs with one value for the front end; 53 are taken for the same. Items 3 to 5 are the ones that reach `verified`. Correctly told apart:
- enumerators against literals, constant variables, casts, `offsetof`, `__builtin_types_compatible_p`, `__builtin_constant_p`, `__builtin_choose_expr`
- compound literals, address constants, null pointers, implicit conversions, `_Atomic`, function types with an array inside, typedefs with a computed type, one typedef name in two namespaces
- `cerastes_old`, default arguments, constexpr calls

A block-scope declaration cannot carry a contract (#1835 or #3610), so the scope's reference is not reached that way.

**3. The other side:**
- About 355 texts, each written twice, asm2 against new: besides items 1 and 2, new errors only for `sizeof(int){0}`, a `struct` defined in the contract, and a statement expression (refused before too).
- 170 further C++ texts: only item 2 differs.
- 177 programs with macros from a header, renamed parameters, array parameters, incomplete types completed later, three declarations, members in and out of the class, and templates: only item 6 differs. `this->a` on both sides is accepted.
- tests/annotations: my sweep hit its time limit. All 16 mismatches that F3's agent lists had appeared by then, and no other.

**`62ca67cbd3`:** the wording is right for `#embed`, `__has_embed` and `#include` over `/dev/zero`, `/dev/null`, an unreadable file, a directory and a missing file. An `#include` after an `#embed` still says "source file".

## Not reached

- The fork's six suites: neither run nor read. The agent's sweep over 14,356 files used the 11:22 binary; I repeated only part of tests/annotations.
- `cerastes_forall` and most sequence operations in the unsound direction.
- Any build with a fix for the items above; macOS; `--stdlib=libstdc++`.

I ran four verifications with Silicon, one at a time, through memrun. No process of mine is left. I called neither `advisor` nor `counsel`.

