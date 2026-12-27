# tests-2, report 1 (CI side session: the narrowed rule of question 1713, and Audit F's F4, question 1714), 2026-12-25

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Nothing committed; new files are `add -N`. No counsel call.
[R] = read or run by me in this session, [I] = inferred. Binaries: "before" = 42969275 (tests-2/bin-old), "narrowed" =
1096ce9c (F1 to F3; tests-2/bin-f13), "F4" = 89553b15 (tests-2/bin-f4, and build/cerastes), "baseline" = e1a723ba.

## 0. For the orchestrator first

### A. UNSOUND, open, older than the session: a system macro whose name is not ASCII is invisible to (d), (f) and F4 [R]
Each row verifies `r == 1` in c23 and c++20 on 89553b15; gcc-16, clang-21, g++-16, clang++-21 take 0.
| probe | system header | program line |
| a1 | `#define T2_é(v) v ## 8`, `#define T2_A1 (T2_é(922337203685477580))` | `#if -1 < T2_A1` |
| a2 | `#define T2_ñ (922337203685477580 ## 8)`, `#define T2_A2 (T2_ñ)` | `#if -1 < T2_A2` |
| a9 | `#define T2_ó 9223372036854775808`, `#define T2_A9 (T2_ó)` | `#if -1 < T2_A9` |
| a10, a11 | the same names written on the program's line | `#if -1 < T2_ó` |
| b5 | the name spelled `T2_\u00e8` | |
| own_name | `#define T2_é 9223372036854775808`, `#if -1 < T2_é` in the header | `#if T2_SYS` |
a1, a2, a9, a10, a11, b5 verify on the baseline e1a723ba too, so this is no regression. Item (i) of the record refuses such a
name in VERIFIED files only; it says itself that the lookups of (c) to (h) miss it. No header under /usr/include, GCC's or
clang-21's directories defines such a macro (grep) [R]. A close [I, not mine]: look names up as the front end spells them,
or refuse when a condition of the program or of a system header names one. No test written (it would fail). Probes:
build/ci/s1/tests-2/attack/{a1,a2,a9,a10,a11,b5,own_name}.c, sysfix_t2probe*.h.

### B. The record and the added task disagree on one F4 shape; the binary follows the record [R]
`#if SYSFIX_UL_C(18446744073709551615) > 0` written on a SYSTEM header's own line is REFUSED on 89553b15 (names the
constant). The task asked for "still verified". The record: "constants of (c) and (d) written on such a line" refuse, and
the allowance of 1708 is for "a system list's number". I pinned neither. The positive now holds `#if SYSFIX_UL_C(5) > 0`
and reaches the big number through a list (`#elif SYSFIX_UL_PAREN > 0`), which is accepted.
- If refused is right: add a header `sysfix_own_condition_use.h` (`#include <sysfix_stdint_shapes.h>`, then
  `#if SYSFIX_UL_C(18446744073709551615) > 0` selecting `SYSFIX_SYS`) and its negative test, a copy of
  pp_system_own_condition_if.c.
- If accepted is right: the code changes, and that line goes back into sysfix_own_condition.h as line 14 was.
No real header among 77 is hit either way.

### C. What F4's closure does not cover: pastes on a system header's own line (stated residual of the record) [R]
The audit's shapes moved onto a system line verify the wrong branch on 89553b15, c23 and c++20, compilers 0:
`#if SYSFIX_PASTED_BRACKETS` (the 1708 allowance taken apart as in F1: the number is WRITTEN in a reached list, the
allowance applies, and no paste rule runs there), `#if -1 < SYSFIX_PASTED_NUMBER`, `#if -1 < SYSFIX_PASTED_NAME`,
`#if -1 < SYSFIX_EIGHT_C(922337203685477580)`. The record says pastes in a system file are trusted. The owner should hear
that F4 is closed for written constants only. Probes: attack/sys_{brackets,number,name,nameline}.c.

### D. F4 reads `#if` lines in skipped groups too (fail closed) [R]
`#if 0 / #if -1 < 9223372036854775808 / #endif / #endif` in a system header refuses the program, and so does a line under
an `#ifdef` that is not defined. No compiler evaluates these. The record does not say it. None of 77 real headers is hit.

## 1. Files

New, mine:
- tests/scalar/negative/pp_paste_forms_unseen.c (12 lines, c23 and c++20), pp_paste_forms_unseen_c.c (2 lines, `c-only`),
  pp_paste_system_constant_paren.c (11 lines).
- tests/scalar/pp_system_own_condition_ok.c, negative/pp_system_own_condition_ok_wrong.c,
  negative/pp_system_own_condition_{if,elif,reached,character,steered}.c.
- scripts/testdata/system_fixture/include/sysfix_own_condition.h (accepted lines only) and
  sysfix_own_condition_{if,elif,reached,character,steered}.h (one refused line each; a header of selectable sections is
  impossible, see D).

Changed (all this session's, uncommitted):
- sysfix_stdint_shapes.h: macros added at the end and two after SYSFIX_SPLIT; it holds no `#if` line, keep it so.
- pp_paste_system_constant_use_ok.c and twin: two terms more (`SYSFIX_PAREN_TWO == 11`: two checked uses in one list;
  `UMAX_C(5)`, `IMAX_C(6)`, `TWODEF_C(4)`, `LLU_C(3)` written on the line). `r` 16 -> 18, twin 15 -> 17, twin tag
  L95 -> L105.
- pp_system_limits_ok.c and twin: `UINT64_C(5)`, `INT64_C(7)`, `UINT32_C(1)`, `INT8_C(1)`. `r` 4 -> 8, twin 3 -> 7, twin
  tag L34 -> L54.
- pp_system_constant_use.c: a seventh line `SYSFIX_SPLIT_PASSED`; tags L15,20,25,30,35,40 -> L16,21,26,31,36,41,46.

No `expect:` tag of a test at HEAD was touched.

## 2. The audit's shapes (pp_paste_forms_unseen.c): before and after [R]
Before (42969275): the file VERIFIES in both modes, so every condition took the true branch. gcc-16/clang-21 (C),
g++-16/clang++-21 (C++): every condition 0. Narrowed: each line `ambiguous_source_text`, the message "a condition that
reaches the pasting macro X": the paste, never the constant or the `defined`.
| line | shape | X |
| L22 | A1 | SYSFIX_EIGHT_C |
| L27 | A2 | SYSFIX_WRITTEN_NUMBER |
| L32 | A3, program's line | SYSFIX_EIGHT_C |
| L37 | B1 | SYSFIX_APART_LEFT |
| L42 | B2 | SYSFIX_WRITTEN_NAME |
| L47 | B3 | SYSFIX_UL_C |
| L52 | C1 | SYSFIX_APART_LEFT |
| L57 | D1, program's line | SYSFIX_TAIL |
| L62 | H1 (the program defines SYSFIX_API extern) | SYSFIX_APART_LEFT |
| L67, L72, L77 | G1, G2, G3 | EIGHT_C, APART_LEFT, APART_LEFT |
| _c L12, L17 | E1, list and line | SYSFIX_WB_C |
The names stand for the audit's SFA_/SFC_ ones; my native runs of my own names agree with the audit's.

The message names a pasting macro that is reached, not always the offending one: for
`(0 < SYSFIX_UL_C(5) && -1 < SYSFIX_WRITTEN_NUMBER)` it names SYSFIX_UL_C, whose use is fine (attack b4).

## 3. Accepted before, refused now [R]
- Predecessor's positive: NO line moved. It verifies on the narrowed and F4 binaries. Its refused files give the same
  lines with the same reason on 42969275 and 1096ce9c.
- pp_paste_system_constant_paren.c (all 11 verify on 42969275, all four compilers take them true; refused now): in
  parentheses L20 LEFT_C (left paste), L25 PLUS_C, L30 use passed on, L35 wrapping maker, L40 `1+1`, L45 `5u`; on the line
  L50 wrapping maker (GCC's freestanding `UINT64_C` shape), L55 PLUS_C, L60 `p ## 8`, L65 `IMAX_C(5u)`, L70 MIXED_C.

## 4. Real headers [R]
pp_system_limits_ok.c verifies in both modes on before, narrowed and F4. A sweep of 37 C headers in c23 and 40 C and C++
headers in c++20 (tests-2/hdrs/sweep.log), with the `silicon_timeout` hook: 42969275 and 89553b15 give the same result for
each (exit 3, the hook: none refused). One program with 18 C headers and another with 11 C++ headers and `#if` lines over
their limits verify on both.

## 5. F4 tests: before and after [R]
| file (negative/pp_system_own_condition_*) | 42969275 | 89553b15 | compilers |
| if, elif, reached, steered | verified `r == 1` | refused at the `#include` (L8, steered L9), names 9223372036854775808 | 0 |
| character | verified `r == 0` | refused at L8, names `u'a'` | 1 |
| pp_system_own_condition_ok.c | verified `r == 3` | verified | f = 3 |
| ok_wrong | postcondition L14 | postcondition L14 | |
Position: a header included by a system header is reported at the program's `#include`; one included by a program header at
the `#include` line in that header (probes own_outer, own_program).

## 6. Attacks on the final rule [R]
Refused (narrowed): digraph `%:%:`; quotes in character constants around the pasting name; digit separators around it;
two definitions of which the removed one is unsigned; a function-like macro without paste that reaches an object-like
paste; the pasting name passed to a `CALL(f, x)`; `ID2(EIGHT_C)(n)` and `ID2(EIGHT_C(n))` on the line; a program alias
`MINE`; a program macro in a system condition that reaches a paste; `$` in the pasting name; a parameter named as the
constant macro; a use passed on with a small number; unbalanced lists with no paste (now pinned, `SPLIT_PASSED`).
Refused (F4): the line spliced inside the number; `%:if`; comments around `#` and `if`; the number as a macro's argument; a
string holding `/*` before the line; `// /*` before it; a function-like macro of the header; a macro `#undef`ed after the
line; nested `#elif`; quotes and digit separators on the line.
Got through: the non-ASCII name (A) and the system-line pastes (C).

## 7. Which conditions the new lines still pin (decision 0067's question, for checks)
After the narrowing APART, PASTED_USE and SPLIT of pp_system_constant_use.c are refused by the paste rule as well as by (d)
[I: each reaches an unchecked paste]. The conditions on a use sit where the use is recorded (`number_of_use` in
pp_scan.cpp and its one caller), which both rules read (annotation_checks.cpp `checked_pastes_only` counts written names
against recorded uses) [R], so SHADOWED/SHADOW still pin "`M` is no parameter" and PASSED "no call's parenthesis around
it". SPLIT_PASSED pins the balance of the lists, which `checked_pastes_only` does not check [R]. None of this was tried by
mutation. Two conditions of the recording, "no `##` before `M`" and "no `##` takes its `)`", have no line that pins them
alone and cannot have one: such a list holds a paste and is refused for that. They are redundant beside the paste rule.

## 8. Outside my files
scripts/test_run_tests.py, `SystemFixtureTests.test_the_fixture_headers_exist_and_each_is_used_by_a_test`: the list
gains the six headers, and the area rule changes. Checked in Python against the tree (tests-2/fixture_check.py: holds):

        self.assertEqual(names, ["sysfix_has_alias.h", "sysfix_has_args.h", "sysfix_has_cfg.h", "sysfix_has_operand.h",
                                 "sysfix_has_own.h", "sysfix_has_param.h", "sysfix_has_tail.h", "sysfix_has_wrapper.h",
                                 "sysfix_own_condition.h", "sysfix_own_condition_character.h",
                                 "sysfix_own_condition_elif.h", "sysfix_own_condition_if.h",
                                 "sysfix_own_condition_reached.h", "sysfix_own_condition_steered.h",
                                 "sysfix_stdint_shapes.h"])
        ...
        # record 0011 item 4 (c), (d) and (f) are scalar rules: their fixture headers are used in tests/scalar
        for name in names:
            area = "scalar" if name.startswith(("sysfix_own_condition", "sysfix_stdint_")) else "memory"

tests/README.md lines 430-432: "`sysfix_stdint_shapes.h` by tests of `tests/scalar/` (record 0011 item 4 (d) and (f))" ->
"`sysfix_stdint_shapes.h` and `sysfix_own_condition*.h` by tests of `tests/scalar/` (record 0011 item 4 (c), (d) and (f))".

## 9. Final runs
All on build/cerastes 89553b15 [R]:
- `MEM_ONE=24G memrun python3 scripts/run_tests.py -v -j 1` over 59 files (the new tests under tests/scalar{,/negative},
  pp_value_wraps*, source_*paste* there, the three register_asm_label* tests of tests/memory/negative):
  `186 passed, 0 failed, 1 skipped, native-ok runs: clang 35, GCC 35`, exit 0 (tests-2/run_tests-final.log). The skip is
  the macOS register test. So no test at HEAD that I ran behaves differently.
- `run_tests.py --check-headers`: `14077 of 14077 headers ok, 0 orphan golden files, 1 skipped`.
- `test_run_tests.py SystemFixtureTests`: 5 tests, 1 FAILURE, the fixture list (section 8, not my file); the other 4 pass
  (tests-2/SystemFixtureTests.log).
- The fixture directory holds the 8 old headers, sysfix_stdint_shapes.h and the 6 sysfix_own_condition*.h; no probe.

## 10. Not run, owed
Not run: check.sh, run_selftests.py, the rest of test_run_tests.py, viper_mutate.py. macOS and Apple's headers: CI.
Owed: items A, B, C (decisions), section 8.
