# Audit F3: re-read of the fixes for B1 and B2 of Audit F2, 2026-12-25

Binary 5eef1beb (checked). [R] = run by me, [I] = inferred. "Accepted" = `silicon_timeout` hook, exit 3. "Verified" = full solver run.
Files are under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci/build/ci/s1/audit-f3/`.

## Verdict: commit after one change to `raw_condition_end` (two parts, F3-1 and F3-2)

- **B1 is not closed.** N1, N2, H1 and H2 are, and the raw reading finds every directive I tried. The END of a condition's text is
  wrong in two ways, and what stands after that end is not judged.
- **B2 is closed.** I found no way round it, through program macros either.
- The fixes opened nothing: both findings are what is left of B1. No installed header has either shape.

## BLOCKING

**F3-1. A comment that opens inside or at the end of a false one is missed [R].**
`src/backend/pp_scan.cpp`, `raw_condition_end`. It takes the first `/*`, jumps past the next `*/`, and searches on from there. When the
first `/*` is false (in a header name or a character constant), its `*/` can overlap the `/*` of the real comment.

    #if __has_include/**/(<sys/*types.h>) */* c
    */ 1 || -1 < 9223372036854775808
    #define SFD_SYS 1
    #else
    #define SFD_SYS 0
    #endif

The text ends at line 1 for the raw reading, so the constant on line 2 is not seen. The program returns `SFD_SYS`.
cerastes: `r == 1` verified (exit 0) in c23 and c++20; `r == 0` fails (postcondition, run in c23). gcc-16, clang-21, g++-16 and
clang++-21 build programs that return 0.

Accepted in c23 and c++20 where both compilers take the other branch:
- `/*/ c` in place of `*/* c` (k3): continuing the search at the `/` does not repair this one;
- `#define SFD_HI __has_include` with `SFD_HI(<sys/*types.h>)`, no comment before the `(` (s3); `__has_embed/**/(...)` (s4);
- `<NUL>#if '/*' */* c` (k4);
- a macro's name on line 2 whose list holds the constant (k5).

**F3-2. In C++, a raw string literal carries the condition over a line end [R].** Same function. The front end, g++-16 and clang++-21
all read on; the raw reading stops at the line end.

    #define DROP(x)
    #if !__has_include/**/(<sys//types.h>) DROP(R"(
    )") || -1 < 9223372036854775808

cerastes: `r == 1` verified in c++20, `r == 0` fails; both compilers build 0. Also accepted: with `<NUL>#if` (k2d) and on an `#elif` (s10).

**Smallest closed change [I, not built]:**
1. Follow EVERY `/*` before the end, not only the first after each jump:

       end = eol(from)
       for (p = from; p < end; ++p)
           if s[p..] starts with "/*" and close = find("*/", p + 2) exists:  end = max(end, eol(close + 2))

   Checked with `enc.py` [R]: 62,449 short texts over `/`, `*` and newline with one opaque token. The built form ends too early in 45,
   this one in 0.
2. In C++, a condition text that holds a raw string's prefix (`R`, `LR`, `uR`, `UR`, `u8R`) directly before a `"` refuses the program.
   Searching for the closing delimiter is not safe over spliced text, because a splice inside a raw string is undone.

Cost [R, `scanraw.py`]: 8,476 installed files, 20,476 condition lines. The end changes on 0, 0 hold a raw string, 0 files hold a NUL.
Tests owed: one must-fail for F3-1 (c23 and c++20) and one for F3-2 (c++20); unit rows for `*/*`, `/*/` and the raw string.
Record 0011 item 4 and `internal/encoding.md`: "through the next `*/` where a `/*` stands on it" becomes "through the `*/` of every `/*`
that stands on it", plus the raw string sentence.

## SHOULD-FIX

- **S1 (record).** `// c \<NUL><newline>#define SFD_SYS 1`: gcc joins the lines, the front end and clang do not. Accepted, and gcc takes
  the other branch in both modes (n6) [R]. It belongs to the stated class (texts split differently), but the record's list does not name
  it, and "a null character counts as a blank everywhere" reads as if it were covered. Name it, or refuse every system file that
  holds a NUL (0 of 8,476 files do), which closes it. A NUL refusal does not replace the change above.

## NOTE

- A system line that names a program macro with an open parenthesis (`#define CFG SFD_ID(`) loses the exemption (q7). Fail closed.

## B2: what I tried [R]

- The split brackets through `#define CFG SFD_C2`, and through the function-like `#define CFG(x) x`: refused.
- The program supplying the brackets or the paste that takes the use apart (`P_OPEN`, `P_L(a) P_R_ ## a`), directly and through
  `SFD_ID(P_L)`: refused.
- `P_F(SFD_UL_C) (9223372036854775808)` with a program `P_F` that drops its argument: refused.
- The system maker undefined and defined again, by the program or by the header with another list: refused.
- `CFG` as a program paste that forms the constant's name: refused.
- Still accepted, and all agree: `CFG` standing for the constant, `CFG` standing for a wrapper, `CFG` redefined after the include.
- By reading [I]: every reached list with a paste must be a checked suffix paste, every occurrence of its name a checked use, and every
  definition of a name counts, so a redefinition can only withdraw the exemption.

## B1: what held

- [R] `'/*' */* c`, a direct `__has_include(<sys/*types.h>) */* c` and `DROP(u8R"a(<newline>)a")` with nothing that blinds the exact reader; `//*/* c`; a `)`
  in a `/*/ ) */` comment of a parameter list: refused.
- [R] A NUL in a directive word, in a name, in a `#define`'s name and in a character constant: accepted, and all three agree.
  `#\u0065lif`: refused. `??/` before a line end: all agree.
- [I] The `#` to the word, and the name and parameters of a `#define`, are read exactly from a true directive, so F3-1 does not reach
  them. `#ifdef`, `#ifndef`, `#elifdef` and `#elifndef` evaluate no constant. `pp_may_hold_constant` answers yes for a NUL, a UCN, a
  high byte, a reaching name, a prefixed character and 18 digits, which covers every constant and name the raw reading can report.
  It did not cause any of the holes above.

## Fuzz [R]

| fuzzer | valid | a compiler differs | refused | accepted |
|---|---|---|---|---|
| `fuzz_sys.py` c23 (seed 7, 8 batches) | 2,026 | 134 | 114 | 20 |
| `fuzz_sys.py` c++20 (seed 8, 6 batches) | 1,454 | 97 | 85 | 12 |
| `fuzz.py` both modes (6 batches) | 1,435 | 104 | 104 | 0 |

All 32 accepted cases reach an unchecked paste (the stated limit), and none of them has 2^63 or 2^64 - 1 written in a reached list. The script
printed one as HOLE: `#define F64_C1(UL) UL ## UL`, used as `(F64_A4(9223372036854775807))`. That is its classifier's error: the
parameter is named `UL`, so the paste doubles the argument (Audit F2's N2). The fuzzers write no comments, NULs, header names or raw
strings, so they say nothing about F3-1 and F3-2.

## Not looked at

The differentials, `run_tests.py`, the self-tests and the implementer's timings were not repeated; the five `pp_system_raw_*` tests were not run
(I read one and ran a control of H1's shape). Not run: macOS and Apple's headers, a preinclude, `#embed` with a
`limit(...)` in a system file (not an `#if` or `#define`).

## State

No `sysfix_auditf_*` file is left in the fixture directory. I wrote only under `audit-f3/`. One checking script of mine looped and I
stopped it.
