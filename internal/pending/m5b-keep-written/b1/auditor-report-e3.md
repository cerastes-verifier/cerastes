# Re-read E3 (Opus): `string_token_written` as widened by edg-backend-C4, half B of M5b "keep what was written", session b1

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1. Everything ran on `S/frozen/dev21`; its checksums match, and its `cerastes` equals `S/dev/build/cerastes`.

## Verdict

**Not sound as it stands: one blocking hole, C++ only (B1).** A name that only libstdc++'s headers define as a macro leaves no invocation record. The rule reads "no record" as "nothing was expanded".
- Wrong lengths verify, and g++ 16 and clang++ 21 agree with each other against us.
- The `#param` form of the hole is older: base and dev20 accept it.
- The `__VA_ARGS__` form and the form inside a `<cerastes.h>` macro are new with this change: dev20 refuses both.

**The widening itself held.** I found no wrong length from white space, variadic lists, chain shape, or `<cerastes.h>`'s own expansions. The diff adds no `inhale`, `assume` or `axiom`.

## Blocking

### B1. A macro that only the other C++ library defines
cerastes reads libc++. g++ 16, and clang++ 21 by default on this machine, read libstdc++. libstdc++'s `<string>` defines `LC_ALL`; libc++'s does not.

v_string.cpp:
```cpp
#include <cerastes.h>
#include <string>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
unsigned long f() CERASTES_ENSURES(r, r == 7) { char b[sizeof(XSTR(LC_ALL))]; return sizeof(b); }
int main() { return (int)f(); }
```
v_old.cpp: the same with `S_(x) #x`, `XS(x) S_(x)`, `XS(cerastes_old(LC_ALL))` and `r == 49`.

| Program | dev21 | g++-16 | clang++-21 | dev20 |
|---|---|---|---|---|
| v_string.cpp | **verified, 7** (prover) | 2 | 2 | refused |
| v_old.cpp | **verified, 49** (prover) | 39 | 39 | refused |
| `XS(LC_ALL)`, `<string>` | accepted, 7 (hook) | 2 | 2 | accepted; base too |
| `XSTR(LC_ALL)`, `<memory>` | accepted, 7 (hook) | 2 | 2 | not run |
| `XSTR(EXIT_FAILURE)`, `<cmath>` | accepted, 13 (hook) | 2 | 2 | not run |
| `XSTR(cerastes_old(NULL))`, `<cmath>` | accepted, 45 (hook) | 49 | 49 | not run |
| `XSTR(a, EAGAIN)`, `<stdexcept>` | accepted, 10 (hook) | 6 | 6 | not run |

"Hook" means the no-prover hook; the dev20 and base results are from the hook too.

**The cause is wider than strings.** v_def.cpp verifies with the prover, and both binaries return 1:
```cpp
#include <cerastes.h>
#include <string>
#ifdef LC_ALL
#define V 1
#else
#define V 2
#endif
int f() CERASTES_ENSURES(r, r == 2) { return V; }
int main() { return f(); }
```

**How many names.** I compared `-dM -E` of the two libraries over 43 headers, counting names that do not begin with an underscore and that only g++'s dump has:

| Header | Names |
|---|---|
| `<string>`, `<memory>`, `<bitset>` | 27 each, all `LC_*` |
| `<cmath>` | 41 (`NULL`, `EXIT_FAILURE`, `RAND_MAX`, ...) |
| `<stdexcept>` | 188 (`errno` values, `BUFSIZ`, ...) |
| `<iterator>` | 320 |
| `<thread>` | 10, at least some already in group H |

The other direction is larger: about 700 names for `<array>`. There a string is refused, because a record exists (`EOF` with `<string>` is refused). An `#ifdef` on such a name should have the same problem as v_def; I did not run one.

**Not a stated residual, as far as I found.** Record 0011 item 4 excuses reserved names only. It says the public names that differ are group H, but `LC_ALL`, `EXIT_FAILURE` and `EAGAIN` are not in `src/backend/config_macros.cpp`. My reading is that group H missed names that arrive through transitive includes.

**Fix directions, for you or the owner:**
- *Closes the whole class, v_def too:* extend group H from a per-header comparison, both directions.
- *Closes only the length:* where the stringized text went through an expansion (any chain, or `__VA_ARGS__` handed on), refuse an identifier in it that either library's public headers define as a macro. `#x` applied directly to the written argument is safe.
- *Smallest step tonight:* return to dev20's rule. That removes the two new forms but breaks the self-test and leaves the older `XS(LC_ALL)`.

## Should fix

1. **The widening carries question 2029 further** (a literal touching a macro's name, C++).
   - With `#define s zz9`, `XS(cerastes_old("s"s))` is refused by dev20 and accepted by dev21: 45 here, 49 in g++, 45 in clang.
   - 2029's fix must also look through a line splice. `XS("s"\<newline>s)` is accepted: 5 here, 7 in g++, 5 in clang.
   - `XS("s"cerastes_seq_len(a))` is accepted by dev20 and dev21: 23 here, 47 in g++; clang refuses the text.
2. **The new forms have no test under `tests/` (invariant 2).**
   - `constant_written_string_lengths.c` and its `_wrong` twin have only `#x` and `XS(x)`.
   - `reject_constant_stringized_space_wrong.c` has one variadic line, and what it refuses is a program macro in the argument.
   - `#__VA_ARGS__`, `__VA_ARGS__` handed on, and a `<cerastes.h>` macro inside need a must-verify and a must-fail. Today only the self-test in `scripts/test_run_tests.py` covers them, and only for acceptance.
3. **Record 0084 C3 (ii) is behind the code.** It still says "`#param`" and "with no other invocation in it". It needs `__VA_ARGS__`, the refused forms (`, ##__VA_ARGS__`, `__VA_OPT__`, GNU `args...`) and the `<cerastes.h>` exception. The code comment "no other macro was invoked anywhere, so none inside the argument" is true for the front end only, which is B1.

## The four questions

1. **Variadic chains and `<cerastes.h>` macros: no wrong length found.**
   - *Redefinition and `push_macro`:* a chain redefined after its use is still judged by the definition in force at the use (two programs, both refused).
   - *Names as arguments* (`OUT(XS, + E +)`) and *invocations finished by later text* (`K(a)(+ E +)`): refused.
   - *Shadowing:* `#undef` or `#define` of `cerastes_whole`, and `#define cerastes_seq_any_`, are refused (`annotation_macro_changed`).
   - *Macros that read differently in the two readings* (`CERASTES_PURE`, `CERASTES_CHECK(a)`, `cerastes_unfolding`, `CERASTES_ATTRIBUTES_`) pass this function. The two-readings comparison refuses them (`annotation_changes_program`), so the rule depends on that check.
   - *`CERASTES_RUN_CONTRACTS`:* `cerastes_old(a)` is another text there. Record 0008 (S17, item 2) states that what is verified is the build without it. Not a finding.
2. **System, predefined and `-D` macros inside a `<cerastes.h>` argument.**
   - Refused: `NULL` from `<stddef.h>`, `PRId64`, `INT64_C(1)` two levels deep, `__LINE__`, `__CHAR_BIT__`.
   - The exception is B1, where the front end never saw a macro.
   - `-D` macros: not run again. By reading, they refuse before the new code.
3. **Invocation records.**
   - *Directives inside the argument:* `#define`, `#undef` and `#if 0` give equal lengths. `_Pragma` is refused.
   - *Line splices:* equal.
   - *A program header included twice, with the chain macro redefined between:* refused, so it shows only that this fails closed.
4. **What `compare4.py` does not generate.**
   - Any header but `<cerastes.h>`, so B1 could not show.
   - Names of the program's own function-like macros without parentheses, `<cerastes.h>` names as arguments of its other macros, and literals touching a name.
   - Texts that only one of the two compilers accepts are dropped, which hides the third case of should-fix 1.
   - Its 27 macro definitions are fixed.
   - I found no result file of it on disk and did not rerun it, so its "0 accepted and wrong" is C4's claim, not mine.

## My generated comparison

The contents of the strings, not only the lengths, were compared by preprocessing with the front end, gcc 16 and clang 21, in C23 and C++20. dev21 (hook) ran on the texts that differ.
- **Hand-made texts:** 10,656. Equal: 5,680 in C, 5,826 in C++. Differing: 485 and 503. I ran a random 400 of each; **none was accepted**, and 188 were not run.
- **Random chains and texts** (six seeds, about 88,000 texts per language): 35,990 equal and 522 differing per language. All 522 were run; **none was accepted**.
- **Not vacuous:** of 480 equal texts sampled, 276 were accepted.
- **Limits:** a bit over half of the random texts were not a plain string for the front end (errors, or a string beside other tokens) and were not compared. An early small run did accept one differing text; it is the 2029 family.

## Notes

1. `XSTR(cerastes_old(__DECIMAL_BID_FORMAT__))` is newly accepted (dev20 refuses it): 81 here, 39 in gcc, 81 in clang. This is record 0011's stated residual for reserved names.
2. `XSTR(cerastes_seq_of(FN,FN))` with `#define FN(x) x` is refused although all three agree on 69: the body calls `FN`. Fails closed.
3. `char b[sizeof(XSTR(R"(a<newline>b)", c))]` in C++ stops the front end with an internal assertion (`util.h` 3796). It fails closed; I did not look further.

## Reproduced, and not

- **Reproduced:** everything in the tables. v_string, v_old and v_def ran with the prover through `memrun`, one at a time. I wrote nothing in the worktree.
- **Not run:** the regeneration, the rejection texts, `run_tests.py`, the self-tests, `compare4.py`, and v_def on base.
- **Not determined:** whether a clang build with `-stdlib=libc++` agrees with us on B1 (by the macro dumps it should), and how many of the listed names change a length or an `#if` in practice. A per-header `-dM` comparison of both libraries, in both directions, would settle the second.

Programs are in `/tmp/claude-1000/s/676674575445/scratchpad/e3/h/`; the scripts `pp.py`, `r2.py` and `s1p.py` are one level up. The scratchpad may be cleared.
