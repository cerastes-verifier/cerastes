# Re-read E2 (Opus): what changed in Commit 2 since Audit E, half B of M5b "keep what was written", session b1

## Verdict

**2025's claim does not hold on `frozen/dev20`: one hole, C++ only.** A string or character literal that touches a macro's name (`"s"EMPTY`, `"%"PRId64`) is one token for the front end and two for g++ 16.
- A wrong length verifies.
- The cause is in how the text is read, not in `string_token_written`. The same split gives a wrong verdict with no string length involved.
- It is older than Commit 2: `frozen/base` verifies y5, n3 and v1 to v3 below too (y4 was not run there).

**I found no unsound path in the rest of the diff.** That covers the notes (question 2), `judged_leaves(..., false)` (3), `written_expr` in the two checks (4) and the ten names (5). The diff `3ee6c2b8fa..kwb1-e2 -- src` adds no `inhale`, `assume` or `axiom`.

**I left two stray files in the worktree root, by mistake:** `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/a.vpr` and `a.vpr.map` (14:56:52).
- My first run used `--keep-vpr` without a path. The map names my scratch file, so they are mine.
- I did not delete them, because I may not write there. They are untracked: please run `rm` on both before staging anything.

## Blocking

### B1. C++: a literal whose closing quote touches a macro's name
- g++ 16 ends the literal there and expands the macro, with only a warning (`-Wliteral-suffix`). The front end reads a user-defined-literal suffix.
- So there is no invocation record, and `string_token_written` (`encode.cpp` 24746) sees a chain with nothing expanded.
- clang 21 sides with the front end or refuses, depending on the suffix.

y5.cpp:
```cpp
#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define s zz9
unsigned long f() CERASTES_ENSURES(r, r == 5) { char b[sizeof(XS("s"s))]; return sizeof(b); }
int main() { return (int)f(); }
```
n3.cpp, no string length involved:
```cpp
#include <cerastes.h>
#define __sep , 7,
#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)
int f() CERASTES_ENSURES(r, r == 3) { return PICK("k"__sep); }
int main() { return f(); }
```
All rows ran with the prover on dev20, and natively with `-std=c++20`. y4 and v1 to v3 are y5 with the change named.

| Program | dev20 | g++-16 | clang++-21, default flags |
|---|---|---|---|
| y5.cpp | verified, 5 | exits 7 | exits 5 |
| y4.cpp: `#define __e`, `XS("s"__e)` | verified, 7 | exits 4 | exits 7 |
| n3.cpp | verified, 3 | exits 7 | exits 3 |
| v1.cpp: `#define EMPTY`, `XS("s"EMPTY)` | verified, 9 | exits 4 | refuses it (exits 4 with `-Wno-reserved-user-defined-literal`) |
| v2.cpp: the same with `'c'EMPTY` | verified, 9 | exits 4 | as v1 |
| v3.cpp: `<inttypes.h>`, `XS("%"PRId64)` | verified, 10 | exits 11 | refuses it (exits 11 with that flag) |

- **What splits.** g++ splits at `E`, `__e`, `s`, `sv` and `PRId64`, and after `'c'`, `L""`, `u8""` and `R"()"`. It does not split at `_e` or `_E`. C is not affected: the macro is expanded, recorded and refused.
- **Fix direction.** Refuse it as `ambiguous_source_text` in C++: a string or character literal directly followed by an identifier that names a macro, system macros included. The place is beside `kSuffixCause` (`src/backend/pp_scan.cpp`, about 2282).
- A fix in `string_token_written` alone closes the length but leaves n3.cpp.
- It is not a stated residual. The page's list (`verifying.adoc`, about 1462 to 1482) has only the raw-string-prefix case, and I found no record that names it.

## Should fix (all fail closed)

1. **C3 (ii)'s text and the code differ.** The record refuses where a macro was expanded inside the stringized text. The code also refuses where none was:
   - `#define LEN(x) (sizeof(x) - 1)` with `char b[LEN(S_(ab))]`;
   - `#define M(...) #__VA_ARGS__` with `sizeof(M(q))`.

   dev17 accepts both. Either the sentence names the accepted shapes (`#param` in a top invocation, or one chain of `next(param)`), or the code widens.
2. **The version-string idiom is newly refused:** `#define V 3` with `sizeof(XS(V))`, and `XS(MAJOR) "." XS(MINOR)`. The record intends this, but it is ordinary code, so it needs a line on the page.
3. **An over-refusal in Commit 2 that Audit E's report does not list.** `char b[sizeof(u8"ab")]`, `sizeof(L"ab")`, `sizeof(R"(ab)")` and `sizeof("??=")` are accepted by base and refused by dev16, dev17 and dev20.
   - All the compilers agree on these lengths.
   - The message blames "a string of a predefined or command-line macro".
   - `u8"" XS(ab)` is accepted, so the rule is also uneven.
   - Cause: `literal_is_program_text` takes ordinary literals only. Record 0084 does not mention it.

## Answers to the six questions

1. **2025.** Broken by B1 only.
   - *Contexts:* 63 contexts for a string. `XS(NULL)`, `XS(+EMPTY +)` and `__FILE__` are refused in all of them.
   - *Fixed texts:* 787 runs, 440 accepted. They cover concatenation, prefixes, escapes, comments, splices, digraphs, trigraphs, UCNs, `__VA_OPT__`, redefinition and `push_macro`. The one difference is `XS(__DECIMAL_BID_FORMAT__)` (note 1).
   - *Random texts:* 1,343 valid ones, 608 accepted. All 12 flagged are C++ with a literal touching an identifier. In two of them g++'s length differs; in the other ten clang refuses the text.
   - *Invocations finished by later text* (`#define K "a" ID`, then `K(__FILE__)`): 418 runs. The 20 accepted ones drop the argument or stringize it unexpanded. I did not compare those 20 with binaries.
   - *`-D` macros* are refused.
2. **Notes: none can be lost.**
   - `constants_not_kept_` is only appended to. Duplicates are dropped per line, so one note always remains. There is one `Encoder`.
   - Every way out of `verify_main.cpp` before line 898 returns 2 or 3. Silicon and the kept Viper files come after it.
   - Where the old code returned on `!meets_c1`, `kept_constant` or `decimal_value` has already made a note at each of the eight sites.
   - Every caller of `lone_zero_chain` still judges the zero.
   - *Probes:* 37 contexts for object pointers and 12 for function pointers, in C and C++. They include contracts, `pure`, dead code, a failing postcondition, owning variables and designators. Every computed null is refused. Four contexts in C and five in C++ refuse a plain `0` too, so they show nothing.
   - *Exit status 2 confirmed* for a user header, two notes on one line, a note beside `#pragma weak`, `--strict-init`, `--strict-owner` and `--keep-vpr` (no file written).
3. **`judged_leaves(..., false)`: I found no unjudged source.**
   - Jumping past the declaration is refused, by `goto` and by code before the first `case`.
   - `(const struct S){1 << 31, 2}` still reports its overflow, so a compound literal keeps its obligations.
   - `sizeof(std::string)`, computed nulls and picked addresses are refused at the source's own declaration.
   - *Values:* the accepted leaf expressions copied through `struct S t = u` were verified against gcc's values in one run per type (C: 45, 45, 45 and 39; C++: 41). gcc and clang agree on all. Every failure is an obligation of the leaf itself.
4. **`written_expr`:** a missing reference yields null. Both checks then return false, and `c1_by_clause` refuses it earlier. By reading only.
5. **2027: closed.**
   - Refused: direct reads, a name split by a line splice, pasted names and `-DZZ=__INT_FAST16_MAX__`.
   - `int_fast16_t`, `INT_FAST16_MAX`, `UINT_FAST32_MAX` and `std::uint_fast32_t` verify with glibc's 64-bit values.
   - No accepted route through `<stdint.h>`, `<inttypes.h>` (`PRI` and `SCN` too), `<atomic>` or `<limits>` has a width that differs between gcc and clang.
6. **Audit E's programs on dev20.**

| Program | Result |
|---|---|
| q1.c, q2.cpp, q3.cpp | refused, `unsupported_expression` (the array-length gate) |
| q8.c | refused, `config_macro_read`, at both reads |
| q4.c, q9.c | still verified (prover) |
| q5.c, q6.c, q7.c | still accepted (no-prover hook) |

The last two rows are the 2026 family, open by plan. `sizeof(S::m)` and `using A5 = std::array<char, 5>` are refused as the record now says.

## Notes

1. **Names that gcc alone predefines** are accepted inside `XS()`: 141 in C and 145 in C++ (hook). For `XS(__DECIMAL_BID_FORMAT__)` the front end has 23 and gcc 2. Record 0011 item 4 states this residual ("the long tail of reserved implementation names"), but C3 (ii)'s "no predefined macro" means the front end's set only. One clause would say so.
2. **GNU C mode.** `#define R` with `sizeof(R"(\n)")` verifies as 4. gcc-16 without `-std` exits 3, and with `-std=c23` exits 4. The page states this residual.
3. **Tests.** By file name, `S/drafts/commit2` has a must-verify and a must-fail for each changed rule. I did not run them. B1 needs its own must-fail, for the length and for the n3.cpp form.

## Reproduced, and not

- **Reproduced.** `S/dev`'s `encode.cpp` equals `refs/tmp/kwb1-e2`, and dev20's checksums match. Every program above ran on dev20.
- **Departure from the briefing.** Prover runs went one at a time through `memrun`. The no-prover runs went 3 or 4 at a time, outside `memrun`.
- **Not run.** The regeneration, the rejection texts, the 62 wrong programs, `run_tests.py` and the self-tests. "Texts unchanged" on dev20 is therefore C3's claim, not mine.
- **Not determined.** Whether verified code can read a size excused by position in `reject_library_size` (I made no new probe), and whether other token splits exist in C++ beyond literal suffixes. A generated token-level comparison of the front end, g++ and clang on touching tokens would settle the second.

My scripts and programs are in `/tmp/claude-1000/s/676674575445/scratchpad/e2/`: y4 and y5 in `w/`, n3 in `v/`, v1 to v3 in `u/`. The scratchpad may be cleared.

