# S20 session 2: the time of rule D (record 0085 item 6), the numbers behind questions 2266 and 2267

Programs: `internal/pending/s20/part3/programs/time_*.c`. Base: Commit 2L (`8c3676888e`). Rule D: `e1` (item 6 with question 2266, before the cap of 2267). Seconds of `cerastes verify`, wall clock.

**clang4** (4 runs at a time, limit 900 s, the other session's mutation run held at 4 jobs; box load 9 to 31 of 172), rounds in turn base, e1, base, e1, base, e1. All runs of the other three programs verified; `time_decl.c` has a wrong invariant of its own (`invariant-preserved`, line 21, on both builds), and on the base also the false `check` at line 26, which the rule removes.

| program | mode | base | with the rule |
|---|---|---|---|
| `time_decl.c` (a nest, one leaf) | c++20 | 157 155 156 | 120 146 147 |
| | c23 | 179 179 179 | 130 157 166 |
| `time_lv4_plain.c` (four `int` leaves by single stores, from 1) | c++20 | 238 241 238 | 232 260 257 |
| | c23 | 196 195 196 | 196 222 221 |
| `time_lv4z_plain.c` (the same from 0: the two texts are identical) | c++20 | 188 242 229 | 242 244 244 |
| | c23 | 178 220 199 | 211 219 216 |
| `time_whole4.c` (`v[i] = z`, four `int` leaves, from 1) | c++20 | 246 375 374 | 468 472 460 |
| | c23 | 258 364 363 | 526 540 531 |

The third program measures the noise: one text, 178 to 220 s in C23 and 188 to 244 s in C++20. An earlier base round (load rising to 88) is not in the table: 166 191, 276 216, 282 244, 410 423.

**This workstation** (C23, direct Silicon, 2 at a time, load 18 to 42; one run unless two are given), `il-analyst-T-report-1.md`: `v[i] = z` over 1, 2, 3, 4, 5 `int` leaves: base 6, 13, 57, 346, no answer in 900; with the rule 7, 13, 65, 526, not run. Four leaves by single stores: 179 and 123. Two of four leaves stored: 141 and 126. Two `int` and two `long` leaves, `v[i] = z`: 50 and 52: the count that matters goes by Viper field. Other forms of the lines on the four-leaf copy: one row for all leaves 419 and 537; the slot as the trigger 601; no quantifier 459.
