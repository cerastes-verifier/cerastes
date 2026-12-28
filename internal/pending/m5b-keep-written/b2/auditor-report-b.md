# Audit B (Opus): operands of `sizeof` inside a bound (0084 C4, question 2019) and the forms that come back; half B, session b2

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written
S = W/build/m5b-keep-written/b2
P = S/auditor-B (all my programs, scripts and raw outputs)

**Builds.** After the coordinator's message I worked on `S/frozen/dev8` (checksums match). Its `c4.diff` is identical to the audited one; its `back.diff` holds the new literal rule. The base is `S/frozen/base`.
**Words.** "Verified" means the prover. "Accepted" means the no-prover hook. Exit statuses are g++-16 `-O0 -O2`, then clang++-21 `-O0 -O2`, with `-std=c++20`.

## Verdict

**C4 is not sound as built. One blocking hole in two forms (B1).** C4 accepts a call whose overload the front end picks differently from a compiler. Base refuses all of these programs.

**The other three forms that come back (lengths, `static_assert`, the left-out copy):** I found no wrong program that needs them, provided `2029.diff` lands with them (S1).

**Two older holes in `main` also turned up (O1, O2).** Neither comes from these diffs. O1 needs nothing unusual: one large decimal literal.

`c4.diff` and `back.diff` add no `inhale`, `assume` or `axiom`.

## Blocking

### B1. The overload inside `sizeof(g(...))` is taken from the front end alone

All programs have the form `int f() CERASTES_ENSURES(r, r == V) { char b[OP] = {}; return (int)sizeof(b); }`. On base every one is refused with `side_effect_not_evaluated`. On dev8 every one below is **verified**.

**(a) An alias of the C++ library picks the overload.** It is libc++'s type here and libstdc++'s in the build.

| Program (P/v) | Declarations and `OP` | V, verified | Binaries |
|---|---|---|---|
| `b_lib_streamoff.cpp` | `char g(long); int g(long long);` `sizeof(g(std::streamoff{}))` | 4 | 1 1 1 1 |
| `b_lib_openmode.cpp` | `char g(int); int g(unsigned);` `sizeof(g(std::ios_base::openmode{}))` | 4 | 1 1 1 1 |
| `b_lib_catalog.cpp` | `char g(int); int g(long);` `sizeof(g(std::messages_base::catalog{}))` | 4 | 1 1 1 1 |

- Cause: `refused_in_bound` asks only `library_class_in` and `library_name` of functions and variables. A cast or `T{}` ends C7's walk, so nobody asks about an alias or enumeration of the library.
- C4's stated reason, "its return type or the overload would be the library's", covers exactly this case.

**(b) A zero that only some compilers take for a null pointer constant.** Declarations: `char g(int* p, int k); int g(unsigned short p, long k);`

| Program | `OP` | V, verified | Binaries |
|---|---|---|---|
| P/v2/`b_long_c.cpp` | `sizeof(g((long)0, 1))` | 4 | 1 1 4 4 |
| P/v2/`b_int_p.cpp` | `sizeof(g(int(), 1))` | 4 | 1 1 4 4 |
| P/v2/`b_longb.cpp` | `sizeof(g(long{}, 1))` | 1 | 1 1 4 4 |
| P/v1/`b_int_b.cpp` | `sizeof(g(int{}, 1))` | 1 | 1 1 4 4 |

The two compilers disagree with each other, and the front end sides with one or the other depending on the spelling.

**How complete (b) is.**
- I generated 12,000 overload sets over 33 parameter types and about 120 argument spellings, and compared the selected size in all three compilers. 6,538 were valid in all three.
- 12 differ, and all 12 are `int()`, `int{}`, `long{}` or `(long)0`. Literals, enumerators, characters, `?:`, bit operations, references and structures never differed.
- `int{0}` and `long(0)` also split g++ from clang when I ran them by hand. The generator holds no library types, so (a) is outside its reach.

**Fix directions (not built).**
- Accept the call only where the callee's name has one declaration. That closes (a) and (b) together, but it flips the draft `array_bound_sizeof_call_wrong.cpp`, which pins a selected overload.
- Or, where there are several overloads, refuse an argument that names a library type, and any zero that is not the literal `0`, `nullptr` or `__null`.

**Tests.** No draft covers either form. Each needs a must-fail.

## Older than this session, in `main`

### O1. A decimal literal from 2^63 on, in C++ (unsound)

g++ gives `9223372036854775808` the type `__int128`; the front end and clang give it `unsigned long long`. In C the front end refuses it, in C++ it does not. The record on `#if` (0011) knows this literal; I found nothing about it in code.

| Program | Text | Base | Binaries |
|---|---|---|---|
| P/w/`lit_val.cpp` | `return ~9223372036854775808 > 0 ? 1 : 0;` | **verified** as 1 | 0 0 1 1 |
| P/v/`lit_plain.cpp` | `(int)sizeof(9223372036854775808)` | **verified** as 8 | 16 16 8 8 |
| P/v/`lit_bound.cpp` | the same as an array's size | **verified** as 8 (dev8 too) | 16 16 8 8 |
| P/v3/`auto_lit.cpp` | `auto x = 9223372036854775808; sizeof(x)` | **verified** as 8 (dev8 too) | 16 16 8 8 |

- C4 opens one more road to it: P/v3/`ded_bad.cpp`, `inline auto h() { return 9223372036854775808; }` with `char b[sizeof(h())]`. dev8 verifies 8, the binaries return 16 16 8 8, base refuses.
- The leaf "a literal of a standard arithmetic type" in C7 (i) accepts it, so this also concerns Audit T.
- Direction: refuse an unsuffixed decimal literal above 2^63 - 1 in C++, as in C.

### O2. B1 outside a bound, in evaluated calls (unsound)

The same overload pairs with bodies, called normally:
- **Null pointers:** `return g(int{}, 1);` verifies as 1 on base, binaries 1 1 4 4 (P/v1/`e_int_b.cpp`). `g((long)0, 1)` verifies as 4 on base, binaries 1 1 4 4 (P/v2/`e_long_c.cpp`). I found no question about overloads and null pointer constants.
- **Library aliases** (question 1617's kind): `g(std::streamoff{})`, `g(std::ios_base::openmode{})` and `g(std::messages_base::catalog{})` verify as 4 on base, binaries 1 everywhere (P/v/`e_lib_*.cpp`). 1617's entry calls it "no ordinary program known"; `streamoff` and `openmode` are more ordinary than the types it lists.

## Should fix

**S1. The new literal rule misreads a prefixed character literal, so it holds only together with `2029.diff`.**
- In `literal_texts_agree`, `L'"'` is read as a name and digit separators, and the `"` in it then opens a string. Two of them hide everything between.
- P/v3/`qraw.cpp`: `#define M (0 * L'"' + sizeof(R"(a`, line end, `b)") + 0 * L'"')`, then `char b[M]`. **Verified** as 5 on dev8; all binaries return 4 (base accepts it too).
- P/l/`qbad.cpp` does the same for ill-formed UTF-8: 2 here, 3 for g++.
- An unprefixed literal with bad bytes joined to a prefixed one is not asked at all: `sizeof(u8"a" "<C0 AF>")`, P/l/`jbad_u8.cpp`. dev8 accepts with 3, g++ says 4, clang refuses the file, and **base refuses**. So this form is newly accepted.
- `S/frozen/p3final`, which has `2029.diff`, refuses all of these. The commit with the literal rule must therefore not go in without it.
- Direction: treat `u8'`, `u'`, `U'`, `L'` as character literals, and ask for UTF-8 in every literal.

**S2. Ordinary forms that base accepts and dev8 refuses** (all fail closed). Either lift them or name them on the page.
- *Structures and objects of the C library, in C++:* `sizeof(((struct sockaddr_in*)0)->sin_addr)`, `sizeof(((struct tm*)0)->tm_year)`, `sizeof(stdin)`, `sizeof(*stdin)`, in a bound and outside. `library_name` counts every system file, although record 0020 item 6 keeps C library structures. I would lift this one.
- *Alignment of an expression:* `__alignof__(gs)` in a bound and outside, `alignof(x)` outside. Intended by C7.
- *Outside a bound:* `sizeof((x, 'a'))`, `sizeof(x ? (void*)q : q)`, `sizeof(new int)`. By C7's list.
- *Raw literal over a line's end as a macro's argument,* `sizeof(ID(R"(a`, line end, `b)"))`, also with CR LF. All binaries return 4, so it is refused although right.
- *A splice inside a macro's literal* (`#define M "ab\`, line end, `cd"`). All binaries return 5, so it is refused although right. A splice between two literals stays accepted.

## Notes, by question

1. **C4 otherwise.**
   - *Refused:* a run-time bound under a cast in an argument; `x++` under a cast, in an argument or in a temporary; a lambda; `throw`; a builtin; a statement expression; library callees at any depth; constructors, member functions, templates and `constexpr` functions (by older rules).
   - *Accepted and right in both compilers:* default arguments, a deduced return type (but for O1), a structure by value, `fn(1 / 0)`, `fn(*(int*)nullptr)`, typedef, member, matrix and file-scope bounds.
   - *`reading_bound_`:* it is set at two places, both around `constant_value` of an array bound. A named constant initialized with `sizeof(fn(1))` and then used as a bound is still refused, at file scope and in a function. I found no way to have the flag set for something that is no bound.
2. **Lengths.** 110 C++ texts (escapes such as `\N{..}`, `\o{..}`, `\x{..}`; control characters, BOM, trigraph look, delimiters, joined prefixes) compared in the three compilers. Only the raw-in-macro and bad-UTF-8 cases above differ among texts that a compiler accepts. In C raw literals are not read, which agrees with `-std=c23`. By reading, the new road gives the count only; I did not test a read of the bytes.
3. **`static_assert`.** With a lone `static_assert(IPPROTO_TCP)` in the file, the same enumerator stays refused as a bound, value, `case`, index, initializer and as another enumerator's initializer, in C++; in C as a bound and an enumerator. A type or constant that is wrong and named in a skipped condition is still refused where it is used. `static_assert(error_collate == 1)` is accepted, and neither compiler builds it.
4. **Left-out copies.** Accepted: a nested structure of integers, and one with a null pointer; both right. Refused by older rules: default member initializers, a base, a union, brace elision, a skipped designator, `mutable`, `volatile`, `const_cast`. A copy of a copy and a `static` local are accepted on base too, and right.
5. **Regressions:** S2.

**Limits.** A `sizeof` in a bound that names a local or a parameter is still refused as "kind enk_sizeof" (the implementer's report says so); most everyday operands I tried in a bound fail there on both builds.

## Reproduced, and not

- **Reproduced:** everything marked verified, with the prover through `memrun`, at most 3 at a time. The rest is the hook.
- **Corrected on the way:** my first overload comparison ran the front end without `--clang_version` and lost lines that it wraps at 80 columns. Its results are discarded; the numbers above are from the corrected run.
- **Not run:** `run_tests.py`, the self-tests, the regeneration, the drafts under `S/drafts`, and the implementer's 2,530 literals.
- **Not reached:** the escape and control-character texts in C under the hook; a wider list of library aliases than the three proved here; overload sets with library types in the generator.
- **Conduct:** two of my commands did a `cd` into my scratch folder inside the worktree, against the briefing. I wrote only under `S/auditor-B` (63 MB), and nothing of mine is still running.

