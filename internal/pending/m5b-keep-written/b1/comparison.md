# Step 0 of half B: what cerastes 96b99e7772 (the code of main fceea164a0), unchanged, does otherwise on the fork's tip 27b2162025 than on the pin 9a224d16f2

Made by edg-backend-B, 2026-12-27, 14:20Z to 16:50Z, on this workstation; its report `edg-backend-B-report-1.md`, the lists `step0/`, one row a difference `step0/differences.md`. No Silicon run was needed: no Viper file differs.

| Compared | Result |
|---|---|
| 17,909 verified and error runs: Viper, maps, exit status, output | identical |
| the VIR self-test's 11,382 files; golden and frontend tests (1,230); the walker's oracle | identical, all green |
| 6,720 refusal runs, in raw text | 18 differ: 9 test files whose `expect:` lines no longer hold, 9 runs of 8 files with another message only |
| 25,023 walker listings | 4 differ, all among the nine files (the loop test's shows `compare` as 1) |
| 50,046 raw readings (annotated and erased) | equal but for 8 of two `__TIMESTAMP__` tests, which print each checkout's file times. **Audit C's run** (`step0/readings_e.py`, `rdall.log`): edg-backend-B's own had compared empty output (its harness left out `-E`) |
| the 62 wrong programs | the pin accepts 33, the tip none (58 exit 2, four exit 3) |
| 1,476 probe files of earlier audits | 0 newly accepted, 141 newly refused |

**No must-fail test verifies at the tip, no verified test changes, and nothing of the corpus that was refused is accepted.** Outside the corpus three things are newly accepted (edg-backend-B2, Audit C: `auditor-report-c.md`): (1) **a wrong program**, through a system header that writes `_Pragma(S(GCC ivdep))` or `_Pragma LP` outside every macro (gcc `-O3` returns 2, verified: 63): closed by a condition in the pin's commit; (2) in C, unary plus on an enumerator beside another enumeration (`c == +PEAR`; 0044), no wrong value found: question 2022; (3) `_Noreturn void f(void), g(void);`, a crash before (0037), judged rightly now. The nine files: `tests/memory/negative/const_stat_reject_constant_dropped.cpp` (new since half A), and under `tests/scalar/negative/` `attr_dropped_using_enum_linkage`, `reject_constant_dropped_{bound,converted,loop,sizeof}_wrong`,
`reject_mode_query_dropped_bound_wrong`, `reject_mode_query_names`, `reject_statement_expression_dropped`. In each every unit is still refused when it stands alone; lines vanish where a front-end error hides the encoder's reports or where a gate that runs last has nothing left to say.
Causes, shown by builds at each step of the fork (il-analyst, `step0/causes.md`, `il-analyst-report-1.md`; five of edg-backend-B's guesses were wrong or incomplete): 0035 (the kept expression is read), 0036 (`compare` is 1, as the compilers have it), both together in `const_stat_reject_constant_dropped` and `reject_constant_dropped_bound_wrong`; 0039 (two warnings); the event (one message).
**What a user may meet:** a C `_Generic` that picks an enumerator verified at the pin and is refused at the tip, also where it is right (0044, question 2013); every other `_Generic` was refused before. Of the 141 newly refused probes, 137 hold a library call inside `sizeof` or `noexcept` that made the pin drop the expression, 4 a `_Generic`; 24 make a claim that is true for both compilers, 23 of them auditors' devices; 11 plain forms tried as controls answer alike at both.
**Not an effect of the tip, found beside it:** questions 2018 and 2020 (the pin and the tip alike; Commit 2 closes them).
