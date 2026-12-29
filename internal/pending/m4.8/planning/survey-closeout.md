# Where M4's acceptance items stand (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8`, HEAD 6a648313a2. Nothing was built or run. "Triage" is `W/internal/notes/m4.8-triage.md`, `m4.8.md` its neighbour.

**A1/A2 Ports**
- `W/tests/memory/verifast/` has 26 files over 23 originals (`globals.c` three times, `swap.c` twice). All name their original at VeriFast 0fb63506.
- The checkout is at `/home/matt/Documents/verifast` (branch `generic2`, 0fb63506) with `bin/verifast` (2026-10-07) and all originals.
- No script runs VeriFast; `run_tests.py:199` only skips `tests/differential/verifast`.
- Original commands: `/home/matt/Documents/verifast/testsuite.mysh` covers 19 of the 23, 13 with `-disable_overflow_check`. No line names `functions.c`, `cell.c`, `issue310.c` or `malloc_block.c`. I saw a real VeriFast run recorded only for `byref`, `functions` and `push_all`.
- Consumer audit, lines 19-28: 13 ports owed; `array_of_struct.c` not owed. Triage A1: none still owed.
- Format: `plan.md:54` ("agreement table"). `m5.md:211-216` defines agreement as the same verdict and, on failure, the same lines, with explained classes. `W/tests/differential/verifast/README.md` is a model table.
- 122 other test files mention VeriFast, 88 of them in `memory/negative`.

**A3 Line maps**
- All 26 have a map. I compared them with the originals by script (exact-text neighbours, so paraphrased lines are unchecked).
- `carrays.c:8` is wrong.
- **New:** `malloc_block.c:7` is wrong in every entry (should be 10:3, 14:7, 16:11, 17:12, 18:13, 19:15).

**A4 Mutation run**
- The gate (0067 items 9, 10, 16): a survivor is a mutant that leaves exactly the base's errors. It is closed by a twin or a stated reason. Item 16 says groups are not a usable gate; each check row must be shown exercised.
- `viper_mutate.py:1295-1310`: `--vpr-dir --classes --rows expected|all --max-per-class --limit --seed --jobs --out --count-only --new-vs --owed --from-results`. Sampling exists.
- `mutate.py` mutates the C of `verified` tests in each mode and needs `build/cerastes`. Its default path is `tests/scalar`; it has no sampling. `tests/mutants-equivalent.txt` has 838 entries. I found no marker mutants in it (dropped marker, `must_init`/`ref_to_uninit` swapped; `m4.8.md:223`).
- Counts (`grep -rlE '^// expect: …'`):

| Set | Number |
|---|---|
| Must-fail, `expect: error` | 6,085 (5,726 `.c`, 359 `.cpp`), plus 910 `.vpr` |
| Files under `negative/` | 9,248 `.c`, 1,309 `.cpp` |
| Verified | 3,555 `.c`, 301 `.cpp` |
| Doc examples | 630 C/C++: 327 verified, 197 error |

- Survivor lists: all seven named paths exist, in bytes: 49,274; 36,699; 10,459; 8,142; 5,995; 114,494; 1,588. M4.7 owed files: `s2/mutate-owed-part-a.md`, `s2/mutate-owed-part-x.md`, `s3/mutate-owed.md`, `s4/owed-pg.md`. About 20 more `*owed*` files sit under m4.5e1f, m4.5f2, f3, f5, m4.6 and s13.
- Timings:
  - `pending/m4.5e2/s4/s55.md`, projection: whole corpus, expected rows, 59,522 mutants, 760,000 CPU s, 14.8 h at `-j16` (8.2 h calibrated); all rows 205,000 mutants, 51 h.
  - `m4.6/s5/mutation-c2-report.md:3`: 1,641 mutants, 4 jobs, 5,060 s.
  - `m4.7/s4/test-mutator-e-report-4.md:7`: 17 s wall per mutant at 4 jobs.
- Inferred: that projection had about 2,460 C/C++ tests. Scaled to 6,085, expect about 147,000 mutants and 20 to 37 h at 16 jobs.

**A5 Pairs**
- `run_tests.py:1010` (`cross_file_problems`) requires every positive test in annotations, scalar, memory and vlibc to have a twin. The last three need an `error` twin in each mode. 86 files are `twin-exempt`.
- I found nothing that checks per encoding rule or construct, so that part stays a manual audit.
- Acceptance tests, in `W/tests/memory/`:
  - swap: `verifast/swap.c`, `negative/swap_vf_alias.c`
  - field update: `struct_field_update.c`, `negative/struct_field_update_post.c` (fills the triage's gap)
  - list: `list_push_pop_length.c`, five twins
  - exact sum: `pure_sum.c`, `negative/pure_sum_*.c` (`array_loop_sum.c` is only a bound)
  - max: `forall_max.c`, `forall_max_index.c`, five negatives
  - trap: `negative/alias_stale_check.c`

**A6 Categories**
23 (`run_tests.py:479`), 23 sections. Each includes an example whose `expect: error` names that category. No gap.

**A7 Texts**

| Text | Where |
|---|---|
| `(<pointer>)->k` | `encode.cpp:56418` sets it; `vir.cpp:1482, 1507` add `->` |
| `(&gt.v[0])[1].x`, `&p->a` | built from `c_text`; candidates `encode.cpp:3725, 34839` (inferred) |
| "may have ended" | 12 lines in `lower.cpp`; writes at 8954, 9378, 21212, 21371 (which serve `reads` places: inferred) |
| call named for a write | `Diag::unsequenced_calls`, 8 lines in `encode.cpp`; structure copy at 56357 |
| M4.7's | listed in `pending/m4.7/s4/test-mutator-b-report-1.md:91-97`; "the call to": `encode.cpp:43691, 43714` |

**A8 Pages**
"M4.8" appears **0** times in the pages; the triage's `memory.adoc` 2978 and 3023 are stale. Lines with "not yet" / "yet" / "later milestone":
- memory 7/62/5
- annotations 6/27/4
- verifying 0/19/1
- error-messages 1/4/0
- installation 1/4/1
- integer-semantics 1/1/0
- overview 0/2/0

"Later milestone" in memory: 1123, 1432, 1439, 1533, 1834.

**A9 Messages naming M4.8**
48 lines (`check.cpp` 12, `encode.cpp` 36): 35 printed, 13 comments. Printed, by form:
- `forall` positions (R2), 13: check 8654, 9509, 9526, 9530; encode 39038, 39045, 39049, 39062, 39066, 39071, 39076, 39082, 39310
- two atoms on one parameter (R3), 4: check 7324, 7331; encode 40197, 40207
- owning or marked arrays and elements (R4), 8: check 3378; encode 1402, 3262, 3286, 43945, 45599, 65355, 65410
- counted allocations, 4: check 8001; encode 50414, 50419, 50874
- payload or merged closure (R6), 4: check 5462; encode 11900, 11914, 11920
- `v[i] = f()` (R5): encode 56614
- `uninit` on aggregates (R7): encode 54724

Tests: 53 files quote M4.8, none in an `expect:` line. Self-tests: `selftest_cases38`, `46`, `60.inc`.
Lines in all of `src`: M4.5e 116, M4.6 57, M4.7 18, S1x 269. Printed: only `encode.cpp:39916` (M4.5e4) and two `#error`s (`register_attributes.cpp:44, 50`).

**T Tools**
- **T1 is done:** c4b2b4e63c, counts instead of sets.
- **T2 is done:** `CERASTES_CHECK_KEEP_GOING=1`, `check.sh:32, 77-88`, record 0016 item 20.
- `rejections.py:56` reads only the four `negative/` directories, not `tests/long`.
- `run_contracts.py --sweep` exists (line 8).

**N Homes the triage misses** (checked by keyword; "no" = not found in `m4.8.md`)

| Entry | Content | In `m4.8.md`? |
|---|---|---|
| `handoff.md:159` | question 1020's comparison: signal and 300 s limit untested | no |
| 0075:739 | lint refuses a negated-`forall` operand that reads memory; goes with question 249 | no |
| 0064:725 | two `reads_range` over one structure type plus a loop: no verdict in 560 s | no |
| 0064:948-951 | slow structure-copy and symbolic-index caller shapes | no |
| `m4.5f3.md:104-108` | key mutation groups by the consequent; S9 or M4.8 decides | no |
| `references.md:130, 173` | port about 15 CH2O examples before M4.8; no trace of a run; bears on 529 | no |
| `formalizations.md:71, 77, 128` | U11, U17, T5, E3 | T5, U17 only (668-680) |
| `s10.md:33`, `ma.md:176, 430` | name M4.8's closing commit; S10 evaluates it, MA A1 starts after it | not checked |
| `questions.md:4952` | 1710 (a): flipping `ptr_spec_order_members_wrong.c` needs the owner's word, with this plan | not checked |
| 0078:56 | exit row over every cell of one-dimensional `const` arrays; the owner's | 598 |
| 0081:238 | question 1922: two slow call shapes | 650 |
| 0081:242 | loop after a kept share: exit 3; 25-line prototype | 653 |
| `owner-review.md:13` | question 1982: local array of eight-member structures, "first on M4.8's list" | 664 |
| `handoff.md:48` | 1528 (a): lending a whole structure is exponential | 588 |
| 0042:248 | marker mutants for M4.8's run | 223 |
| `status.md:2102` | one mutation group argued redundant, owed to M4.8 | not checked |

The other hits I read map to triage entries (0037, 0038, 0054, 0055 to C1/C2; 0056, 0058 to F2-F8; 0060 to E10; 0061 to R2; 0062 to F17; 0071, 0073 to R6).

**S9**
`W/internal/notes/s9.md` (484 lines) has no single list. The row's full list is at line 47, older notes at 13, then one "Added by …" section per session from 55 to 480. Moved entries fit as a new section at the end. Line 6 defers the freeze's planning.

### Critical Files for Implementation
- `W/internal/notes/m4.8.md`
- `W/internal/notes/m4.8-triage.md`
- `W/scripts/viper_mutate.py`
- `W/src/backend/encode.cpp`
- `W/src/vir/check.cpp`
