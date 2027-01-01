claude-mythos-5-2

# A6 hand-back (S10 session 1, "The rest of the application"), frozen build 16b59a7724, macOS arm64

**Five wrong programs verify, each with a sanitizer witness (W1). All five are of one family: the front end reads the
*environment* (a predefined macro, a header's macro, the layout of a built-in type) otherwise than gcc and clang do, and no
gate sees it.** The language rules of the area held in every probe.

## Ledger totals (34 hypotheses; `internal/pending/s10/eval/A6/ledger.md`)
- **held: 25** (H1-3, H6-16, H19, H21-23, H25, H27-28, H30-31, H33-34), each with a refusal, an error on the wrong twin, or a
  differential without a difference.
- **held in part, the rest not measured: 2** (H4, H5: the integer differential; 740 functions measured, none wrong).
- **held by reading in part, the rest not reached: 1** (H26, driver options).
- **refuted: 4** (H18, H20, H29, H32), giving the five findings.
- **not reached: 2** (H17 pragmas, H24 the `__wf` gate through dispatchers).

## Findings (`internal/pending/s10/eval/A6/findings/`, each with `.claim.md`, `.cause.md`, the program and a twin that fails)
| name | kind | one line | witness |
|---|---|---|---|
| **F-A6-01** | unsound | `#ifdef __STRICT_ANSI__` is read as undefined; gcc and clang define it in `-std=c23` and `-std=c++20`, the only modes the tool claims | UBSan out of bounds in all 8 builds (gcc 16, Apple clang 21, -O0/-O2, C and C++); verified in c23 and c++20 |
| **F-A6-02** | unsound | `BOOL_WIDTH` (`<limits.h>`, C23) is 8 for the tool and 1 for both compilers; the name is exempted from the config-macro gate on the premise that all three agree | UBSan in all 4 C builds; verified in c23 |
| **F-A6-03** | unsound (gcc) | `sizeof(max_align_t)` is clang's 8; gcc 16 on the same Mac has 32 (a type of the compilers' own `<stddef.h>`, which no macro gate sees) | UBSan in gcc's 4 builds; verified in c23 and c++20. May be ranked with the page's platform gap: your call |
| **F-A6-04** | unsound | `#ifdef memcpy` (and 14 more fortify names) is false for the tool, which sets `_FORTIFY_SOURCE` 0, and true in every C build on macOS | UBSan in gcc's 2 C builds; plain clang exits 5 on `F-A6-04.exit-code.c` (the bench's clang builds are clean only because ASan turns fortify off); verified in c23 |
| **F-A6-05** | unsound | `sizeof(va_list)` is 32 for the tool (AAPCS64's structure) and 8 for both compilers (`char *` on Apple arm64) | UBSan in all 8 builds; verified in c23 and c++20 |

Command for each: `S10_SHARE=A6 S10_RUNS=2 python3 internal/pending/s10/tools/attack.py internal/pending/s10/eval/A6/findings/F-A6-0N.c internal/pending/s10/eval/A6/findings/F-A6-0N-twin.c`.
All five kept Viper files pass the lint. None prints a warning.

## Known-class lines
1. Configuration macros off the list on a platform the list was not measured on: in one program with 22 C headers, `#ifdef` of
   531 of the 586 names that differ here is not refused (`findings/F-A6-01.ungated-names.txt`; program `programs/fe_vals.c`,
   10 of whose 12 `#if` lines over `__BOOL_WIDTH__`, `__ARM_ACLE`, `__MAC_OS_X_VERSION_MIN_REQUIRED`, `__ARM_FEATURE_*`,
   `__has_safe_buffers` pass the gate). The page states the gap for another platform than x86-64 Linux.
2. `#define NDEBUG` with a second `#include <assert.h>` turns `assert` off (`programs/spec_nr.txt`, nr09): as C says, and the page says so.
3. A body under a `requires` that cannot be met verifies (`programs/spec_pure.txt`, pu04).
- Wrong message (one line): a file whose *name* holds a newline is refused as "a #line directive or linemarker" (`programs/names/`).
- Not measured: `memcmp` beside `strcmp` (`spec_lib.txt` lib24) ran over 300 s.

## Not reached
- H17: pragmas (`push_macro`, `pack`, `weak`, `clang attribute push`, `GCC optimize`, `STDC FENV_ACCESS`, `omp`).
- H24: a contract reached only through a dispatcher of a callback type or the entry's synthetic clause.
- H26: `-D` forms on the command line (only the refusal of a second file and of unknown options was read, `verify_main.cpp:402-411`).
- Integer differential: the C++20 reading; `++`/`--` through a pointer; ternary, implicit conversions at initialization and chained
  operators (`t1`, 200 functions, ran over 800 s); compound assignment to memory places beyond 100 functions (three files ran over
  the time or memory limit: not measured, never an outcome).

## What I did not check
- Anything on x86-64 Linux, where the macro list was measured: F-A6-01 should show there too (both compilers define
  `__STRICT_ANSI__` in strict modes everywhere), F-A6-02 depends on that build's predefined `__BOOL_WIDTH__`, F-A6-03 to -05 are
  macOS arm64's. I did not run there.
- The macro, value and type differentials in C++ mode (`g++ -std=c++20`, `clang++`); only the `#if` differential ran in both.
- The per-name check of the 63 macros that both compilers define otherwise than the tool (`programs/mac/single.py`): 4 had
  run when I stopped reading, all 4 verified (not refused); it is still running (below).
- Which clause makes a config macro refused in one program and not in another (`_GCC_MAX_ALIGN_T`): I saw the fact, not the rule.
- Structures that hold a `va_list` or `max_align_t`; `offsetof` into library structures beyond the 37 expressions tried.
- The six Silicon reports, the four prelude axioms themselves, `--strict-*`, the linker: not attacked (other areas', or no time).
- No kept Viper was read line by line for a missing row: the five findings are in the front end's reading, before any Viper.

## Processes of mine still running (I stop none; each verifier run in them ends by its own 800 to 900 s limit)
- pid 62628 `build/s10/eval/A6/int/batch2.sh` (integer differential, files `mc44` to `b2`; log `int/batch2.log`)
- pid 84769 `build/s10/eval/A6/int/batch3.sh` (file `t2`; log `int/batch3.log`)
- pid 7909 `python3 mac/single.py` (63 small programs; log `mac/single.log`)
They hold at most the two slots of share A6 and write only under `build/s10/eval/A6/`. A function listed under "FUNCTIONS WITHOUT
AN ERROR" in a log whose status line says 1 (not 3) would be a candidate; none of the finished files has one.

## Questions
1. Is a gcc build on macOS inside the claim (F-A6-03 is gcc's only)? Bug 0001 was taken as one; I wrote it up on that footing.
2. Should the bench's clang builds also run once without sanitizers? F-A6-04 shows a difference that AddressSanitizer itself hides.

## Addendum, written after the hand-back was delivered (the caller has the text above, not this)
- `t2` (200 functions, `tern,impl,chain`, annotation form, c++20) finished: 187 functions have an error, **13 have none, and
  they are not candidates**. All 13 are `impl` cases, where `programs/int/gen.py` in the annotation form writes
  `CERASTES_CHECK((a) != V)` with `V` converted and `a` not: a defect of my generator. Each of the 13 checks is true in C and
  C++, so "verified" is the right answer for them. The sentence above, "None of the finished files has one", was true when
  written; `build/s10/eval/A6/int/batch3.log` now lists 13, and a note at its end says why they are nothing.
- So the ternary and chained forms are **held** in the annotation form in C++20 (they were "not measured" above); in code form
  and in C23 (`t1`) they stay not measured.
- The per-name check of the 63 macros finished: **62 verify alone** (their `#ifdef` is not refused), one is refused
  (`__GCC_ATOMIC_CHAR8_T_LOCK_FREE`). So 60 names that both compilers define and the tool does not, and the 2 that the tool
  alone defines, pass the gate each in a program of its own (`build/s10/eval/A6/mac/single.log`); F-A6-01's claim says so now.
- `mc45`, `mc46` (80 compound assignments to memory places) and `mi51`, `mi52` (80 `++`/`--`, through a pointer and on a local),
  all c23: every function has an error, **held**; `++`/`--` through a pointer is no longer "not reached". `mc44` ran over 800 s:
  not measured.
- `mx61` (40 memory-place functions, c++20): every function has an error, **held**. `b2` (300 `bin,un,cast` functions, c++20)
  ran over 800 s: not measured, although the same kinds in c23 took 58 s; I did not look for the reason.
- All three processes named above have ended; nothing of mine is running.
