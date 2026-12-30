# test-mutator-M, instance 1 (lane M, M4.8 session 1)

## Verdict
The run is going on clang4 (mutant phase since 02:33Z). The tool change (Commit 3) and the note changes (record 0088 item 2c, Commit 2) are
written and pass their self-tests; NOTHING of mine is committed. The count is 173,790 mutants over 6,282 must-fail tests. The run needs about 3
uncapped windows without the long tier and more with it (the plan said 2 to 3).

## 0. The state of the tree (read before committing)
The worktree holds BOTH changes together, uncommitted: `scripts/viper_mutate.py`, `test_viper_mutate.py` (Commit 3 and Commit 2 mixed),
`mutate.py`, `test_mutate.py` (Commit 2 only).
- Commit 3 alone: `git apply --cached build/m4.8/s1/lane-m/commit3-tool.patch` (made against 094257e544; then commit).
- Commit 2's part of mine: `build/m4.8/s1/lane-m/commit2-notes.patch`, on top of commit3-tool.patch. Applying both to HEAD gives the tree's four
  files byte for byte (checked). It needs test-mutator-H-2's `run_tests.py` (`internal_notes`, `ExpectedNote`), uncommitted in the tree.
- What it does: `mutate.py` `status_of` counts status 1 with a note (through `parse_verify_output`; a malformed or indented note too) as a
  tool failure; `viper_mutate.py` `expected_mapped` adds one `internal` report per listed note, and `row_targets` takes no row for a note's
  line. Self-tests: `test_viper_mutate.py` 138 OK (two new), `test_mutate.py` 394 OK (one new, a fake driver with an error and a note).
  I read "after the lane runs" as "once it is running", not after it ends. The lane's tool copy is frozen, so this changes nothing there.

## 1. Tool (scripts/viper_mutate.py, scripts/test_viper_mutate.py; not committed)
- **The old name was wrong for most bound mutants, not only in guards.** The overflow rows are `!(a < MIN || MAX < a)`, so widening inside `!`
  also strengthens. Of the old `bound-widened` mutants of the corpus (46,738): 38,893 strengthen, 7,111 weaken, 734 are not known.
- `polarity()` judges where the operator stands (guards of `==>`, `!`, `(c ? 1 : 0) != 0 / == 0`, `old`, `unfolding`, quantifier header).
  Classes: `bound-widened` (weaker), `bound-strengthened` (stronger), `bound-moved` (unknown: `<==>`, other `?:` conditions, compared or passed
  values).
- **`--owed`:** `STRENGTHENING` = `guard-true`, `bound-strengthened`, `bound-moved`. Their kills cover no group; the report says how many
  groups have only such kills. Groups stay (class, keyword, row shape). The owed list can only grow from this.
- Old result files: class names still load; an old `bound-widened` is read again from its `row` (`effective_class`), and keeps its name if no
  row is there.
- Same mutant set: `lane-m/count.py` runs the old tool (`git show HEAD:`) and the new one over every error and verified test of the base
  regeneration: 0 cases differ once the two new names are read as `bound-widened`. (The briefing's "910 .vpr-independent tests" I took as
  covered by this superset; I did not identify a set of 910 to run apart.)
- Ran: `python3 scripts/test_viper_mutate.py` (136 OK at the Commit 3 state). Not run: the other self-test suites and `--check-headers`.

**For the orchestrator's review (my reading of the briefing, which named only guards):** (a) negation and unknown positions are treated like guards;
(b) `guard-true` kills no longer cover its own group, so a `guard-true` group with one survivor is owed even where a twin kills it elsewhere.
Record 0067 item 2 lists "a guard set to true" among the weakening models, while m4.8.md l. 523 calls it strengthening; I took the strict side.
`amount-raised`, the walk, freeze and chain classes keep their own kills as cover. To undo (b), remove `guard-true` from `STRENGTHENING`.

## 2. Count (rows: expected; S/base/vpr, 19,893 .vpr; lane-m/count.txt, count.json)
| directory | tests | mutants |
|---|---|---|
| tests/memory | 4,904 | 149,185 |
| tests/long | 33 | 11,096 |
| tests/scalar | 760 | 4,310 |
| tests/vlibc | 160 | 4,073 |
| doc examples | 197 | 3,195 |
| tests/annotations | 189 | 1,250 |
| tests/run_contracts | 39 | 681 |
| **all** | **6,282** | **173,790** |

Per class: assert-dropped 68,423; bound-strengthened 38,893; guard-true 32,433; exhale-dropped 11,201; conjunct-dropped 7,728; bound-widened
7,111; amount-raised 2,533; clause-dropped 1,707; bound-moved 734; freeze (four) 2,231; walk (five) 666; measure-dropped 62; chain-cond (four) 68.
- 14 must-fail tests get no mutant at all (termination tests mostly: 7 tests/scalar, 5 tests/memory, 1 vlibc, 1 doc).
- NOT in the run: 280 `verified` tests with 2,317 walk, freeze or chain mutants (record 0077 item 13, 0078: there the dropped row must make a
  must-verify test fail). The briefing and 2212 say must-fail and expected rows. Your call whether to add them (small, 1.3%).

## 3. Timing (200 mutants drawn uniformly, seed 7, on clang4 at up to 64 runs beside the other lanes; lane-m/sample.json, sample.log)
| | runs | wall mean / median | verdicts |
|---|---|---|---|
| all but tests/long, mutants | 181 | 29.3 s / 11.9 s | 136 survivor, 32 lost, 10 new, 3 verifies, 0 invalid |
| all but tests/long, bases | 169 | 24.7 s / 11.6 s | |
| tests/long, mutants | 19 | 278 s / 300 s | 17 timed out (not measured), 1 lost, 1 same |
| tests/long, bases | 8 | 263 s / 300 s | 6 of 8 bases did not finish in 300 s |

- All but the long tier: 162,694 mutants, about **1,370 slot-hours**: at 64 runs, 21 h of uncapped time, **2.7 windows** (the mean has about
  +/- 25% from 181 skewed samples). By day at 4 runs about 4% a day.
- The long tier at the tool's 300 s limit: up to 920 slot-hours more, mostly for nothing. Where the base times out, no mutant runs (cheap).
  **Recommendation:** let it run last (it is ordered so) and cut it when the rest is done; list those tests as not measured, or give them a run of
  their own with a longer limit. Not decided by me.
- The 75% survivor share of the sample is per mutant and per test, before "a kill elsewhere"; it says nothing yet about unexplained rows.

## 4. The lane
- clang4 `~/cerastes-lanes/m4.8-mut` (`bin/` silicon.jar and z3 of this worktree, same sha256; `tree/` = base-wt's tests, doc, scripts with the new
  Commit 3 `viper_mutate.py`; `vpr/` = S/base/vpr; `run.py` = lane-m/run.py; `count.json`). JDK 17 is the image's own.
- **Running now:** container `cerastes-m4.8-mut` (cerastes-s8:26.04, `-d --init --memory 120g`, about 39 GB and 77 cores used at 64 runs), started
  02:13Z, restarted 02:16Z and 02:35Z (runner fixes; nothing lost). 120g, not 170g: 64 runs need far less and three other lanes are there.
- **At 02:42Z:** 1,635 of 6,282 tests and 3,850 mutants done (the short ones first): 1,790 killed, 2,058 survivor, 2 invalid. The limit is 4
  just then, because the host's load is 150 (the other lanes and 24 CI containers); it rises again by itself.
- **Not mutated so far:** `tests/scalar/negative/header_body_post.c` and `header_body_overflow.c` (base differs: the map spells the header
  `tests/scalar/negative/../headers/...`, the `expect:` line `tests/scalar/headers/...`; a limit of the tool, not fixed: give a run of their
  own or normalize the path, your call). Two mutants are `invalid` (`conjunct-dropped`, Silicon refuses the text).
- **Read progress (one file):** `ssh matt@clang4.cpp.al cat cerastes-lanes/m4.8-mut/progress.txt` (rewritten every 30 s). Also there:
  `base_differs.txt`, `not_measured.txt`, `failed_tests.txt`, `order.txt`, `run.log`.
- **Order:** long tier last, then bases over 120 s or without a verdict, then short first (`order.txt`; a resumed run keeps it and skips the
  first phase).
- **Jobs:** 4 from 05:00 to 21:00 UTC by itself; at night up to 64 less the other load; `echo N > cerastes-lanes/m4.8-mut/jobs` overrides
  (remove the file to return to the schedule).
- **Stop:** `ssh matt@clang4.cpp.al docker stop -t 30 cerastes-m4.8-mut`. **Resume:** `ssh matt@clang4.cpp.al docker start cerastes-m4.8-mut`.
  Finished tests are skipped and finished Silicon runs are cached, so a stop loses only runs in flight. The container ends when the run is DONE;
  it does not restart by itself after a host reboot.
- A run a limit ends is `invalid` in the results, listed in `not_measured.txt`, never a kill. The tool calls a memory kill "timed out after 300s"
  too; `run.py` keeps only true full-length time-outs, so the others run again on resume (within one test's result they stay listed).

## For the reading instance
- Results: `out/<test, / as __>.jsonl`, the tool's `--out` format. Owed list: `cat out/*.jsonl > all.jsonl`, then
  `python3 scripts/viper_mutate.py --vpr-dir <S/base/vpr> --from-results all.jsonl --owed <file.md>`.
- `S/tools/mutation_survivors.py` points at S15's paths and counts any kill as cover: do not use it as it is.
- Not built: triage's named entries (1116 and the others), `mutate.py` over doc examples and mask positives.

counsel calls: none. Processes of mine left: the clang4 container only.

## Addendum (02:52Z, the coordinator's decisions; where it differs from the above, this holds)
- **Lane phases** (`lane-m/run.py`): 1 = classes whose kill covers a group, over every test outside `tests/long` (95,825 mutants); 2 =
  `guard-true`, `bound-strengthened`, `bound-moved` over the same (66,873); `tests/long` (11,096) only where the file `run-long` stands in the
  lane folder (`touch` it, then `docker start`); else the runner ends "DONE but tests/long". Nothing is dropped. Results: `out/<test>.weak.jsonl`,
  `.strong.jsonl`; a file without the infix is a finished run of every class (made before the restart). `cat out/*.jsonl` still works.
- **Restarted 02:50Z** with the Commit 3 `viper_mutate.py` (path normalization) on the lane; at 02:51:50Z: phase 1 2,452 of 6,249 tests,
  6,994 of 95,825 mutants; limit 44; base_differs 0.
- **Projection, phase 1:** covering mutants of the sample 26 s wall (148, se 3 s): 88,831 left are about 640 slot-hours (+/- 25%), 10 h at 64
  jobs. By 05:00Z today about 17%, the day adds 10%, so it ends at the close of the night 30/31 Dec at 64 jobs, or in the night after if the host's
  load holds the jobs down. Phase 2 after it: about 800 slot-hours (33 sampled, +/- 50%).
- **Paths:** `parse_map` normalizes a map row's file (Commit 3, self-test). `header_body_post.c` and `header_body_overflow.c` run now (1 and 3
  mutants). `count.json` renewed for them: 173,794 mutants.
- **No mutant:** 12 tests, `lane-m/no-mutant.md` (all a loop's `decreases`).
- **Patches renewed:** `commit3-tool.patch`, `commit2-notes.patch`; applied to HEAD they give the tree's four files byte for byte.
  `test_viper_mutate.py`: 137 OK at the Commit 3 state, 139 OK with the note changes.
