# Audit E (Fable): record 0084's positive rule in the encoder, Commit 2 of half B, session b1

## Verdict

**The claim does not hold at `frozen/dev16`.** Three paths let a front-end-computed constant reach a verified verdict with nobody judging what was written. Each is shown below with a program that dev16 verifies and a compiler binary that disagrees.

- **None of the three is introduced by Commit 2.** `frozen/base` accepts all nine programs too, so they are in `main`, like 2011, 2013, 2018 and 2020.
- **Two sit inside what the record says is closed:** C3 (ii), and C1 (a) "is then what is judged" together with D's sentence on `_Generic`.
- **The third is in record 0011's macro list**, not in 0084's mechanism.
- **In the new code I found no unsound path:** `meets_c1` and its clauses (b) to (f), `null_as_written`, `address_as_written`, `member_of_const_object`, `ReadThroughExpression` / `judged_leaves`, the silent readers and the caches. This is by reading plus about 400 no-prover probes.
- **One over-refusal is new in Commit 2:** `sizeof(S::m)`.

Whether B1 to B3 gate Commit 2 or go to the owner as 2018 and 2020 did is yours to decide. I call them blocking for the claim.

I could not send B1 "at once": it was found about 17 minutes in, and my only channel ends the run.

Lines are of `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1/dev/src/backend/encode.cpp`, which is byte-identical to `refs/tmp/kwb1-e1`.

## Blocking

### B1. C3 (ii) counts a system or library header's macro text as "written" (encode.cpp 24481 to 24530, 1325, 19290 to 19295)

- **Defect.** `string_token_written` ends in `return invoked || literal_is_program_text(...)`. `invoked` is true as soon as any macro that is not predefined or command-line starts in the literal's range.
- **Against its own source.** Record 0075 item 10 (d), which C3 (ii) cites, refuses "a macro of a system or library header, stringizing and concatenation across macros". The byte readers do refuse these forms; only the length reader accepts them.
- **Where it is accepted.** `sizeof(<string>)` in a bound: local, global, member and parameter.

Each program below starts with `#include <cerastes.h>`, `#define S_(x) #x` and `#define XS(x) S_(x)`, and ends with a `main` that returns `(int)f()`.

| Program | Body | dev16 | Binaries |
|---|---|---|---|
| q1.c, `<stddef.h>` | `unsigned long f(void) CERASTES_ENSURES(r, r == 11) { char b[sizeof(XS(NULL))]; return sizeof(b); }` | verified | gcc-16 exits 12; clang-21 `-std=c23` exits 11 |
| q2.cpp, `<cstddef>`, `struct T { int a; int b; };` | `unsigned long f() CERASTES_ENSURES(r, r == 25) { char b[sizeof(XS(offsetof(T, b)))]; return sizeof(b); }` | verified | g++-16 exits 26; clang++-21 exits 25 |
| q3.cpp, `<atomic>` | `unsigned long f() CERASTES_ENSURES(r, r == 8) { char b[sizeof(XS(ATOMIC_FLAG_INIT))]; return sizeof(b); }` | verified | g++-16 and clang++-21 both exit 6 |

- **Fix direction.** Give the length the same test as the bytes, or at least refuse when a macro in the range is defined outside the verified files.
- **Open choice.** `sizeof(PRId64)` and `sizeof("x" PRId64 "y")` in a bound are accepted too; whether a system macro's own literal is the platform's needs a sentence in C3 either way.
- **Already right.** `XS(LONG_MAX)`, `XS(__LINE__)` and `XS(__FILE__)` are refused; the nested predefined check works.

### B2. The operand of `sizeof`, `_Alignof` and `__typeof__` is never judged; its type is the front end's alone (encode.cpp 18926 to 18942, 19182 to 19307)

- **Defect.** `constant_value` on an `enk_sizeof` asks `reject_computed_sizeof_operand`, which looks at the operand's type and its side effects, then returns the folded value. Nothing reads the operand's expression. `__typeof__(e)` in a declared type has no judge at all.
- **Consequence for D.** The record says "where a number is selected the `_Generic` stays and is refused". Under these operators it stays and is not refused.
- **Where it is accepted (no-prover hook):** bounds, `case` labels, contracts, global initializers, `static_assert`, `malloc` sizes, typedefs and members through `__typeof__`, and `_Alignof`.

In the programs below `IHL` stands for `((struct iphdr *)0)->ihl` from `<netinet/ip.h>`. The front end and clang give it type `unsigned int`; gcc gives the bit-field a type of its own.

| Program | Body | dev16 | Binaries |
|---|---|---|---|
| q4.c | `unsigned long f(void) CERASTES_ENSURES(r, r == 4) { return sizeof(_Generic(IHL, unsigned int: (int)0, default: (long)0)); }` | verified | gcc-16 exits 8; clang-21 exits 4 |
| q5.c | the same through `__typeof__(...) v = 0; return sizeof(v);` | verified | gcc-16 exits 8; clang-21 exits 4 |
| q6.c | `long f(void) CERASTES_ENSURES(r, r == 2147483648) { __typeof__(_Generic(IHL, unsigned int: (long)0, default: (int)0)) v = 2147483647; v = v + 1; return v; }` with `main` returning `f() == 2147483648 ? 0 : 1` | verified | gcc-16 exits 1 (UBSan: "signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'"); clang-21 exits 0 |
| q9.c | `int main(void) CERASTES_ENSURES(r, r == 0) { long* p = (long*)malloc(sizeof(_Generic(IHL, unsigned int: (long)0, default: (int)0))); if (p == 0) { return 0; } *p = 1; free(p); return 0; }` | verified | gcc-16 with ASan: heap-buffer-overflow, WRITE of size 8 into a 4-byte region |
| q7.c | below | verified | gcc-16 and clang-21 both exit 1 |

q7.c needs no library and no `_Generic`, and is wrong under both compilers:
```c
#include <cerastes.h>
unsigned long f1(int a, int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(0 && a) : p)); }
unsigned long f2(int a, int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(0 ? a : 0) : p)); }
unsigned long f3(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)((void)0, 0) : p)); }
unsigned long f4(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(*(1 ? (void*)(int)(float)0 : p)); }
int main(void) CERASTES_ENSURES(r, r == 4) { return (int)f1(1, 0); }
```
The front end takes `0 && a`, `0 ? a : 0`, `((void)0, 0)` and `(int)(float)0` for null pointer constants, so the `?:` has type `int*`. gcc and clang give `void*`, and `sizeof` is 1.

- **Fix direction.** Judge the operand by the encoder's rules for code, with value and obligations dropped, so that `enk_c11_generic`, `enk_builtin_choose_expr` and a computed null are refused there as they are in evaluated code. Do the same for the operand of `__typeof__` and `decltype` wherever a declared type comes from one.
- **Why `S/unjudged.md` missed it.** Its JUDGED list counts "every node given to `reject_computed_sizeof_operand`" as judged. That function judges the operand's type, not the operand.

### B3. Ten predefined macros whose values differ between gcc and the front end are read freely (`src/backend/config_macros.cpp`; older; record 0011 item 4, not 0084's code)

- **The macros.** `__INT_FAST16_MAX__`, `__INT_FAST32_MAX__`, `__UINT_FAST16_MAX__`, `__UINT_FAST32_MAX__`, `__INT_FAST16_WIDTH__`, `__INT_FAST32_WIDTH__`, and the four `__[U]INT_FAST{16,32}_TYPE__`.
- **The difference.** gcc: `long`, 64 bits. clang and the front end: `short` and `int`.
- **Status.** They are not on the list and not among the handoff's stated residuals. Table O's first row (`__INT_MAX__`) accepts them by C1 (b).
- **q8.c:** `long f(void) CERASTES_ENSURES(r, r == 32767) { return __INT_FAST16_MAX__; }`, `unsigned long g(void) CERASTES_ENSURES(r, r == 2) { return sizeof(__INT_FAST16_TYPE__); }`, `main` returning `f() == 32767 ? 0 : 1`. dev16: verified. gcc-16 exits 1; clang-21 exits 0.
- **Fix.** Ten names in group D.
- **How found.** I compared `-dM -E` of gcc-16 and clang-21 in C and C++. Every other common macro that differs does so only in spelling (`0x7fffffff` against `2147483647`), is refused, or is a `__cpp_*` macro, which is the stated residual.

## Should fix

1. **Over-refusal, new in Commit 2 (briefing item 6).** `struct S { char c; int m; }; unsigned long g() CERASTES_ENSURES(r, r == 4) { return sizeof(S::m); }` is accepted by `frozen/base` and `frozen/tip` and refused by dev16 with C1's message at the `sizeof` line. `sizeof(p->m)` and `sizeof(s.m)` stay accepted. No test has the form, so the regeneration cannot show it. It fails closed. It needs either an expression kept by the fork or a named row.
2. **`null_as_written` (54123) and `address_as_written` (54243) read `expr_node_from_constant`.** That function returns the constant's own expression first (fork `src/il.c` 15353). C1 (a) and `written_expr` say the scope reference's expression is the written one. I found no program: both accept only cast-and-parenthesis shapes, which the shortening does not change. Use `written_expr` for one rule.
3. **Invariant 2, the gate's two new messages.**
   - `kLibraryNoexcept`: no draft produces it; `reject_constant_noexcept_*` are refused by `side_effect_not_evaluated`. I found no program that reaches it. Three forms are accepted without it: `void g() noexcept(noexcept(std::strlen("")));`, `sizeof(noexcept(&std::strlen))`, and an unused default argument `bool b = noexcept(std::strlen(""))`. All three are harmless, since nothing reads the value. But C6's sentence "is refused where `e` calls or names a function of the C++ library" is not what is built. Either show a must-fail or correct the sentence.
   - `kTemplateArgumentNotKept`: the draft `reject_constant_template_argument_wrong.cpp` is refused by the older `unsupported_type`. `#include <array>` then `using A5 = std::array<char, 5>;` beside one verified function reaches the arm. Base accepts that program, so it is also a new refusal, intended by C3.
4. **`reject_library_size` still excuses by position (19163).** It skips when `at` is not in a verified file, against C1's "a position outside the verified files excuses nothing that a verified function reads". I found no program. It would need a system header's expression read by verified code, such as a default argument.
5. **Record text.** C3 (ii) after B1. D's sentence on a selected number after B2. C3's "every constant that the IL of a verified function holds": the gate does not reach the default arguments of a verified function's own parameters. That is harmless, because a used default is encoded by its reader.

## Notes

- **Attack 1 (taken, not judged).** I read all 58 sites that take a folded value. Every one pairs it with the encoded expression (prologue constants, `leaf.init` beside `leaf.value`), demands a constant without an expression (table and element indices), or only picks a diagnostic. The one family that takes the value alone is `sizeof` and `alignof`: B2. About 90 probes with `sizeof(std::string)` in every context of your list were all refused.
- **Attacks 2 and 3 (e).** No hole. A computed null or picked address is refused both at the object's declaration and at the member read, so a mis-indexed place in `laid_out` cannot verify by itself. `vouch` covers only what `compare_values` compared; strings, floats, designators and repeats are "unread". Automatic sources are held to constant leaves. `vouched_copies` holds only the folded aggregate's own members and is emptied by the destructor. `answers` keeps no positive container answer made while reading through.
- **Attack 3 (d), (f).** A computed predecessor is judged even when only the successor is used. (d) recomputes the value itself.
- **Attack 5.** Every ignored `kept_constant` still leaves a note. Every silent false `meets_c1` falls to a road that encodes or refuses. `suppress` is set at three places, each after a refusal.
- **Sweeps against the compilers.** 108 C and 59 C++ constant expressions that dev16 accepts were verified with gcc's values in one run each; the only disagreements are B2's null-pointer-constant family. The same for 66 `#if` conditions per language; the only disagreement is B3.
- **Everyday programs.** 24 programs in C and C++ gave the same result on base and dev16.
- **Stated residual, not mine.** `return __cpp_lib_format;` verifies as 202110; libstdc++ has 202304.

## Reproduced, and not

- **Reproduced.** `S/dev` equals the snapshot ref. dev16 refuses `orch/f0/c2.cpp` (2020). Every program above was run with the prover through `S/tools/memrun`, one or two at a time, and with gcc-16 and clang-21 binaries. Natives were built with `-I W/include`; clang C needs `-std=c23` for `cerastes.h`. Base was run with the prover for q1.c only, and with the no-prover hook for the other eight programs.
- **Not run.** The 62 wrong programs, the regeneration and rejection texts (C2's), the instrumented build behind `unjudged.md`, and the fork's marks (Audit M's; I ran no `--il_display`).
- **Not determined.**
  - Whether any program reaches `kLibraryNoexcept`.
  - Whether the `_Alignof` and typedef or member arms of B2 verify: they are accepted under the hook only, and settled by one prover run each.
  - Whether `decltype` has an arm like B2's in C++: g++ has no `_Generic` and the null-pointer trick is ill-formed there, so I have no program.

The programs are in `/tmp/claude-1000/s/676674575445/scratchpad/q/` (q1.c to q9.c). The scratchpad may be cleared, so their texts are above.

