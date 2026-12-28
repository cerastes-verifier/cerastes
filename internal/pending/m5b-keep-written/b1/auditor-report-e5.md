# Re-read E5 (Opus): the fix for question 2033 (`sysenum.diff`), half B of M5b "keep what was written", session b1

Paths used below:
- S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1
- P = /tmp/claude-1000/s/676674575445/scratchpad/e5
- Line numbers are those of `S/merge/src/backend/encode.cpp`. The final build is `S/frozen/kwm-m5`, and its checksums match.

## Verdict

**The fix is sound as far as I could attack it, and nothing unsound blocks it.** On kwm-m5, no program that takes a library enumerator's number was accepted. E4's eight programs and your `main1`, `bound*` and `case1` are all refused. The diff adds no `inhale`, `assume` or `axiom`.

**Fix or decide one thing before the merge lands (S1).** The fix refuses every `static_assert` that names a system header's enumerator. `main` accepts these, record 0024 item 3 says they are skipped, and the user page says the same. It fails closed. I found no test in the tree that pins it, so the regeneration will probably not show it.

## Blocking

None.

## Should fix

### S1. A `static_assert` over a system enumerator is now refused, against record 0024 item 3 and the page

```c
#include <cerastes.h>
#include <pthread.h>
_Static_assert(PTHREAD_CREATE_JOINABLE == 0, "x");
int f(int x) CERASTES_REQUIRES(x < 100) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
```

| Program (`P/q8`, `P/q6`) | base, kwm-m4 | kwm-m5 |
|---|---|---|
| `sa_pt.c` (above) | **verified** (prover) | refused, line 3, "a constant that the front end computed without keeping what was written" |
| `sa_mo.cpp`: `(int)std::memory_order::seq_cst == 5` | **verified** (prover) | refused |
| `sa_mo2.cpp`, `sa_round.cpp`; `sa_in.c` (inside a function) | accepted (hook) | refused |
| `ov_sa`, `ov_sa2` (`IPPROTO_TCP == 6`, `!= IPPROTO_UDP`), C and C++ | accepted (hook); `ov_sa.c` verified on base | refused |
| `sa_npos`, `sa_trait`, `sa_call` (a library variable, trait or call) | accepted (hook) | accepted |

- **Compilers:** gcc-16 compiles `sa_pt.c` and clang++-21 compiles `sa_mo.cpp`.
- **What it contradicts:**
  - Record 0024 item 3 lists "an enumerator declared in a system file" among the skips.
  - Record 0024's note of 2026-12-27 says that skip "stays the one exception" to C1.
  - `S/merge/doc/modules/ROOT/pages/verifying.adoc`, about line 1341, tells the user such a condition is not checked and nothing depends on it.
- **The old behaviour was not a hole.** Nothing is assumed from a skipped assertion. `static_assert(std::regex_constants::error_collate == 1)` was accepted on base, but g++-16 and clang++-21 both fail to compile it, so no binary exists. Your state note of 23:27Z lists `static_assert` among the holes; if the record's merge text says that too, it should come out.
- **Where:**
  - The last gate (25980) passes over a condition only when it calls a library function (`calls_library_function`).
  - For a lone enumerator, the `kept_constant` call in `static_assertion_condition` (about 20152) refuses before the skip.
- **Trap in the obvious fix:** do not put the enumerator's own constant into `g.passed`. The front end can share that constant with other uses, so `char b[IPPROTO_TCP]` in the same file could be excused too. Pass over the assertion's condition instead, and treat a lone enumerator separately, because there the condition may be the shared constant itself.
- **Otherwise:** if the refusal is wanted, record 0024 item 3, record 0084 and the page must change.
- **Tests:** either way it needs one accepted `static_assert`, with a refused `char b[ENUMERATOR]` in the same file.

### S2. The message misleads
For `char b[IPPROTO_TCP]` or `T[EC].n` the user reads "computed without keeping what was written", and for a null read "a null pointer that the front end computed". The user wrote a plain name. Record 0018's own text, "an enumerator of an enumeration declared in a system file", fits. `library_enumerator` is known at that point.

## The four questions

**1. Every way to a verdict.** I ran about 210 programs on kwm-m5 with the no-prover hook, using `error_collate`, `IPPROTO_*`, `EPOLLIN`, `_ISupper`, `money_base::symbol` and `codecvt_base::error`. The only one accepted was `own_in.c`, which uses the program's own enumeration.
- **Refused because of the enumerator:**
  - an index: plain, two-dimensional, member, string, callback table, pointer arithmetic;
  - a bound: local, global, typedef, member, parameter, `sizeof(char[EC])`;
  - `case`, `switch`, shift count, default argument, conditions and `?:`;
  - contracts, a loop invariant, a measure, an `owns_range` count;
  - initializers, structure copies, casts, null pointers written with a zero enumerator;
  - an enumerator of the program defined by one, `using enum`, and class-scope and unnamed enumerations.
- **Library variables** (`npos`, `digits`, `is_same<>::value`, `is_same_v`) are refused in every place I tried.
- **Refused for another reason first, so they show nothing about the fix:** templates, `constexpr` and `consteval` functions, `if constexpr`, bit-field widths, `alignas`, `offsetof`, lambdas, `noexcept`, array designators, `_Generic`, `__builtin_choose_expr`, enumerations in a class, block or template.
- **Not shown:** C23 `constexpr` objects, a `memcpy` count and a quantifier bound (my probes were malformed).

**2. `et == nullptr`.** I found no enumerator that reaches it.
- I tried enumerators used inside their own braces, a fixed underlying type, `enum class`, a C enumeration with a value above `INT_MAX` (`EPOLLET`), and unnamed ones.
- The IL shows why the in-brace case is safe: the node has type `int`, but its constant is the definition, whose type is the enumeration.
- By reading, if one did occur:
  - without an expression, clauses (d) and (f) both refuse a null enumeration;
  - with an expression, clause (a) accepts it and the expression is judged.

**3. A program's own enumeration.** The behaviour is right in what I ran.
- *In a header included with quotes:* accepted (`own.c`). `own.cpp` is refused on kwm-m4 too, for an index without a cast.
- *Declared by the program inside `std::regex_constants`:* accepted, and the number is the program's.
- *Behind `#line`, a linemarker or `#pragma GCC system_header`:* refused by those directives' own rules. The test for a verified file uses the physical file, so they cannot move an enumeration either way.
- *Not run:* a program header that lies under a system directory. By reading, it is refused.

**4. Over-refusal.**
- *Already refused on base, so no change:* passing a library enumerator to a declared function, and an inline function in the program's header that returns one.
- *Still accepted:* `EINVAL` (a macro here), and files that only include nine C or ten C++ system headers.
- *Newly refused:* S1, and these unused declarations, all accepted on base:
  - `typedef char B[IPPROTO_TCP];`
  - `struct Q { char b[IPPROTO_TCP]; };`
  - `int g(int (*a)[IPPROTO_TCP]);` and `int g(int a[IPPROTO_TCP]);`
  - `int g(int p = IPPROTO_TCP);`, never called
- The first three rest on the library's number as soon as they are used, so refusing them fits C3. The last two are harmless and deserve a line on the page.

## Older hole, closed by this fix

`main` had more forms than an index into a member array. These four verify on `frozen/base` with the prover, contract value first, then the exit status of both g++-16 and clang++-21:

| Program (`P/run`) | Contract | Binaries |
|---|---|---|
| `bound_new.cpp`: `sizeof(char[EC])` | 1 | 0, 0 |
| `bound0.cpp`: `char b[2][EC]; sizeof(b[0])` | 1 | 0, 0 |
| `idx_strc.cpp`: `constexpr char x = s[EC]` | 98 (`'b'`) | 97, 97 |
| `idx_ca.cpp`: `constexpr int x = c[EC]` | 1 | 7, 7 |

Question 2033 now names sizes and `case` labels. It could also name string elements and plain `const` arrays.

## Reproduced, and not

- **Reproduced:** the diff is in the source I read, and the results above. "Verified" means with the prover; everything else is the hook.
- **Tests:** B5's drafts hold a must-fail for the folded, member and walk readers. I saw none by name for the callback-table reader (46993) or for a bound. My callback programs `b7.c` and `b8.c` are refused on kwm-m5; I did not run them on an older build.
- **Not run:** the regeneration, `run_tests.py`, the self-tests, B5's drafts.
- **Not determined:** whether any existing test falls through S1. My search of `tests/` and the doc examples was by enumerator name, so it can miss one. The final proof on kwm-m5 settles it.

I wrote nothing in the worktree. The programs are under P, which may be cleared.

