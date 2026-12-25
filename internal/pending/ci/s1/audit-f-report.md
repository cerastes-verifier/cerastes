# Audit F (Part F: rules (f) and (d), questions 1703, 1706, 1707, 1708), 2026-12-25

Binary 42969275. [R] run by me, [I] inferred.

## Verdict: do NOT commit as it is. Commit after F1 to F3 are closed (one change closes all three) and F4 is decided.

1708 is broken a third time (F1), and 1707 newly accepts wrong programs that the baseline refused (F2).
The new shape `M(n)` of 1703/1706 itself held against everything I tried.

One root cause. `system_constant` accepts a list in parentheses "whatever it does inside" (`system_reach` forbids only
pasting two parameters), and `system_constant_maker` allows any paste onto the right of a parameter. (d), (h) and the
balance check read only WRITTEN tokens and names. A paste can form the number, the name of the macro that holds it, or
the name of the list that opens a call, and nothing sees it.

In every row below GCC 16, Clang 21, g++-16 and clang++-21 build f() = 0 (built and run, except as marked), and cerastes
verified `r == 1`. All need a system header of an odd shape, as 1708 did. Macro names are shortened here (`SFA_`, `SFB_`, `SFC_` in the
probe headers); baseline runs are c23 only.

## BLOCKING

**F1. 1708's exemption is taken apart through pasted names [R].** annotation_checks.cpp 5842-5854 (`grouped`), 5594-5647.
    #define UL_C(c) c ## UL
    #define LEFT(a) Q_ ## a
    #define LEFT2(a) R_ ## a
    #define R_UL_C(x) x
    #define Q_OPEN LEFT2(
    #define Q_CLOSE )
    #define C1 (-1 < LEFT(OPEN) UL_C(9223372036854775808) LEFT(CLOSE))
`#if C1`: verified `r == 1` in c23 and c++20; `r == 0` fails (postcondition). `Q_OPEN` and `Q_CLOSE` are unbalanced, but
only a paste forms their names, so `pp_reached_macros` never reaches them and `grouped` stays true. The baseline verifies
it too.

**F2. The chain (1707) newly accepts wrong programs [R].** annotation_checks.cpp 5645. With A1, B1 (F3) and C1:
`#define G1 A1`, `#define G2 B1`, `#define G3 C1`. Baseline: exit 2 for all three (paste). This binary: all three verify
`r == 1` in c23 (G1 also in c++20, and its `r == 0` fails). This part is a regression of this change.

**F3. The same hole without the exemption: the number, or its macro's name, is formed by a paste.**
Older than the session (baseline verifies A1, B1, A3, D1 too [R]), and the class that 1708 says it closes.
| shape | condition | c23 r==1 | c++20 r==1 | c23 r==0 |
| A1 `(TEN8(922337203685477580))`, `TEN8(p) p ## 8` | -1 < A1 | verified | verified | fails |
| A2 `(922337203685477580 ## 8)` | -1 < A2 | verified | not run | not run |
| A3 on the program's own line: `TEN8(922337203685477580)` | -1 < ... | verified | verified | fails |
| B1 `(LEFT(X))`, `Q_X` is 9223372036854775808 | -1 < B1 | verified | verified | fails |
| B2 `(Q_ ## X)` | -1 < B2 | verified | not run | not run |
| B3 `(UL_C(X))`, `XUL` is the number: M has the right shape, its argument is a name (native: -E only) | -1 < B3 | verified | not run | not run |
| D1 on the program's own line: `MK(5)(SFA)`, `MK(c) TR`, `TR(a) a ## _HID`, `SFA_HID` is the number | -1 < ... | verified | verified | fails |
| E1 `(WB(0x8000000000000000))`, `WB(c) c ## wb`, and the same on the line (C only) | -1 < ... | verified | no program | not run |
| H1 rule (h) hidden the same way: `(LEFT(DEF))`, `Q_DEF` is `E(defined(API))`, program has `#define API extern` (native: -E only) | H1 | verified | not run | not run |

**Smallest change that closes F1 to F3 [I, not built]:** a condition may reach a pasting macro only as a checked `n ## S`.
 (a) `system_constant`, all three shapes: every reached definition with `paste` must pass `pp_suffix_paste`, and every
     occurrence of such a macro's name in a reached list must be a recorded use `M(n)` for which `known_constant_macro`
     holds. `number_calls` must then keep the text of `n`, for every use and not only those (d) flags.
 (b) `system_constant_maker`: the only pasting macro it reaches is NAME itself, each definition passing `pp_suffix_paste`.
     (d) already reads the number on the line.
Then no paste forms a name or an unchecked number. Cost: glibc's limits all have the shape. My scan of 6,822 installed
header files (/usr/include, GCC's, clang 21's, cerastes's) found no header that triggers F1 to F3, and the only
parenthesized constants it lists under (a) are `INT64_MIN` (clang) and liblzma's uses of `UINT32_C`/`UINT64_C`, which it
lists because it merges all definitions of a name over all files. Refused newly: `W(M(n))` with a pasting M, and a
wrapper maker such as `UINT64_C(c) __UINT64_C(c)` (gcc's freestanding stdint). Tests owed: A1, A2, A3, B1, B3, C1, D1, E1,
H1 and a chain to A1, each refused.

**F4. A system header's own `#if` line is not read by (d) [R]. Older, outside 1703/1707/1708; needs a decision.**
annotation_checks.cpp 5900 (`g_condition_sites` holds verified files' lines only).
`#if -1 < 9223372036854775808` in a system header selecting `#define SYS 1` or `0`; the program uses `#if SYS`: verified
`r == 1` (c23), the four compilers take 0 (-E). The same where a program macro steers it (`#if CFG && -1 < BIG`).
By your rule it blocks. My advice: it need not hold this commit if record 0011 states it beside the residual at lines
248-250 (which names only a paste) and the owner is told that it is unsound and open. My grep of the same headers found
no `#if` line with such a constant.

## SHOULD-FIX (texts that claim more than the code keeps)

- S1. Record 0011 lines 360-363 ("anywhere else the constant is counted and reported") and 368-370: false for F1 and F3.
- S2. encoding.md, bullet (f): "so every paste starts with the number and forms no name": false for D1. Bullet (c), (d):
  "every list that the condition reaches": it means every list reached by a written name.
- S3. verifying.adoc, the sentence "Such a number in a system header's macro is rejected at the condition of yours that uses
  the macro": false for F3 and F4.
  All three become true for F1 to F3 with the change above.

## NOTE

- N1. Fail closed, not on the page: a number is refused when any reached list has unbalanced parentheses.
- N2. In pp_paste_system_constant_maker.c, `SYSFIX_VIA_GLUE` has two reasons (it joins two parameters, and M is not of the
  shape), so it does not pin either alone. `SYSFIX_PAIR` says so of itself.
- N3. Invariant 2: each accepted form of 1703 and 1707 is in a positive with a failing twin (read, not re-run).

## Attacks that did not break it (cerastes c23 unless said)

- The constant macro replaced between `push_macro` and `pop_macro` (P1): refused.
- Pasting name before a group from another list, passed through ID (P3) or an argument (P7): refused (compilers: true).
- The same without ID (P4): an error in all five.
- `__VA_OPT__(LEFT) (UL_C(n))` (P5), `__VA_OPT__(Q_) ## UL_C(n)` (P6): refused.
- Program header posing as a system one: `#pragma GCC system_header`, its `_Pragma`, `#pragma clang system_header`, a
  linemarker, `#line`: all five refused, each by its own rule.
- `(v ## L)` on 2^63 written in hexadecimal, octal and binary: values agree with the compilers (hexadecimal also c++20).
- 18 limits and constants of the real `<stdint.h>`, `<limits.h>`, `<wchar.h>`: accepted, values agree (c23; c++20 with
  `SSIZE_MAX` as a 19th).
- Predefined `__INTn_C`/`__UINTn_C`/`__INTMAX_C`/`__UINTMAX_C`: same ten, same lists in the front end, gcc-16 and clang-21.
- By reading [I]: M is never blocked from expanding in its own expansion (its list names no macro); comments cannot stand
  between `M`, `(` and `n` in the IL's text; an argument of a call always has balanced parentheses.

## Not looked at

- Not reproduced: the 33,624 byte-identical files, the 6,380 refusal runs, the test runs, the self-tests.
- `z` in C++20 (E1's sibling: compilers take 0; cerastes not run). macOS and Apple's real header. libc++'s headers in the
  scan. Library files and vlibc as "system" macros. `#embed` parameters.

## Files

Probes `<name>.c`, `<name>.r<claim>.c`, `v.log`, `native*.log`, `baseline.log`, `scan.py`, `scan.txt` here; the three probe
headers are kept in `headers/` (copy into the fixture directory to rerun). `sysfix_auditf_1.h`, `_2.h`, `_3.h` are removed
from the fixture directory; it holds the eight old headers and `sysfix_stdint_shapes.h`. No process of mine is left.
