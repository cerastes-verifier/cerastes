# Audit P (questions 832, 833): refusal of `#pragma weak`, `redefine_extname`, `pack`

Snapshot `5eb40ad6c7`, binary `frozen/cp/cerastes`. Ran 11:35 to 11:48 NYC, inside the 40-minute box. [R] = I ran or read it, [I] = inferred.

## Verdict
- **The refusal itself holds.** I found no position, spelling or include path where gcc or clang acts on one of the three pragmas and cerastes accepts the file. Both commits only add refusals, and I found no regression in them.
- **The sweep beside it is wrong in two rows.** `internal/il-inventory.md:9976` says an asm label on any declaration is refused. Line 9990 says `#ident` has no effect on the program's meaning. Each gives a program that Silicon verifies and a gcc binary contradicts.
- **A third second name is missing from the sweep:** in C++, a `static` function's own mangled name.
- All three are older than these commits. The base accepts items 1 and 3 [R]. For item 2 I did not run the base; the report's table says it accepts `#ident`.

You can land the two commits. Correct rows 9976 and 9990 first, or land them with the fixes.

## Blocking (older holes, same family as 832 and 833)

**1. A local register variable with an asm label is accepted (C23).** Source `P/c/reg_asm2.c` (`P` is defined at the end):
```c
#include <cerastes.h>
int main(void)
{
  register int a __asm__("ebx") = 1;
  register int b __asm__("ebx") = 2;
  CERASTES_CHECK(a == 1);
  return a == 1 ? 0 : 1;
}
```
- cerastes `--std=c23`: rc 0, `verified`, with only warning #177 (`b` unused) [R].
- gcc -std=c23: **exit 1 at -O0, -O1, -O2, -O3 and -Os**. clang: exit 0 [R].
- One file, no `asm` statement.
- `P/c/reg_asm.c` is a second case: `register int b __asm__("eax") = 2; five(); CERASTES_CHECK(b == 2);`. It is verified; gcc -O0 exits 1, gcc -O2 and clang exit 0 [R].
- C++20 refuses `register` (#2798) [R].
- **Cause:** `src/backend/encode.cpp:33804`, `has_asm_label(a_variable_ptr)`, requires `asm_name_is_valid`. `il_def.h:11373` says that flag is FALSE when the `reg` field is the valid one, so a register label is never seen [I from the two texts and the behaviour].
- **Fix:** also refuse when `!asm_name_is_valid && asm_name_or_reg.reg != anr_invalid`. A grep of `tests/` and `doc/` finds no register asm label, so I expect no flips.

**2. `#ident` puts any assembler text into gcc's output, so it can give a `static` function an external name.** This is 832's hole through another door. Source `P/i/ident.c`:
```c
#include <cerastes.h>
void tick(void)
  CERASTES_ENSURES(1 == 1);
static int count(int again)
{
  static int n = 0;
  if (again != 0) {
    n = 8;
    return 0;
  }
  n = 7;
  tick();
  CERASTES_CHECK(n == 7);
  return n;
}
int main(void) { return count(0) == 7 ? 0 : 1; }
#ident "x\"\n\t.globl pub\n\t.set pub, count\n\t.ident \"y"
```
Other file, `P/i/other.c`: `int pub(int); void tick(void) { pub(1); }`
- cerastes: `verified` in c23 and c++20 [R]. The C++ form `P/i/ident_cpp.cpp` (`.set pub, _ZL5counti`, with `other.cpp`) is also verified [R].
- gcc -std=c23 -O0 and g++ -std=c++20 -O0: **exit 1** [R].
- gcc -O2 and clang at -O0 and -O2: link error, `pub` undefined, so no contradiction there [R].
- gcc's `.s` holds the injected lines (`.globl pub`, `.set pub, count`), and `nm` shows `T pub` at `count`'s address [R]. It also works from a user header (`P/n/ident_hdr.c`; accepted by the hook run, gcc -O0 exits 1) [R].
- `#pragma ident` with the same string is accepted too, but neither compiler acts on it here [R].
- **Fix:** record `ident_directive` and `ident_pragma` as the three handlers are recorded (`register_attributes.cpp:185`) and refuse them in a verified file. A narrower rule would accept only a string without `"`, `\` or a newline. No test or doc example uses either.

**3. C++: a `static` function called by its mangled name.** Source `P/c/static_mangled.cpp`:
```cpp
#include <cerastes.h>
extern "C" int _ZL5counti(int again)
  CERASTES_ENSURES(1 == 1);
static int count(int again)
{
  static int n = 0;
  if (again != 0) {
    n = 8;
    return 0;
  }
  n = 7;
  _ZL5counti(1);
  CERASTES_CHECK(n == 7);
  return n;
}
int main() { return count(0) == 7 ? 0 : 1; }
```
- cerastes `--std=c++20`: `verified` [R]. The written contract is true, so no false trust is involved.
- clang++ -O0, -O1, -O2: **exit 1**. g++ -O0: **exit 1**. g++ -O1, -O2: link error [R].
- The anonymous-namespace form (`_ZN12_GLOBAL__N_15countEi`, `P/d/anon_mangled.cpp`) is verified. clang++ exits 1 at all three levels; g++ does not link [R].
- **Ruling needed.** A name starting `_Z` is reserved ([lex.name]), so the program is ill-formed with no diagnostic required. I rank it blocking because 832 already treats the mangled name in `#pragma weak _Z5countv` as a hole. If you rule reserved names outside the claim, it drops to should-fix, but the record should say so.
- **Fix:** refuse a program-written declaration with C linkage whose name starts with `__` or `_` plus a capital. That also closes item 4. I saw no such declaration in tests or doc, but that was a one-line-pattern grep, not a full run.

## Should fix

**4. A user definition of a compiler helper replaces an operator.** `P/n/divti3.c` defines `__int128 __divti3(__int128, __int128)` returning 0, then checks `6 / y`.
- cerastes: `verified`. gcc and clang -O0: exit 1; -O2: exit 0 [R].
- The name is reserved in C (7.1.3). `__multi3`, `__udivti3` and `__popcountdi2` are accepted the same way [R].
- `memmove`, `bcmp` and `stpcpy` may also be defined with a contract, while `memcpy`, `memset`, `memcmp` and `strlen` are refused [R]. I have no contradicting binary for those three.

**5. Test gaps for the new rule.** No test has the pragma in a user header, or inside a macro argument or annotation. Both work today, but nothing pins them. `weak_pragma_operator.c` is refused by the base too, so it does not test this change.

## Notes
- The report says library files stay accepted. In code they are verified files (`verify_config.cpp:163-169`), so a pragma there is refused [I]. That is fail-closed; only the sentence is wrong.
- Row 9985 names two `STDC` forms, but any `#pragma STDC <text>` is accepted without a warning, including `FENV_ROUND`, which clang may act on [I]. It cannot matter now, because `double` constants are refused [R]. The row should be reopened when floating point arrives.
- A file with only a pragma and no function exits 2 with "nothing to verify": no position and no pragma error.
- `#pragma once` with identical header copies and equal mtimes: verified, clang agrees, gcc contradicts (`P/g/once_copy.c`) [R]. Record 0011 already states this as not refused.
- `#ifndef __CERASTES__` hides a `#pragma weak` from cerastes, and both binaries exit 1 [R]. The code comment says that macro is left off the refused list on purpose.

## What I found sound [R]
- **Positions:** I inserted a pragma at every token boundary of a C and a C++ program (contracts, invariants, macro arguments including dropped ones, attributes, parameter lists, between contract and body, end of file).
  - `weak`, `pack(8)` and `redefine_extname`: 2,013 positions, none accepted, all exit 2 with a position.
  - A predicate/lemma test and a ghost test: 613 more, none accepted. Many of those split a comment and failed on syntax; 219 reached the pragma's own refusal.
  - `ms_struct`, `scalar_storage_order` and `clang attribute push`: 1,062 positions, all refused (#161 or #130).
- **Spellings refused:** `# pragma`, digraph, splices (also CRLF and trailing blanks), comments between, BOM, vertical tab and form feed, `#define weak`/`#define pragma`, `_Pragma` direct, by macro and by paste, `__pragma`, `#pragma GCC weak`. A backslash plus blank ending a `//` comment swallows the pragma in all three front ends.
- **Files refused:** quoted, angled and macro includes, `#include_next`, header included twice, `#pragma once`, symlinked file and directory, `..` out of `/usr/include`, no final newline, include inside a body. `#line` markers and `GCC dependency` are refused by their own rules; I did not run `GCC system_header`.
- **Hiding in a condition refused:** `__EDG__`, `__clang__`, `__GNUC__`, `__OPTIMIZE__`, `__has_*`, `__COUNTER__`, `#cpu(...)`, and the annotation macros.
- **Layout:** 30 C forms and 39 C++ forms. gcc and clang agree on every form both compile, and every form cerastes accepts has their size and alignment. Packed, aligned, `mode`, bit-fields and `_BitInt` are refused.
- **Function attributes:** of about 60 tried, only `nodiscard` and `warn_unused_result` are accepted.
- **Ordinary headers accepted, C23 and C++20:** all the ones you listed, alone or together, plus `<string>`, `<memory>`, `<thread>`, `<mutex>`, `<iostream>`, `<complex>`, and the two Linux headers that use `pack`.
- **New tests:** the ten `unsupported_declaration` tests are refused by the new binary and accepted by the base. The first line reported matches the header in each.
- **The report's three wrong programs reproduce:** the base verifies them; gcc and clang contradict `extname_macro`, gcc `pack_zero_macro`, clang `pack_pop_unknown`. The new binary refuses all three.

## Not reached
- `run_tests.py`, the corpus comparison and the 832-only state: not run.
- `pack_system_header_pack.c`: only the hook run, not Silicon.
- macOS headers. `#pragma pack(push, n)` there could be steered by a user macro named `push`; clang and the front end both expand it, so only gcc would differ [I].
- Templates in user files are refused outright, so pragmas inside them were not fuzzed.

## Runs
- About 20 full Silicon runs, 3 at a time through `memrun`. Everything else used the zero-timeout hook. The position fuzz ran the hook at 8 jobs without `memrun`.
- No process of mine is left. I wrote nothing in the repository, so there is **no report file under `$S`**: this hand-back is the only copy.
- Probes: `P` = `/tmp/claude-1000/s/322064495391/scratchpad/prag` (scratch space, so copy what you want to keep). `run.py` and `fuzz.py` there repeat the hook runs.

