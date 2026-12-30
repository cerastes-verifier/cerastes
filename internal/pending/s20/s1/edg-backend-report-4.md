# edg-backend report 4 (edg-backend-2, S20 session 1), 2026-12-30T04:35Z

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s1`. All [R] (tables `S/edg-backend/ro{,2,3}/table.tsv`, analysis `ro/an.py`, `ro/an2.py`) unless marked.

## Outcome
**`{ SLOT.v_T }` alone ("T") passes: items 1 to 4 all stand.** No file is past the limit (1.5 times the base or 10 s more) with it, and no verdict changes. The one difference from c2a's direct outcomes is a second report of one C++ diagnostic, which comes and goes in both texts.

## How
Text transform only (`ro/mk.py`, `ro/prep.py`): in each line `:: { X } { X.v_T }` the first set is dropped (174 lines in the tests, 109 in the self-test files: exactly the added conjuncts; no base text has the form). Direct Silicon on the lane, the driver's arguments, limit 600 s, base, c2a and T side by side: 1396 runs, 14 + 9 jobs (+3 for two minutes), host load 100 to 150 of 172, no OOM kill. Done 04:33 UTC. A file with no such line is c2a's text, so only base and c2a were run ("same").

## 1, 2, 4. Outcomes and times
| Group (`.vpr` files) | files | T's outcome differs from c2a's | past the limit with T | summed s: base / c2a / T |
|---|---|---|---|---|
| changed, with such lines (tests 94 less 2 in item 3, self-test 97 less 1) | 188 | 2 (one program, below) | 0 | 2384 / 2476 / 2464 |
| changed, same (widened guards only: 88 tests, 18 self-test) | 106 | - | 0 | 1270 / 1165 / 1165 |
| new tests with such lines | 30 | 0 | 0 (none over 30 s, so no base run) | - |
| new tests, same | 70 | - | 0 | - |
| T-R (62 programs, both modes) | 124 | 0 | 0 | 1095 / 1038 / 1034 |

T-R: every `R_*` and pin verifies, every `W_*` fails, the `M_` and `G_` programs as c2a; positions as c2a's in all. `g/M_reads_global_member_ptr_is_member` is refused by the front end on both builds and has no `.vpr`.

**Files that change outcome (one program, both modes):**
- `tests/memory/negative/forall_struct_old_loop_rows_wrong.c`: `@236.12` is reported by c2a in C23 and not in C++20, by T the other way round (default seed). It is a second `assert` of the diagnostic `permission L65`, which `@199.10` already reports, so `cerastes verify` shows the same errors. With `--proverRandomizeSeeds` both texts report it in some runs and not in others (`ro3/`, 3 runs a cell).

**Files past the limit:** none with T. With c2a's two sets: `forall_struct_old_loop_pairs_wrong.c` C23 (92 -> 296 s), and `W3_false_clause.c` C++20 (54 -> 65 s).

## 3. The hard ones, seconds per run (NM = not measured, 600 s; errors the same in all three texts but for the lines the added rows shift)
| program | text | default seed, 3 runs | `--proverRandomizeSeeds`, 3 runs |
|---|---|---|---|
| fqm_old_two_types_outside | base | 127/128/131 | 135/NM/NM |
| fqm_old_two_types_outside | c2a | 96/97/98 | 99/101/122 |
| fqm_old_two_types_outside | T | 99/100/94 | 91/91/97 |
| forall_struct_old_loop_pairs_wrong.c.c23 | base | 91/99/92 | 67/69/71 |
| forall_struct_old_loop_pairs_wrong.c.c23 | c2a | 294/296/298 | 61/69/73 |
| forall_struct_old_loop_pairs_wrong.c.c23 | T | 78/79/87 | 65/67/66 |
| forall_struct_old_loop_pairs_wrong.c.c++20 | base | 51/50/50 | 48/65/71 |
| forall_struct_old_loop_pairs_wrong.c.c++20 | c2a | 53/54/53 | 51/50/49 |
| forall_struct_old_loop_pairs_wrong.c.c++20 | T | 52/52/53 | 52/53/70 |
| W1_outside.c++20 | base | 153/153/153 | 117/NM/NM |
| W1_outside.c++20 | c2a | 91/92/89 | 86/91/90 |
| W1_outside.c++20 | T | 84/83/82 | 83/83/88 |
| W1_outside.c23 | base | NM/NM/NM | 186/199/205 |
| W1_outside.c23 | c2a | 127/125/126 | 123/131/137 |
| W1_outside.c23 | T | 126/127/127 | 126/124/139 |
| W2_reads_outside.c++20 | base | 117/116/116 | 124/115/117 |
| W2_reads_outside.c++20 | c2a | 86/87/86 | 88/89/89 |
| W2_reads_outside.c++20 | T | 87/86/88 | 85/88/87 |
| W2_reads_outside.c23 | base | 198/198/201 | 197/203/197 |
| W2_reads_outside.c23 | c2a | 133/135/135 | 132/134/133 |
| W2_reads_outside.c23 | T | 143/143/143 | 140/147/147 |
| W3_false_clause.c++20 | base | 54/54/55 | 48/51/55 |
| W3_false_clause.c++20 | c2a | 65/65/65 | 57/60/59 |
| W3_false_clause.c++20 | T | 62/63/63 | 58/60/58 |
| W3_false_clause.c23 | base | 91/90/91 | 93/100/165 |
| W3_false_clause.c23 | c2a | 87/87/89 | 86/85/91 |
| W3_false_clause.c23 | T | 86/84/85 | 75/72/84 |
| W4_three.c++20 | base | NM/NM/NM | 421/431/NM |
| W4_three.c++20 | c2a | 245/246/248 | 256/286/354 |
| W4_three.c++20 | T | 252/256/254 | 253/262/265 |
| W4_three.c23 | base | NM/NM/NM | NM/NM/NM |
| W4_three.c23 | c2a | 462/459/455 | 443/418/503 |
| W4_three.c23 | T | 456/455/453 | 453/458/507 |

- Every NM is the base's (fqm randomized twice, W1 once in each mode's set, W4). T and c2a answered every run.
- T is within the limit of the base everywhere the base answers. Nearest: `W3` C++20, 63 s against 54 s (default seed).
- T against c2a: faster on `pairs_wrong` C23 (79 for 296 s); equal within noise elsewhere except `W2` C23 (143 for 135 s; base 198 s).
- `W4` takes 250 s (C++20) and 455 s (C23) with either text; the base answers only C++20 with a random seed (421, 431 s). W1 to W4 are probes, not tests.

## To land it [I]
`ap_quant`/`rp_quant`: with `by_read` the set is `{cell_value}` in place of both (il-analyst-L2's code); the lint's `_loop_conjunct` must accept that one set on value rows; `unkeep.py`'s `added_value` then asks for one set that is the value read (a base line's one set is the slot, so the form still tells them apart). I changed none of the three.

Counsel calls: none.
