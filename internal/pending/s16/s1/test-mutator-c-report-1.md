# test-mutator-c, S16 session 1, phase 1: T-C1 (2)

## Outcome
[R] No keeping twin verified with either text (122 Silicon runs; every correct program verified with both). No STOP of the unsound kind.
[R] The pre-668 text is better on ONE row only: a `reads` cell of a held group's field where the CALLER holds it by a `reads` cell atom. There the own amount
ends exit 3 (internal check + the user's error) and pre-668 reports one `permission`. Everywhere else the own amount reports one error and pre-668 reports two, or both report one.
[R] The split is by the caller's atom. T-C1's outcome table names only group and mode, so this needs the orchestrator's reading (decision 1).

## T-C1 per row (keeping twin; exit code, errors)
| row of design-668 2.2 | caller holds | groups tried | base (own amount) | pre668 | T-C1 gives |
|---|---|---|---|---|---|
| `Owns` cell (and struct cell) | `owns` | literal (char, int, struct), ro int array (int, char cell) | 1, one permission | 1, two permission | keep own |
| `OwnsRange` | `owns_range` | literal (char, int), ro (int, char) | 1, one | 1, two | keep own |
| `Reads` cell, group of its field | `reads` cell | literal (char), ro (int), two literals | **3, internal check + permission** | **1, one permission** | **pre-668** |
| `Reads` cell, group of its field | `owns` | literal (char), ro (int) | 1, one | 1, two | keep own |
| `Reads` cell, group of its field (extra) | `reads_range` | literal (char), ro (int) | 1, one | 1, one | no difference: keep own |
| `Reads` cell, no group of its field | `owns` | literal (int cell), ro (char cell) | 1, one | 1, two | keep own |
| `ReadsRange`, unbounded | `owns_range` | literal (char, int), ro (int, char) | 1, one | 1, two | keep own |

Group kind: no row differs by it. Mode: no difference in any c++20 run (32 of them).

## The two errors, by message
- "two permission" = `f` does not give back the share of the string literal "abc" / read-only array `K` it holds (record 0075 item 9) AND returns without owning `*p`/`p[0..n)`, both at the same line.
- pre-668 on the `reads`-cell row = the give-back line ALONE. The user's own "returns without the permission to read `*p`" is NOT printed. Category and line are the right ones; the message blames the literal.
- base on the `reads`-cell row = "returns without the permission to read `*p`" AND `internal check: ... postcondition of f` (exit 3).

## Decisions needed
1. Split row "Reads cell, group field" by the caller's atom. Recommendation: pre-668 text only where the caller has a `Reads` CELL site on the lent parameter and no `Owns`/`OwnsRange` site on it (positive identification; the lowering
   already scans `caller.sites` by kind and `site_key(cs) == own_formal` for the no-group-field case, lower.cpp about 19090 to 19108 [R]). `reads_range` callers: no difference, leave them. Alternative: own everywhere, which builds nothing and leaves Audit Q's `p3` shape at exit 3.
2. Is the give-back message alone "the user's error alone" (the outcome table's words)? Recommendation: yes (category `permission`, right line, exit 1, one error), with the message's wording listed as a limit. A test cannot tell the two messages apart.

## Phase 2, facts that matter
- [R] `compare_errors` (scripts/run_tests.py 1227) matches a multiset: a keeping twin with ONE `expect: error permission @ Lk` fails if an own-amount row regresses to pre-668 (two errors). So the own-amount rows can be pinned too.
- The twin of the built row: `expect: error permission @ Lk`; on the base it fails by the internal check, so it is a real discriminator.

## What was run, and on what
- Programs: probes/ (gen.py 36, gen2.py 7, gen3.py 2). Each has the used predicate `nodes`, no loop; the group is `(void)"abc"[0];` or `static const int K[2]` read as `K[i]`.
- [R] 145 no-Silicon hook runs (`--cerastes_verify_selftest=silicon_timeout`, one of them a trial; 36 probes x 2 binaries x 2 modes): pre668 and base Viper differ ONLY in `method f_f__3` (decldiff.py) for all 36; base carries the own-amount term `? (write / N) : none` in all 36, pre668 in none.
  So the comparison isolates the lend. c23 and c++20 texts differ elsewhere (bool encoding, a char-literal range check); every line with `perm(` is identical between the modes on both binaries.
- [R] 122 Silicon runs: batches of 40, 32, 14, 28, 8 (jobsA/B/X/C/S.txt), one at a time under `flock S/lane-c.slot`, 4 to 10 s each. **Deviation:** together more than 40 and not put to the box (each batch is 40 or fewer, within lane C's one-run share).
- c++20 was run for: all stage-A keeping twins, `r3reads` correct programs, `r3owns` keeping twins, the struct pair. The rest: "not run" (matrix below).
- NOT covered: argument forms other than the parameter itself (`p + 1`, `&s->a`, a row `m[0]`, a pointer local copy); a `reads` cell that is a struct or pointer cell; a `static const char` array as the group of a `reads` char cell; the provable alias (T-C2's, not this table).

## Pre-registration (prereg.md) against the runs
- Wrong: pre668 on same-field owns/range cells (r1_ro_int, r1_lit_char, r2_ro_int, r2_lit_char, r3owns x2, r5_ro_int, r5_lit_char) predicted one error, got two ("write excludes the alias" was wrong).
- Wrong: x_rrange keep on base predicted exit 3, got exit 1. x_twolit keep on pre668 "one or two": one.
- As predicted: every correct program verified; base `r3reads` keep exit 3; pre668 `r3reads` keep one error; c++20 = c23.

## Matrix (line numbers are the keeping twin's error line, the same in every cell)
| probe (keep lines) | pre668 c23 | base c23 | pre668 c++20 | base c++20 |
|---|---|---|---|---|
| r1_lit_char_keep (L34) | 1 returns-without+give-back | 1 returns-without | not run | not run |
| r1_lit_char_ok | 0 verified | 0 verified | not run | not run |
| r1_lit_int_keep (L34) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r1_lit_int_ok | 0 verified | 0 verified | not run | not run |
| r1_ro_char_keep (L36) | 1 returns-without+give-back | 1 returns-without | not run | not run |
| r1_ro_char_ok | 0 verified | 0 verified | not run | not run |
| r1_ro_int_keep (L36) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r1_ro_int_ok | 0 verified | 0 verified | not run | not run |
| r2_lit_char_keep (L35) | 1 returns-without+give-back | 1 returns-without | not run | not run |
| r2_lit_char_ok | 0 verified | 0 verified | not run | not run |
| r2_lit_int_keep (L35) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r2_lit_int_ok | 0 verified | 0 verified | not run | not run |
| r2_ro_char_keep (L37) | 1 returns-without+give-back | 1 returns-without | not run | not run |
| r2_ro_char_ok | 0 verified | 0 verified | not run | not run |
| r2_ro_int_keep (L37) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r2_ro_int_ok | 0 verified | 0 verified | not run | not run |
| r3owns_lit_char_keep (L34) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r3owns_lit_char_ok | 0 verified | 0 verified | not run | not run |
| r3owns_ro_int_keep (L36) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r3owns_ro_int_ok | 0 verified | 0 verified | not run | not run |
| r3reads_lit_char_keep (L34) | 1 give-back | 3 internal check+returns-without | 1 give-back | 3 internal check+returns-without |
| r3reads_lit_char_ok | 0 verified | 0 verified | 0 verified | 0 verified |
| r3reads_ro_int_keep (L36) | 1 give-back | 3 internal check+returns-without | 1 give-back | 3 internal check+returns-without |
| r3reads_ro_int_ok | 0 verified | 0 verified | 0 verified | 0 verified |
| r4_lit_int_keep (L34) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r4_lit_int_ok | 0 verified | 0 verified | not run | not run |
| r4_ro_char_keep (L36) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r4_ro_char_ok | 0 verified | 0 verified | not run | not run |
| r5_lit_char_keep (L35) | 1 returns-without+give-back | 1 returns-without | not run | not run |
| r5_lit_char_ok | 0 verified | 0 verified | not run | not run |
| r5_lit_int_keep (L35) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r5_lit_int_ok | 0 verified | 0 verified | not run | not run |
| r5_ro_char_keep (L37) | 1 returns-without+give-back | 1 returns-without | not run | not run |
| r5_ro_char_ok | 0 verified | 0 verified | not run | not run |
| r5_ro_int_keep (L37) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| r5_ro_int_ok | 0 verified | 0 verified | not run | not run |
| x_rrange_lit_char_keep (L34) | 1 give-back | 1 returns-without | not run | not run |
| x_rrange_lit_char_ok | 0 verified | 0 verified | not run | not run |
| x_rrange_ro_int_keep (L36) | 1 give-back | 1 returns-without | not run | not run |
| x_rrange_ro_int_ok | 0 verified | 0 verified | not run | not run |
| x_struct_keep (L38) | 1 returns-without+give-back | 1 returns-without | 1 returns-without+give-back | 1 returns-without |
| x_struct_ok | 0 verified | 0 verified | 0 verified | 0 verified |
| x_twice_ok | 0 verified | 0 verified | not run | not run |
| x_twolit_keep (L35) | 1 give-back | 3 internal check+returns-without | not run | not run |
| x_twolit_ok | 0 verified | 0 verified | not run | not run |

## Files (all under /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-c)
probes/, gen.py, gen2.py, gen3.py, prereg.md, one.sh, batch.sh, jobs*.txt, batch*.log, results.txt, matrix.txt, table.py, decldiff.py, vpr/<bin>/ (no-Silicon), out/<bin>/ (outputs and kept Viper).
No file under tests/ or src/. git status of the worktree: clean. No process of mine is running.
