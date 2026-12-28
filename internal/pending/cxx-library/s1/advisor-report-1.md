# Advisor (Fable) report 1: the read of record 0083 before filing (saved by the orchestrator from the hand-back)

**Verdict: proceed after the changes. Record 0083 must not be filed as drafted: item 4 (a) and item 10 are unsound as worded, and the check of item 4 looks one way only. Seven questions settled with text; two are the owner's; four settled answers go to him for review.**

No prover was run. Every "wrong arm" below is measured at the preprocessor: the scratch front ends against g++ 16, g++ 15 and clang 21 over both libraries. Five ready programs are in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/advisor/confirm/` for one prover run each. I did not write the report file (your brief says you do); the probes and a README are in `.../s1/advisor/`.

## Your seven differences
1. Item 7 on macros, "for the library that the line names and for no other": right; it is the owner's 2032 (a) as he answered it.
2. "No complete list", bug 0043 named: right.
3. 0084's excuse by position ends: right. It was an exemption inside `reject_library_size` (`src/backend/encode.cpp:21951`) and goes with that function. But see Q7.1: `library_class_in` must stay.
4. Group H with names through other headers: right; keep it as a check (Q3).
5. Items 4 (c) and 10: Q6.
6. Whole set of public macros: right direction, but one-sided (Q1.4).
7. The 34 rows as known rows: right, under conditions (Q7.2). A further refusal is not owed: 0084 C1 to C3 are that refusal.

## Q1. Item 4 as a proof
**Soundness: unsound as drafted, in two ways; both have a fail-closed text. Settled.**

1. **Blocking, part P. `VLIBC_CSTDLIB` defined by the program.** The draft puts `#include_next <cstdlib>` inside the forwarder's guard. Then `#define VLIBC_CSTDLIB` / `#include <cstdlib>` / `#ifdef EXIT_FAILURE` takes the arm no compiler takes, under libstdc++ 16, 15 and libc++ 21 (`advisor/p1/g1.cpp`; the base driver without a forwarder is right). `-DVLIBC_CSTDLIB` does the same; item 2 of 0011 does not refuse it.
2. **Blocking, part P. The pass-through macro defined by the program, under libc++.** The forwarder undefines `_GLIBCXX_INCLUDE_NEXT_C_HEADERS` unconditionally. With `#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS` before `<cstdlib>`, clang with libc++ keeps the macro and the front end loses it (`advisor/p8/f09`, `f10`: 947 against 435). Contrived (a reserved name), but it is the case you asked about.
3. **Fix for both, measured.** With the text below, 15 forms are equal: g++ 16, g++ 15 and clang against the front end on libstdc++ 16 and 15, clang against the front end on libc++ 21, including the three vlibc guards predefined and the macro predefined (`advisor/p8`, 9 bits). Not measured: libstdc++ 14, macOS, C mode, `<string.h>` forms; your `shim_fingerprint.py` must repeat it.
   **Item 4 (a), replace with:** "(a) The shim directory gets `cstdlib` with exactly these directive lines: `#include_next <cstdlib>`; `#ifndef VLIBC_CSTDLIB`; `#define VLIBC_CSTDLIB`; `#ifdef _GLIBCXX_INCLUDE_NEXT_C_HEADERS`; `#include <stdlib.h>`; `#else`; `#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS`; `#include <stdlib.h>`; `#undef _GLIBCXX_INCLUDE_NEXT_C_HEADERS`; `#endif`; `#endif`. The library's header is forwarded to before the guard, as in (b): a program that defines `VLIBC_CSTDLIB` still reads the library's `<cstdlib>` and loses only the contracts. The macro is libstdc++'s own, by which its `<cstdlib>` passes through its `stdlib.h` wrapper; the forwarder defines and undefines it only when it is not already defined, so it never undefines what the program or an outer header defined." Keep your sentence on `using std::abs;`. Add: "`vlibc_contracts.py` and `check_vlibc_headers.sh` admit the file by this text, not by its name alone."
   This differs from the tried file that 2123 rested on: log it for the owner's review.
4. **Blocking, part P. The check is one-sided.** "A public name that only the front end has is red" would not have caught finding 1 (the front end has fewer) or finding 2 (a reserved name). **Replace the check's sentence with:** "The check compares three things, in C23 and C++20, over every row: (i) the fingerprint of overloads and guards, front end against g++ and clang; (ii) every macro, reserved names included, of the front end with vlibc's directories against the front end without them: a name on one side only, or with another text, is red unless the script lists it with its reason (vlibc's guards, the names of `<cerastes.h>`); (iii) the public macros of the front end against both compilers, in both directions (listed: `linux`, `unix`). Forms: each header alone and in pairs; a later `<stddef.h>`; each guard of vlibc defined first; the pass-through macro defined first; each platform guard defined first."
5. **Should state, part P. (b) closes an older hole of `main`.** With the pinned vlibc, `#define VLIBC_STDLIB_H` before `<stdlib.h>` cuts the platform's header off for cerastes alone; `#ifdef EXIT_FAILURE` takes the wrong arm (`advisor/p1/g2.cpp`: wrong on the base driver, right with (b)). 0046 item 4's audit S1 saw only the lost contracts. Add to (b): "This also closes an older hole: a predefined guard of vlibc used to cut the platform's header off; it now gives the platform's header and no contract." Tell the owner with 2126; it is in `main` until part P lands.
6. **Note, macOS.** With (b) the shim's body can be read from inside the platform's header when that header includes itself by name. From memory, the SDK's `<strings.h>` includes `<string.h>`; I could not read the SDK. Name it in the handoff's macOS reading list.
7. **The outer-header case.** In libstdc++ 15 and 16 the macro is defined only around `#include_next <stdlib.h>` or `<math.h>` (`cstdlib` 82-84, `cmath` 54-56, `bits/std_abs.h` 43-48), which pass the shim by. `<cerastes.h>` includes nothing. The conditional form covers it anyway.
8. **A user `-I` directory with its own `stdlib.h`: not the forwarder's fault, but an older hole. The owner's (O2).**

## Q2. Files of another row
**Soundness: fails closed. Settled: refuse; agrees with your recommendation, with three additions.**
- The build reads the same absolute path, so no wrong arm is shown. But the line would name one library for a unit that read two, and no check covers a mix.
- **Add to item 5:** "A unit that read a file under the library directories of another row than the chosen one is refused, exit status 2, at the `#include` line of the program's text that reached it, before the version is compared: the internal error is for a table out of date, never for a program. `-I` of a directory that is, or lies under, a library directory of any row is refused on the command line. The version macro compared is the definition that a file under the library's directories made, not the macro's last state."
- Why the order matters: `#include` of 15's `c++config.h` by path under row 16 defines `_GLIBCXX_RELEASE` 15 first, which would otherwise be exit 3 from a user's program.
- Alternative: leave it; the line then says something false. Session 2, with item 5.

## Q3. A kept check for macros
**Soundness: no soundness content in having it; without it 2032's closing rests on one measurement. Settled: yes; agrees, but earlier.**
- "The same headers" is not a proof: the headers branch on the reader's predefined macros, and the front end's differ from g++'s. Step 0's item 6 is the support, so it is kept, like the values.
- Home: session 2, as the kept form of item 8's re-measurement; 2032 is not logged closed before it exists. Session 3 at the latest.
- It also compares the `__cpp_*` and `__cpp_lib_*` families; the three known names stay listed as open (the owner's 672 (ii) and 2112).
- **Item 7:** "2032 closes with part W's switch and this check; 1615 and 1617 with part S."

## Q4. Item 3's rule
**Soundness: fails closed with the additions; without them an unmeasured library is read. Settled, for the owner's review (it narrows 2110).**
- What passes today and is unsupported: an answer naming a library no check ever ran on (another prefix, another major). Items 4 and 7 hold "over every row of the table" only.
- **Add to item 3:** "The library's entries must be, as canonical paths and in order, the library directories of one row of the table; `--compiler=` chooses a row by asking. `-stdlib=` is passed only when `--stdlib=` stands on the command line (the default is not 'named'). The answer holds exactly one of the two version macros, the named library's if one was named. The compiler is asked without the build's own options and in cerastes's environment; what a build adds (`-stdlib=`, `--gcc-install-dir=`, `-isystem`, `-I`, `CPLUS_INCLUDE_PATH`) is not seen: stated."
- Measured: g++ 16 refuses `-stdlib=libstdc++` as well as `-stdlib=libc++`. If the default counted as named, `--compiler=g++-15` could never work, against the plan's acceptance.
- Alternative: take any directories (the plan's 2110): that accepts an unmeasured library, which is the owner's to accept. Session 4.

## Q5. Item 6
**Soundness: no content for cerastes's verdict; the protection it promises does not hold as written. Settled (text); session 4.**
- **The line passes and a size differs, libc++ 21 (binaries run, `advisor/p7`):** `-D_LIBCPP_ABI_BOUNDED_ITERATORS` (`span` and `string_view` iterators 24 for 8), `..._IN_STRING`, `..._IN_VECTOR`, `..._IN_STD_ARRAY` (16 for 8), `-D_LIBCPP_ABI_BOUNDED_UNIQUE_PTR` (`unique_ptr<int[]>` 16 for 8), `-D_LIBCPP_ABI_OPTIMIZED_FUNCTION` (`std::function` 32 for 48). `_LIBCPP_ABI_VERSION` stays 1.
- **libstdc++ 16:** `-D_GLIBCXX_DEBUG=_GLIBCXX_DEBUG` passes the spelling test and gives `std::vector<int>` 56 bytes.
- Not measured, reasoned: the same major from another installation or patch level passes (`__GLIBCXX__` is 20260322 here; only the major is compared).
- **Replace "a closed list":** "The list is completed by the il-analyst by measurement before part B (every name the library's headers test and do not define, set on the command line, against the value probe and the public macros), and part B's self-test runs each one. Known: the five above and, for libc++, the six `_LIBCPP_ABI_*` names. Stated limits: a name tested by its spelling passes when the build defines it as itself or undefines it before the line; the line names the major only."
- **Exemption, replace the sentence:** "Exempt is exactly an invocation of one of the two macros whose name stands in a verified file's text outside every other macro's invocation and replacement list and outside a directive, with one argument that is a decimal literal. Every other read of the two names (without arguments, in `#if`, `#ifdef`, in a replacement list, as another macro's argument, stringized, pasted) stays refused."
- `#define static_assert(...)` before the line is already refused by 0011 item 4's rule on program macros in a protected file.

## Q6. Items 4 (c) and 10
**(c). Soundness: sound for what it claims; leaves one older hole. Agrees with 2126 (a). The residual is the owner's (O1).**
- The protocol holds, measured: gcc 15 and 16's and clang 21's `<stddef.h>`, C23 and C++20, libstdc++ and libc++ 21's wrapper, through `<vlibc/...>` and through the shim in the front end. No `offsetof` or `unreachable` before, and a later `<stddef.h>` gives everything (`advisor/p5`, `p6`). glibc has no `<stddef.h>` of its own.
- Not measured: libc++ 18 to 20, clang 20 and 22, the macOS SDK. The check on those CI profiles covers them.
- **Residual:** where the program made the platform's header a no-op (`#define _STRING_H` before `<string.h>`), `NULL` comes from the shim alone: defined for the front end, not for gcc or clang, in C23 and C++ (`advisor/p6/bn.c`, `p5/n2.cpp`). Today's shim leaks all of `<stddef.h>` there. **Add to (c):** "Not closed, stated: under a platform guard that the program defined, `NULL` and `size_t` come from the shim alone."

**10. Soundness: unsound as a closing rule. Does not agree with 2127 (a) as worded. Settled: widen from "tests" to "reads"; session 2.**
- Reads that are no conditional, all passing the draft (`advisor/p4`, C23):
  - `#define NE(...) __VA_OPT__(1) + 0`: `NE(CERASTES_H)` is 0 here and 1 in gcc and clang.
  - `XS(VLIBC_STRING_H)` has 1 byte here and 15 there.
  - A program's own function `CERASTES_H` declared before `<stdlib.h>`: its call leaves no call here.
  - A program's own function `CERASTES_CHECK`: its call becomes `[[cerastes::check(n > 0)]];` with no diagnostic. The two readings agree, since both go through the shim.
- `__has_include` is refused already (0075 item 10).
- **Replace the rule sentence:** "A verified file of the program whose own text reads such a name is refused, where 'reads' is record 0011 item 4's: the name as an identifier anywhere but as the macro name of a `#define` or `#undef`, with its routes for a pasted name and an expansion record. Not refused: a read after an `#include` line, in a verified file of the program and processed by the front end, by which the build reads the defining file too: for a name of `<cerastes.h>`, a line naming `<cerastes.h>` or a `<vlibc/...>` header; for a guard of vlibc, a line naming that header as `<vlibc/...>`. A bare `<stdlib.h>`, `<string.h>` or `<cstdlib>` is no such line. The line counts whether or not the front end read the file again."
- **Correct programs at risk:** `#include <stdlib.h>` then `#include <cerastes.h>` is nearly every test. 0011 says a guarded header not read again leaves one record, so recognising the own include from file records would refuse them all. Make it the first must-verify test. Also refused though harmless: `#ifndef CERASTES_H` with empty fallbacks.
- Expected flips: about eight test files hold such a name with no own or quoted include, mostly in comments. Session 2 measures; any flip is the owner's.
- Item 10 amends 0011 item 4, "Not on the list, on purpose" (a program that tests a guard "differs on purpose"). Add it to the header.

## Q7. Forgotten
1. **Blocking for part S. `library_class_in` must stay.** 0084 C6's reader calls it (`encode.cpp:28023`, `names_library_function`); the plan's Commit 4 removes it. **Add to item 7:** "Only record 0020's item 6 ends, and with it 0084 C4's 'a library class's size' in a bound's operand. These stand: 0084 C6, whose reader keeps `library_class_in` (only `reject_library_size` and its calls go); C4's condition on a call; C1's refusal of an enumerator of an enumeration that no verified file declares (2033); record 0018 item 2. Part S waits for all of half B (2125 (a))."
2. **Should fix, part S. The values bullet over-claims.** **Replace:** "over libstdc++ 14, 15 and 16 the front end gives the compilers' verdict on all 948 probed rows; over libc++ 21 on all but 34. A differing row is red. The script may list a row as known only when its expression is a library call that the front end folds, by its text and the bug's number; a row of a size, an alignment, a type or an enumerator has no such list; a listed row that agrees again is red. The nine routes of `edg-backend-A/wide/` are kept as must-fail tests tied to libc++."
3. **Should fix, part T (now). Unmeasured majors.** Item 1 gives a row to any installed version; only 14, 15 and 16 are measured. **Add:** "A row is made only for a major that the project measures (the majors of `scripts/ci_toolchains.toml`); another major gets no row and bootstrap says so." Fails closed; for the owner's review.
4. **Notes.**
   - Context says 457 public macros, item 7 says 738 and 257: say which measurement each is.
   - `internal/pending/cxx-library/s1/` is cited and does not exist yet.
   - The Tests section must name the tests the plan predates: 2032's, items 4 (a) to (c), item 10, Q2's refusals.
   - A future shim `math.h` needs a `cmath` forwarder (`cmath` uses `#include_next <math.h>`).

## The owner's
- **O1 (unsound, older, in `main`, contrived): `NULL` under a predefined platform guard.**
  - (a) The shim drops its `<stddef.h>` and relies on the platform's `size_t` and `NULL`. It closes the class without the `__need_` protocol, and flips `test_vlibcs_contracts_hold_when_the_platforms_header_is_skipped_in_cpp` from verified to refused.
  - (b) vlibc's contracts say `nullptr`. No flip, but more vlibc change than 2116 allows.
  - (c) Stated.
  - Default until he answers: (c) as in the text above. Home: part P if he answers in time, else the next vlibc session.
- **O2 (unsound, older, in `main`, outside the row): user `-I` is searched last.** `verify_main.cpp:671` appends it after every system directory (0046 item 2). With a `limits.h` or `stdlib.h` in a `-I` directory every compiler reads the user's file and the front end the platform's (`advisor/p3`). I found no refusal and no statement on the page.
  - Fail-closed fix: refuse a header taken from a system or library directory while a user `-I` directory holds that name.
  - Default: stated in the handoff and on the page. Home: session 2's file walk, if he agrees.

## Checked
- Read: the brief, the draft, the state log to 05:07Z, plan sections 0 to 3 and 7, the planning README, cold read 2, Step 0's report, 0011 items 2 to 4, 0046 items 2 to 4, 0020's amendment, 0084 C1 to C6, questions 2032, 2103, 2121 to 2123, the standing rule, `verify_main.cpp` 286-306 and 495-765, `verify_config.cpp`, `cerastes.h`'s macros, libstdc++ 16's `cstdlib`, `stdlib.h`, `cmath`, `std_abs.h`, clang 21's and libc++ 21's `stddef.h`.
- Taken from the brief unverified: Step 0's counts; that 2126 and 2127 went by the 15-minute rule.
- Not read: the il-analyst's report (not on disk), cold read 1, the surveys.

## Needs
- One prover run each of `advisor/confirm/c1` (with `S/bin/cerastes-x-s16`), `c2`, `c4` (`-I advisor/U2`), `c5` and `c3` (with `W/build/cerastes`), if you want verdicts before telling the owner.
- The new fingerprint forms on libstdc++ 14 and on macOS.
- The SDK's `<strings.h>` and `<stddef.h>` read in the macOS job.
- In session 2, a count in translation-unit order of tests that read a name of item 10 with no own include before it.

