# Table T-C: the costs on Commit 1's code (S19 session 2)

Commit 1's code = lane binaries `a2`; run `eb5-tc` on clang4 (3 jobs, `--timeout=300`). Base = 6a648313a2, from `internal/pending/s19/s1/test-mutator-report-1.md` (C23) and `test-mutator-2-report-1.md` (C++20).
Cells: the exit status and the tool's time (0 verified, 1 an error). Memory is the run's peak; the base's is given where a report gives it. Seconds are loose: the box's load was 15 to 115 of 172 threads in this run and 35 to 100 in the base's. No cause is looked for.

| Entry | Program | Base C23 | Commit 1 C23 | Base C++20 | Commit 1 C++20 |
|---|---|---|---|---|---|
| C4 | `i01_owning_both_correct` | no verdict, 7.4 GB | 0 in 285 s, 5.0 GB | no verdict, 9.1 GB | 0 in 297 s, 5.1 GB |
| C4 | `four_outputs_no_verdict` | no verdict, 5.8 GB | no verdict (300 s), 2.8 GB | no verdict, 5.0 GB | no verdict (300 s), 3.1 GB |
| C11 | `w4_pass` | 0 in 28 s | 0 in 20 s, 1.3 GB | 0 in 16 s | 0 in 19 s, 1.1 GB |
| C11 | `w4_wrong` | 1 in 121 s | 1 in 148 s, 1.9 GB | 1 (`check`) in 43 s | 1 in 60 s, 1.3 GB |
| C11 | `w4_unwritten` | 1 in 56 s | 1 in 71 s, 1.3 GB | 1 (`uninitialized`) in 34 s | 1 in 46 s, 1.1 GB |
| C11 | `w4_writes_only` | 0 in 14 s | 0 in 16 s, 1.2 GB | 0 in 12 s | 0 in 16 s, 1.2 GB |
| C11 | `w8_pure_only` | 0 in 5 s | 0 in 6 s, 1.0 GB | 0 in 5 s | 0 in 6 s, 1.0 GB |
| C11 | `w8_writes_only` | 0 in 246 s | 0 in 290 s, 1.2 GB | 0 in 211 s | 0 in 228 s, 1.3 GB |
| C11 | `w8_nocheck` | 0 in 262 s | 0 in 236 s, 1.4 GB | 0 in 230 s | 0 in 190 s, 1.4 GB |
| C11 | `w8_pass` | no verdict | no verdict (300 s), 1.9 GB | no verdict | no verdict (300 s), 1.8 GB |
| C11 | `w8_wrong` | no verdict | no verdict (300 s), 1.3 GB | no verdict | no verdict (300 s), 1.3 GB |
| C11 | `w8_unwritten` | no verdict | no verdict (300 s), 1.5 GB | no verdict | no verdict (300 s), 1.5 GB |
| C12 | `call_struct2_cell_R` | 0 in 153 s | 0 in 41 s, 1.5 GB | 0 in 150 s | 0 in 112 s, 1.8 GB |
| C12 | `call_struct2_cell_Wa` | no verdict | no verdict (300 s), 1.9 GB | 1 in 300 s | no verdict (300 s), 1.7 GB |
| C12 | `call_struct3_keep_R` | 0 in 23 s | 0 in 24 s, 1.6 GB | 0 in 26 s | 0 in 22 s, 1.5 GB |
| C12 | `call_struct3_keep_Wa` | no verdict | 1 in 32 s, 1.5 GB | 1 (`check`) in 36 s | no verdict (300 s), 2.4 GB |
| C13 | `l1` | no verdict | no verdict (300 s), 3.3 GB | 1 in 164 s | 1 in 144 s, 2.1 GB |
| C13 | `s1h` | no verdict | no verdict (300 s), 2.1 GB | no verdict | no verdict (300 s), 2.3 GB |
| C13 | `z01_two_members` | no verdict | no verdict (300 s), 3.1 GB | no verdict | no verdict (300 s), 3.3 GB |
| C14 | `j06t` | 1 in 211 s | 1 in 116 s, 2.2 GB | 1 in 225 s | 1 in 114 s, 2.2 GB |
| C14 | `c12t` | no verdict | no verdict (300 s), 1.4 GB | no verdict | no verdict (300 s), 1.5 GB |
| C14 | `d6s` | no verdict | no verdict (300 s), 3.0 GB | no verdict | no verdict (300 s), 2.8 GB |
| C14 | `pf5` | no verdict | no verdict (300 s), 3.4 GB | no verdict | no verdict (300 s), 3.7 GB |

## By entry

- **C4: better.** `i01_owning_both_correct.c` now verifies in both languages (285 s and 297 s, 5.1 GB): a verdict the base did not give, close to the 300 s limit. `four_outputs_no_verdict.c`: the same (no verdict; less memory).
- **C11: the same.** Every program ends as on the base; no new verdict. `w8_pass`, `w8_wrong`, `w8_unwritten` still give none.
- **C12: mixed.** `call_struct2_cell_R` is better in time (41 s / 112 s, base 153 / 150). `call_struct3_keep_R` the same. `call_struct3_keep_Wa`: C23 gives a verdict the base did not (exit 1, `check` L34, 32 s); **C++20 gives none, where the base gave it in 36 s**. `call_struct2_cell_Wa`: **C++20 gives none, where the base gave exit 1 at 300 s** (at the limit); C23 none on both.
- **C13: the same.** `l1.c` C++20 exit 1 (144 s, base 164 s), C23 none; `s1h`, `z01_two_members` none.
- **C14: the same verdicts.** `j06t.c` is faster (116 s / 114 s, base 211 / 225); `c12t`, `d6s`, `pf5` still give none.
