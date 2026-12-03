# Status

Session log, newest first. Each entry says what is done, what is not, any surprises, the decision records added and
the exact first step for the next session. Trimmed at the end of M4.4c (owner, 2026-10-26) to the latest entry and a
history table; the full log up to M4.4c is `git show 1fcc43b:internal/status.md`, M4.4c's entry is
`git show fce46de:internal/status.md`, M4.4d's `git show 9017105:internal/status.md`, M4.5a's
`git show 72e30b3:internal/status.md`, S5's `git show 794e960:internal/status.md`, M4.5b1a's
`git show bdc6bd0:internal/status.md`, M4.5b1b's `git show 8003dca:internal/status.md`, M4.5b1c1's
`git show eab4058:internal/status.md`, M4.5b1c2's `git show a5e3e30:internal/status.md`, M4.5b1c3's
`git show 5ffb1a2:internal/status.md`, M4.5b2a's `git show 38877b4:internal/status.md`, M4.5b2b's
`git show 1bfa705:internal/status.md`, M4.5c1's `git show cbdcce5:internal/status.md`, and M4.5c2a's
`git show 7f11706:internal/status.md`, M4.5c2b's `git show d26a87c:internal/status.md`, and M4.5d1's
`git show 9d98fe8:internal/status.md`, M4.5d2a's `git show bb41d55:internal/status.md`, S6's `git show 9255b93:internal/status.md`, M4.5d2v's `git show c2bc48d:internal/status.md`, S7's `git show a660abc:internal/status.md`, M4.5d2b1's
`git show c1b691d:internal/status.md`, S8's `git show 15bcdc6:internal/status.md`, M4.5d2b2a's
`git show 19d977a:internal/status.md`, M4.5d2b2b's `git show e3f4b9f:internal/status.md`, M4.5d2b2c's
`git show 023ea50:internal/status.md`, M4.5d2b2d's `git show d88a457:internal/status.md`, M4.5e1a's `git show 685034b:internal/status.md`, M4.5e1b's `git show 7964d33:internal/status.md`, M4.5e1c's `git show c65f618:internal/status.md`, M4.5e1d's `git show 4e28487:internal/status.md`, M4.5e1e1's `git show f07d80a:internal/status.md`,
the first session of M4.5e1e2's `git show ae622e5:internal/status.md`, the first session of its
continuation's `git show 493a923:internal/status.md`, the second session of its continuation's
`git show 42880a1:internal/status.md`, the third session of its continuation's
`git show cd6ffb4:internal/status.md`, and the fourth session of its continuation's
`git show 8a323319:internal/status.md`; the re-plan of M4 and the planning of what is left of M4.5e1e2 (both
2026-12-01) are `git show 9b785a0a:internal/status.md`; Part W's entry (the last session of M4.5e1e2) is `git show b9a35f5c:internal/status.md`.

## M4.5e2, session 1 (2026-12-02/03): pointer arithmetic in code (Part A), the `*p` row's new clause (Flips P) and pointer updates (Part B); record 0065 filed; four commits and the close-out; the full check green on the box (18,978 tests passed, 0 failed); closed at split point 1; session 2 of M4.5e2 starts from Part X

**What a reader needs first.** This was the first execution session of M4.5e2 (`.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`).
It filed record 0065 and built three things:
- **pointer arithmetic in code**: `p + i`, `p - i`, `*(p ± i)`, `p - q`, and `<`, `<=`, `>`, `>=` on pointers;
- **the new clause on the `permission` row** of a plain dereference: "…, or `p` may be one past the end of its object". This changes position maps only.
- **pointer updates**: `p++`, `++p`, `p--`, `--p`, `p += i`, `p -= i` on every pointer place the encoder already writes, and `*p++ = v`.

All three are on the branch `m4.5e2-s1`: four commits, the close-out `7e39d4bc` and a corrections commit after it. Nothing is pushed. **The full check is green** on the box at Commit 4 (`CERASTES_LONG=1`, 32 jobs, 1 h 14 min): 18,978 tests passed, 0 failed, 12 skipped, the long tier included; the Viper lint and the VIR self-test are clean.

**Soundness.** Four audit rounds (A, A2, B and B2) found nothing blocking, and no wrong program that verifies is known.
- Round B asked whether a block can be leaked without a report when an owner is stepped to an interior pointer through an alias and a loop follows. Short read B2 settled it: no missed leak (question 485).
- The session closed at the plan's split point 1. Part X is next and has not started.

**Sessions used against planned** (`plan.md`, "Against depth", rule 3): **1 of 5** (likely 6 to 7). The plan expected session 1 to be Step 0, A and B, and that is what it did.

**What the owner is asked** (handoff §8, last subsection; each is written out in full with its options, as you asked on 2026-12-02):
- **Four questions you answered inline, re-asked in full:** 453 (`calloc`'s zero facts), 454 (`free`'s form; the paper you pointed to is summarised there), 460 (the fact a walking pointer needs in a loop) and 462 (sorting in M4.5e2).
  - None blocks session 2. 460 is Part D's (session 3); 453 and 454 are H1's (session 4); 462 concerns the row's close.
  - Each is fail closed either way, and each has a recommended default.
- **For your review, no decision waiting:**
  - question 485, written out in full: why an owner moved through an alias cannot hide a leak in a loop;
  - the advisor's answers 468 to 486;
  - question 455's answer against what was built. You answered "Keep" to text that said a stepped owner is reported as `permission`. As built, an owning local, cell, global or local structure's member reports `leak` at the step, and only a member reached through a pointer reports `permission`. Both are reported at the step's line, so both fail closed. Record 0065 item 6 has the detail.
  - the one `expect:` row of a committed test that changed: `ptr_arith_add_null.c`'s `lifetime` row, dropped with the contract its program gained in Commit 4. §8 explains it under invariant 1.
- **Before you merge:** your typo fix in the main checkout's `internal/handoff.md` ("problematic") is carried in the branch. Discard the local edit first (handoff §2, step 1), or the merge stops on it.
- **The cleanup script**, `internal/pending/m4.5e2/s1/cleanup.sh`. It lists by explicit path or name what this session and earlier ones leave and no later session needs: worktrees, refs, box directories and Docker containers. Running it is your decision; it deletes nothing that is live.

**Done** (local commits on `m4.5e2-s1`, no Claude trailer):
1. `b1344a78`, Commit 1: record 0065 filed from the plan's section 7, revised by probe P86 and spike S51 and by the advisor's checkpoint 1. Also in it:
   - `internal/il-inventory.md`'s chapter "M4.5e2";
   - spike S51's 40 Viper fixtures (`tests/viper-smoke/memory/s51_*.vpr`);
   - eight staging pins;
   - `plan.md`'s move of the pure-body form to M4.5f1's row (your answer 451).
2. `10c2f460`, Commit 2: Part A (record 0065 items 2 to 5).
   - In VIR, `ElemAddr` gains a form (`Subscript`, `Add`, `Sub`) and there is a new `PtrDiff` node.
   - Rows: null, lifetime and an `out-of-bounds` row for `p ± i`, with one past the end allowed. `lifetime`, `pointer-comparison` ("may not point into one object") and `overflow` for `p - q`. `lifetime` and `pointer-comparison` for the orderings.
   - In the encoder, the gate `kPointerArithmetic` opens in code only (the annotations are Part C's).
   - Rejected, each with its home in record 0065 item 1's table:
     - the folded integer forms over addresses;
     - row-pointer arithmetic (M8; question 479);
     - arithmetic on `void *` and on function pointers (M8);
     - the pure body (M4.5f1; question 451);
     - an ordering against a null constant (item 5);
     - a structure copy whose source is formed by `+`/`-` and has an array leaf (question 480).
   - Flips A as pre-approved, except the C++ file `global_address_arith_cpp.cpp` (below).
   - 44 test files and four doc examples; the `memory.adoc` section "Pointer arithmetic" and the error-messages paragraphs.
   - `run_tests.py` allows EDG's #170-D (`pointer_outside_base_object`) beside an `out-of-bounds` row (question 480).
   - Part B's encoder half went into this commit behind its closed gate (`kPointerUpdates` false).
3. `fbe80ecf`, Commit 3: Flips P (record 0065 item 3; your answer 447).
   - The clause is keyed on the VIR node: a place reached by dereferencing a pointer value with no bound row before it. `p[i]` places and places reached by name keep their text.
   - No `.vpr` line changed over 7,708 regenerated programs and 3,698 VIR self-test cases.
   - The maps of 2,849 regenerated programs and 562 self-test cases changed, every line explained by the inverse rule.
   - The tutorial's and the reference's console blocks were updated, and 21 lines of lint test data.
4. `f9774f1b`, Commit 4: Part B (record 0065 item 6) and the session's close-out.
   - Every update kind is built as an `Assign`, `AssignE`, `Store` or `StoreE` through `compound_value`'s pointer arm (trap 6), so `assigned_params` and `--strict-init` see it.
   - The new value carries Part A's rows.
   - A stepped owner is reported: `leak` at the step for a local, a cell, a global and a local structure's member; `permission` for a member reached through a pointer.
   - Rejected:
     - `*p++ = *p` and kin (`unsequenced_modification`, both modes; question 470);
     - C++'s `bool += p` (472);
     - updates of `void *`, function pointers and row pointers;
     - under `--strict-init`, a marked local, global or member stepped by name (475, narrowed by 482).
   - The bound row's words for the `Add`/`Sub` forms say "before the start or beyond one past the end" (question 486).
   - Also: 36 Part B test files, the pins round B and short read B2 asked for (the alias, loop, `main` and `?:` copy pins, 12 files, the slowest 82 s), the doc example `memory/pointer_step.c`, the record amendments, `internal/encoding.md`, and `check.sh`'s `VIR_CASES_MIN` raised from 3,644 to 3,725.
5. `7e39d4bc`, the close-out: this entry, the handoff, `internal/pending/m4.5e2/s1/` (the session's reports, probes and logs) and the cleanup script.
6. A corrections commit after it, documents only. It fixes statements of the close-out the advisor found wrong or missing: the hours, the commit counts, item 18's status, the note on 455, the full check's commands for a cold start, and the box's quota.

**Not done:**
- Parts X, C, D, E and H1 to H4: sessions 2 to 6 by the plan's section 9.
- Record 0065 is accepted for items 2 to 6 and for item 1's rows of those forms. Item 18 is amended (question 485) and stays filed: it is Part H1's. The other items stay "filed".
- `plan.md`'s Done row waits for H4.

**Sizes and hours** (the plan's section 1 and section 9):
- `src/` and `include/` without the self-test cases: **+1,082 −134**, against Parts A and B's 1,000 to 1,800.
  - Commit 2: +1,011 −127, with Part B's encoder half (about +117).
  - Flips P: +33 −4.
  - Commit 4: +48 −13.
- The VIR self-test cases: +2,017.
- The lint: **0 lines**, against 150 to 400 estimated. `scripts/lint_viper.py` is byte for byte unchanged all session (md5 `aa1469078ea236105ae3cf3144f5f195`): the current lint accepts every new row on its real text, so no lint audit round was owed.
- Hours from 16:35 UTC, against the plan's estimates:
  - Step 0 and Commit 1: 1 h 12 min (estimate 2).
  - Part A to Commit 2: 2 h 55 min (3.5).
  - Flips P (Commit 3, beside Part B): 45 min.
  - Part B to Commit 4: 3 h 04 min from Commit 2, with Flips P's commit inside it (2.5).
  - Close-out: 1 h 58 min to the close-out commit, the full check's 1 h 14 min included (3).
  - Total: 9 h 09 min, 16:35 to 01:44 UTC. The corrections commit took about 15 minutes more.
- **The split.** Session 1 closed at Commit 4, the plan's split point 1. That was not by hours alone.
  - At Commit 4, 7 h 11 min were used. Part X's estimate is 1.5 h and the close-out's 3 h, so 11 h 41 min in all, under twelve. By section 9's rule alone, Part X would have started.
  - It did not, because of question 465: "question 343's row is the first part of the second session, not of the first". You answered "Ok".
  - Flips X also re-runs every test whose Viper it changes, and that run belongs inside the box's window together with the full check.
  - The advisor confirmed the close at checkpoint 3 (23:29 UTC).

**The acceptance runs** (all on Commit 4, `f9774f1b`):
- **The session's 152 new or changed test files, once on the Mac** (107 in `tests/memory`, 40 S51 fixtures, 5 doc examples; 3 min 36 s): **412 passed, 0 failed**. Native compiles: Apple clang 79 and GCC 79.
- **The preflight on the box** (lane `work`, inside the window; `build/m4.5e2/preflight/`): every step of `check.sh` but `tests` exited 0.
  - The cheap checks: `shellcheck`, `format.sh --check` (98 files), `py_compile`, 6,972 test headers, 397 doc examples, `mutate.py --validate` (12,864 mutants), the EDG configuration, the vlibc headers.
  - The eight harness self-tests: `run_tests` 1,288, `lint_viper` 1,490, `walker_oracle` 79 and the rest.
  - The VIR self-test: 3,725 lowering and 640 rejection cases, 0 problems, all 3,725 lint clean.
  - The walker oracle (136 goldens) and the docs, built with `--html` checked.
  - At advisor checkpoint 5's request, the three items the first briefing left out:
    - The regeneration of all 7,808 programs against `e2-jb2`'s: only the two test files changed since then and the 12 new pins differ. All 7,808 lint clean.
    - The session's 81 VIR cases through the harness: 81 passed.
    - `rejections.py --base`: identical to `e2-jb2`'s.
- **The full check** on the box, once, after the last code change (`CERASTES_LONG=1 CERASTES_JOBS=32 scripts/check.sh` on `f9774f1b` in the container `cerastes-fullcheck-ubuntu-26.04`, 2026-12-03 00:24 to 01:38 UTC): exit 0, `check.sh: all green` and `long tier: ran`. 18,978 tests passed, 0 failed, 12 skipped (native compiles: clang 3,590, GCC 3,590); the Viper lint 7,808 files clean; the VIR self-test's 3,725 cases passed and lint clean; the walker oracle and the docs green. No full check ran on macOS; the session's new tests passed there (above). The close-out commit after it changes only `internal/` and `plan.md`.

**Audits** (reports in `internal/pending/m4.5e2/s1/`):
- **Round A** (Part A, on `e2-a01`): about 480 probe runs. Nothing blocking.
  - Should-fix: a call message (`*p + 2`); the copy of an array-leaf structure from a `Sub` element (fixed as the rejection of question 480); pins.
  - An older internal row at `return &(p + 3)->x;` after the right error (exit 3, fail closed) went to M4.8.
- **Short read A2** (the final Part A tree `e2-j2`): 261 verify runs. Nothing blocking: `gm[0] + 4` is `out-of-bounds`, and the dangling-return callers fail.
  - Should-fix: the copy guard missed a macro-written source (fixed in `e2-edg11`) and a pointer-local source (lint-refused, fail closed; S9, with question 442).
- **Round B** (Part B and Flips P's diff, on `e2-jb1`): nothing blocking. Trap 6 holds, and Flips P holds (166 programs re-emitted, `.vpr` identical).
  - Finding 3: a store through an `int **` alias into an owning member or global reaches no value row at the update.
  - Finding 4: a marked local stepped through an alias under `--strict-init`.
  - Missing tests.
- **Short read B2** (`e2-a03`, whose `src/` is Commit 4's): 177 verify runs. No missed leak, so nothing blocking.
  - Item 1 holds, for a reason other than the one the record gave. Each loop exemption term without an offset carries a token its invariant holds, and every exit row carries `offset_of == 0`. Record 0065 item 18 and record 0059 item 10 are restated (question 485).
  - The copy guard does not cover value wrappers: a comma source is lint-refused, and a `?:` source is pinned (question 484).

**Settled with the advisor** (handoff §8, numbered from 468; each says first whether it is fail closed; each fail closed or without soundness content):
- 468: C++'s `null + 0` (S51 (b)).
- 469: Flips P's classes.
- 470: the compiler cells (shapes the compilers warn about, rejected).
- 471: the `owns_block` staging pins' homes.
- 472: `bool += p`.
- 473: `m + i` of a row; reversed by 479.
- 474: the folded-constant gate, corrected by 478.
- 475: a stepped marked target under `--strict-init`.
- 476: wording and backstops.
- 477: the end-to-end probe's rows.
- 478: C++ folds `&g + 1 == &h`, so Flips A's C++ file keeps its rejection.
- 479: all row-pointer arithmetic rejected, M8.
- 480: audit round A's copy rejection and #170-D.
- 481: S51 (b) re-timed. `null + 0`'s non-null form stays, and this was not a clean measurement.
- 482: the strict-init alias route listed under record 0042 item 8, for M4.8.
- 483, corrected by 485: alias stores into owners, and the restated argument.
- 484: comma and `?:` copy sources.
- 486: six committed self-test cases' expected wording.

**Cases re-pointed:**
- **Six committed VIR self-test cases** (`selftest_cases40.inc`): their expected message gains "before the start or" with the wording fix. Category, line and count are unchanged, checked by the inverse rewrite (question 486).
- Flips A:
  - `array_reject_pointer_arith.c` and `reject_struct_member_arith.c` are deleted, since what they rejected is accepted now;
  - `global_array_reject_expressions.c` line 37 is lifted;
  - `global_address_arith_cpp.cpp` keeps its rejection (478), and only its pin comment is re-pointed.
- Flips B: the two staging pins `reject_ptr_step_incdec.c` and `reject_ptr_step_compound.c` are deleted.

**Corrections under question 160** (each on a test file new this session, before its first green run; no existing `expect:` line changed outside Flips A, B and P):
- A precondition that could overflow, rewritten (several Part A files).
- A `lifetime` row beside `null-dereference`, and a `permission` row beside `out-of-bounds` (as `range_index_bound_high.c` has).
- `take(int *p)` → `take(int *)` in two files: a named parameter with no contract draws `lifetime`.
- `ptr_step_owning_member.c`: it lacked `<stddef.h>`, and its row is `permission @ L17` at the step.
- `ptr_step_owning_loop.c` and `ptr_arith_add_null.c` rewritten to fail once (the advisor).
  - `add_null` was committed in Commit 2 with two rows, `lifetime` and `null-dereference` at L11.
  - Its program now carries `CERASTES_REQUIRES(p == NULL || cerastes_owns_range(p, 2))`, so only the null row can fail. Commit 4 drops the `lifetime` row.
  - This is the one change to an `expect:` line of a committed test. The test is this session's own, and the change came with the program that justifies it.
- `ptr_step_seq_call.c` gains the `live(q)` its callee keeps.
- Two tag corrections after Part A's first joined proof.

**Deviations from the plan** (the state log has each with its time):
1. edg-backend ran one single-file probe in lane `edg` during the read-only site table.
2. A glob copied 11 existing `reject_owns_block_*.c` tests into the test-mutator's pin directory, and they ran once (all passed). The permission check refused removing the copies; they stay as scratch.
3. The test-mutator ran one `ls` in another agent's lane.
4. The lint-owner ran the three lint self-tests at Step 0, which section 4's Step 0 rows do not list, and copied the baseline by raw `ssh`/`scp`.
5. Agents were replaced before the plan's 450k-token line, each at a task boundary:
   - edg-backend-1 at 427k and edg-backend-2 at 419k;
   - test-mutator-1 at 398k and test-mutator-2 at 394k.

   One agent went past the line: il-analyst-3 ran to 466k while finishing its line of sub-steps, `e2-il14` to `e2-il16`. Four il-analysts were used in all.
6. **Flips A's C++ row did not happen:** C++ folds the whole comparison to an integer constant (478).
7. **Your box cleanup at 19:24** removed four of the six lanes in the middle of Part A, including Part A's first joined-proof outputs and audit round A's lane outputs. Round A's sources survived on the Mac.
   - edg-backend rebuilt the lanes from `base` (a `docker restart`, no container removed).
   - Part A's joined proof was rerun on the final tree.
   - You removed the full check's container at 19:44. It was recreated as `cerastes-fullcheck-ubuntu-26.04` over the same directory, as you asked.
8. Permission denials, each stopped and not worked around: three removals of scratch files by agents.
9. il-analyst-4 ran the VIR self-test once on the Mac; the lane's run of the same cases gave identical outputs.
10. The composed tree `e2-j2` had lost the executable bit of two scripts; Commit 2 restores it.
11. S51 (b)'s re-timing ran inside the window but at the capped 4 jobs.
12. Flips P's 200-file sample ran on the tree with Part B (`e2-jb1`), whose maps for existing programs equal Flips P's own.
13. The test caps were passed: Part A has 51 files against 30, and Part B 36 plus the B2 pins against 26. Each extra file is a pin an audit or the advisor asked for.
14. Part A's tests ran on two joined trees, because the tree changed (questions 479 and 480) and the first run's outputs were lost with the lanes.
15. Task 18's first run of the short read B2 pins ran copies in a temporary directory, so the twin headers did not resolve. This was a mechanics failure, not a result. The pins were rerun once from their real paths in lane `work` and the copies removed.
16. The preflight was run by a fresh test-mutator (instance 4), not shared among the test-mutator, the lint owner and edg-backend as section 4's row says, because the other agents had ended. It ran `check.sh`'s steps except `tests` and the VIR self-test's harness run. The session's new and changed VIR cases had gone through the harness at each sub-step.

**Runs outside section 4's table:** deviations 1, 2, 4, 9, 14 and 15 above. Also the extra runs the audits asked for: the pins of rounds A, B and B2, and the timed runs of `cg3` and `md` alone.

**Advisor calls:** nine:
- the check that it answers;
- checkpoint 1;
- four batches of questions (calls 3 to 6);
- checkpoint 3 (the split);
- checkpoint 5;
- the review of the close-out commit, which led to the corrections commit.

**Surprises:**
- **The lint needed no change.** Every Part A and Part B row lints clean on its real text. The plan had budgeted 150 to 400 lines.
- **edg-backend found an unsoundness in its own first draft** of Part A's encoder half, before any audit: the structure copy's `stable()` dropped the element form, so `*(p - 1)` would have been read as `p[1]`. It was fixed before the first snapshot (log, 18:03).
- **C++ folds `&g + 1 == &h` to an integer constant.** So the widening the advisor first gave for Flips A's C++ file (474) had no consumer. It was corrected (478) and narrowed to `+`/`-` in address constants.
- **Row-pointer arithmetic had no consumer:** `m + i` of a row is never what an accepted program needs. All of it went to M8 (479, which reverses 473).
- **The argument for the loop terms without an offset was wrong, though the conclusion holds.** The record said every owner update passes a value row; an alias store passes none. What holds is that each loop exemption term without an offset only carries a token the invariant holds, and every exit row carries `offset_of == 0`. This is a trap for Part H1, when an owner may first hold an interior pointer.
- **The box's quota:** at 19:08 the box was at 298 GB of a 290 GB soft quota.

**Cleanup** (the owner, 2026-12-02: remove what the session made and no one needs, or hand over a script).
- **Removed by the session** on 2026-12-03 around 01:45 UTC:
  - its outputs in the six lanes, 5.5 GB (`build/e2-*`, `e2il`, the audit rounds' probe directories, the frozen base lint), whose sources and reports are in `internal/pending/m4.5e2/s1/`;
  - its 27 bundles on the box;
  - its audit worktree `.claude/worktrees/m4.5e2-audit`.
- **Kept for session 2:** the six lanes with clean checkouts, and the full check's container `cerastes-fullcheck-ubuntu-26.04`, which the session created, under the descriptive name the owner asked for. The `refs/tmp/e2-*` refs stay until M4.5e2 closes, since its reports name them.
- **For the owner:** `internal/pending/m4.5e2/s1/cleanup.sh`, a dry run by default.
  - It removes, by explicit path and name, what earlier sessions left: ten worktrees and four merged branches of M4.5e1e2, 810 temporary refs, seven containers whose directories are gone, an unused image, old bundles and about 25 GB of M4.5e1e2's lane outputs.
  - With `--optional`, it also removes S8's CI rehearsal profiles (about 37 GB).
  - It also gives the commands to remove this session's own worktree once the branch is merged.

**First step of the next session:** an execution session, started with `claude --agent orchestrator --model fable --effort high` (the owner set the orchestrator to Fable at `high` and the soundness-auditor to Fable at `xhigh` on 2026-12-03; this entry first said Opus at `xhigh`) and the first message `M4.5e2, session 2, from Part X (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md)`.
- It runs on the branch `m4.5e2-s2` and the worktree `.claude/worktrees/m4.5e2-s2`, both made at this session's close from the close-out commit.
- It begins with the plan's Step 0 on its own base (one hour in a later session), then Part X (question 343's row, Flips X, its own commit), then Part C.
- Read record 0065 as amended, especially items 2, 6, 7 and 18. The trap for H1 is in item 18.

## Planning of M4.5e2 (2026-12-02): one plan for five sessions expected, approved; the handoff, this file and `plan.md` consolidated; no `src/`, no test, nothing run on the box; an EXECUTION session of M4.5e2 is next

**What a reader needs first.** M4.5e2 (pointer arithmetic and heap arrays) is planned in full:
`.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, approved by the owner on 2026-12-02. It is one plan
for every session of the row, written for the ensemble of 2026-12-01 (an Opus orchestrator at `xhigh`, four Sonnet
agents of which one holds the lint, the Opus soundness-auditor, the advisor), with each agent's briefing in its
section 14. **Record 0065 is not written yet:** the plan's section 7 holds its rule text, and the first session's
orchestrator files it before any code (the owner's answer to question 444). Nothing in `src/`, `tests/` or
`scripts/` changed, and nothing was run: the planning read the tree at `d3438ec6` with three read-only surveys
(the encoder's and the lowering's sites for pointer arithmetic; the heap model; contracts, pins, fixtures, pages
and the port), and the planner checked their soundness-relevant claims against the source (marked in the plan's
section 5). **Nothing unsound was found or is known.**

**The size, and the owner's answer.** `plan.md` had the row at "2 (3 to 4) sessions; not surveyed". The surveys
size it at 5,960 to 10,700 `src/` lines and 2,250 to 4,300 of lint: **five sessions expected, six to seven
likely.** That is the tripwire of "Against depth", rule 3, so the owner was asked before the plan was written
(question 446) and chose **"One row, consecutive"**: pointer arithmetic first (Parts A, B, X, C, D, E), then heap
arrays (H1 to H4), predicates after it. `plan.md`'s figure is now 5 (6 to 7); each status entry reports sessions
used against 5, and at the close of a tenth session the owner is asked again. **Sessions used against planned for
this row: none of five** (this planning is not an execution session).

**The owner's answers at this planning** (the question dialogs; handoff §8 has each with its alternatives):
- **444** record 0065: "Plan carries it" (question 422 had said the planning writes it).
- **445** the team: "Keep the lint-owner" (four Sonnet agents alive at once).
- **446** size and order: "One row, consecutive".
- **447** question 229: "Keep `permission`" for a plain `*p` one past the end; `*(p + i)` and `p[i]` get the
  `out-of-bounds` row; the `*p` row's message says the pointer may be one past the end (Flips P: maps only).
- **448** question 343's explicit row: "Uniform, narrow fallback" (Flips X, its own commit).
- **449** the sized and aligned forms: "All four now" (`realloc`, `free_sized`, `aligned_alloc`,
  `free_aligned_sized`, with a ghost alignment fact per block), against the planner's recommendation to send the
  aligned pair to M8.
- **466** the four deferrals at the row's edge: "All four as planned" (two atoms on one parameter: M4.8; element
  atoms and ranges on a global or member base: M8; heap arrays of structures with an array, owning or marked
  member: M4.8; an `owning(n)` count on a member or global that is not a constant: M8).
- **467** question 237's fix changes existing programs' Viper: "Pre-approve, narrow fallback" (Flips D1, its own
  commit).
- **438 to 443** (Part W's questions): the owner had written "Follow recommendation" under each in the main
  checkout; committed as written before anything else (`9b785a0a`). S9's row in `plan.md` already held 438 to 442
  by default; 443 stands as done.

**The planner's defaults, for the owner's review** (questions 450 to 465; the plan's section 15 and handoff §8;
each fail closed): an ordering comparison in an annotation is a statement ("one object and ordered") and draws no
row, so its negation is not the opposite ordering (450); pointer arithmetic in a `pure` body stays rejected (451);
an element atom is the range of one element (452); a `calloc`'d structure accepted today keeps its per-element
zero clauses, so no existing Viper changes there (453); programs with no array allocation of a type keep their
heap Viper byte for byte (454); an owner never holds an interior pointer (455); `owning(n)`'s count (456); the
accepted size spellings (457); C++'s `null + 0` by a spike with a fallback (458); `realloc(p, 0)` is
`precondition` also for `vlibc_realloc` (459); a walking pointer's fact without changing an existing loop's Viper
(460); the tutorial gains sections, not a chapter (461); the insertion sort is written for cerastes (462);
`aligned_alloc`'s alignment is a constant (463); stale texts are re-pointed when touched (464); question 343's row
opens the second session (465).

**Done by this session** (documents only; local `main`, no Claude trailer, not pushed):
- `9b785a0a`: the owner's inline answers to 438 to 443, as written.
- The planning commit: the plan; `internal/handoff.md` consolidated (3,059 lines to 1,659: §3 regrouped by the session
  that consumes each note, 786 lines to 685; §8's answered questions 224 to 443 as a digest; the section numbers
  unchanged; the file as it stood is `git show 9b785a0a:internal/handoff.md`); this file (the two
  documents-only entries of 2026-12-01 are rows of the history table now); `plan.md` (its history paragraph cut
  to what is live; M4.5e2's row and estimate; what the plan sends to M4.6, M4.8 and M8; the wrong citation of
  record 0050 item 6 corrected); a superseded note on `internal/pending/m4-replan/c-m4-5e2-inventory.md`.
- The branch `m4.5e2-s1` and the worktree `.claude/worktrees/m4.5e2-s1` from that commit (source only).

**Corrections the surveys made to earlier documents** (the plan's section 5.7): the lint's `alloc_contract` pins
an address-taken local's allocation, not the heap (the heap's `len == 1` pin is `view_problem`'s prefix);
`owns_block(&p[1])` is rejected before the site the inventory named; the offset of an address constant is
`variant.address.offset` in bytes; `calloc` already has its contract in vlibc (record 0050 item 6 is about the
four functions declared without one); there are no `s24*` fixtures.

**Deviations from the approved plan's Part II** (the plan's section 16 as approved; the saved plan's section 16
says what was done):
- Row 1 of `plan.md`'s table "The order of what is left" (Part W, done) was kept, not removed: the text around the
  table cites its rows by number.
- The handoff's pointers name `9b785a0a` (the commit with the owner's answers) as the file before the
  consolidation, where the approved text said `d3438ec6`.
- §8's digest starts at question 224, not 287: the block "Answered 224–286" was already a digest and is its
  first row.
- §8 gained a subsection the approved text did not name, "Reviews still outstanding from before this planning":
  the drafting agent found rulings with no line of the owner's (below), and they are listed, not dropped.
- The saved plan differs from the approved file outside its section 16 in five places, none a rule: the head (the
  two-part note replaced by "approved by the owner that day"), the "Part I" header removed, the pointer of the
  handoff's old state, the name of audit round 4's probe `c/d2c.c` beside its text in section 15, and one sentence
  of section 15 put in the past tense (`diff` of the two files shows only these hunks).
- Who drafted: two agents on Opus wrote the regrouped §3 and the §8 digest into the session's scratchpad; the
  planner read both, moved three notes (ruling 353 to M4.5f3; a quantifier base form to M8; one unverified note
  restored under M4.8), added two (questions 378 and 416), shortened the digest's copy of questions 430 to 437
  to a line each and assembled the file with a script. The itemised list of what was left out of §3, each with
  its old line range and reason, the digest's check list and the two scripts are
  `internal/pending/m4.5e2/planning/`.

**Advisor calls:** four (the approach before the surveys returned; the design positions; the finished plan; the
close).

**What the consolidation found** (a script compared every test file name, `internal/pending/` and `build/` path
and question number of the old §3 with the new handoff, the plan and `plan.md`: nothing live is in none of them):
- **Reviews that are still outstanding** (no decision is waiting): the advisor's rulings 358 to 362, 364 to 368,
  370 to 372, 375, 376, 378, 387, 388 and 392 of the continuation's third session, the planner's defaults 414 and
  416 to 418 of 2026-12-01 and the advisor's rulings 430 to 437 of Part W have no line of the owner's. They are
  listed in handoff §8 ("Reviews still outstanding from before this planning") and in its last list, item 18.
- **Question 378's fix was never built** (fail closed either way: a category): `v[0].a[1] = v[0].a[1]++` is
  reported `unsequenced` where its siblings are rejected `unsequenced_modification`; record 0064 item 11 still
  says "pending". It is in §3's M4.8 list now.
- **Question 416's texts were never re-pointed:** `src/vir/check.cpp` 1440, 4138 and 6139 and three texts of
  `src/backend/encode.cpp` still name "Part F". In §3's M4.5e3 notes now.
- Removed from §3, each named in `git show 9b785a0a:internal/handoff.md`: the notes M4.5e2's plan digests (its
  section 15) and the "for the next session" notes of M4.5e1e2's finished sessions (the encoder draft of Part E,
  the snapshot mechanics, rulings since built).

**Surprises:**
- The row is two and a half times its guessed size; the heap half alone is about three sessions, because one
  slot per heap block is assumed at about thirty sites of the lowering and by the lint's view rule.
- Two range atoms on one parameter are refused today (record 0060 item 1: M4.8), so the classic
  `owns(a[i]) && owns(a[j])` waits for M4.8 even after the element atom lands; the owner confirmed it (466).
- `realloc`'s contract fits neither of the two shapes the encoder reads for every trusted `void *` routine,
  called or not: the reader must land in both repositories before vlibc's header changes, or every unit that
  includes `<stdlib.h>` exits 3.
- Question 237's fix changes the Viper of existing programs that verify today (the advisor caught that the
  plan's first draft said it did not); it is Flips D1 now, pre-approved (467).

**First step of the next session:** an execution session, started with `claude --agent orchestrator --model opus
--effort xhigh` and the first message `M4.5e2 (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md)`. It
starts at the plan's section 6 (Step 0) on the branch `m4.5e2-s1`: the box lanes, the baseline, probe P86 and
spike S51, record 0065 filed from section 7, then Parts A and B.


## History (one row per session; the full entries are in `git show 1fcc43b:internal/status.md`)

| Session | Date | Branch, merge | Records | Outcome |
|---|---|---|---|---|
| M4.5e2, session 1: pointer arithmetic in code, Flips P, pointer updates | 2026-12-02/03 | `m4.5e2-s1` (not merged; nothing pushed) | 0065 filed; accepted for items 2 to 6 and item 1's rows of those forms; 0028, 0039, 0042, 0059 amended | `p + i`, `p - i`, `*(p ± i)`, `p - q` and the orderings in code with their rows; the `*p` row's one-past-the-end clause (maps only); `p++`, `p += i` and kin on every pointer place, a stepped owner reported; four audit rounds, no wrong program verifies, no missed leak; the lint unchanged and clean; the full check green (18,978 passed, 0 failed, long tier); 1 of 5 sessions; questions 468 to 486 settled with the advisor, 453, 454, 460 and 462 re-asked in full |
| Planning of M4.5e2 (documents only) | 2026-12-02 | local `main` (not pushed) | none (record 0065 is filed by the first session) | the plan `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md` approved; the handoff, this file and `plan.md` consolidated; the entry above |
| Re-plan of M4 (documents only) | 2026-12-01 | local `main`, `c84e5c12` | none | the order of what is left, a home for every form deferred to M4.5e2, the rule against depth (`.claude/plans/m4-replan-order-and-homes.md`; questions 420 to 428); the full entry is `git show 9b785a0a:internal/status.md` |
| Planning of what is left of M4.5e1e2 (documents only) | 2026-12-01 | local `main`, `3d325a7b` | none | `.claude/plans/m4-5e1e2f-arrays-of-structures.md` approved (Part W; Parts G, M and F, which the re-plan moved to M4.5e4 and M4.5e3; questions 407 to 419); the full entry is `git show 9b785a0a:internal/status.md` |
| M4.5e1e2, Part W (its last session) The type witness in the emitted Viper; the lint's proving tools | 2026-12-01/02 | `m4.5e1e2f-arrays-of-structures` (not merged at the session's end; nothing pushed; local `main` one commit ahead of `origin/main`) | 0064, item 17 "The type witness" accepted as built | The head line of each method built from a C function and of `program_start` names each structure root's type (`// cerastes:struct-types`, question 405), no position map moved and every changed Viper text differs only by the comment; the lint reads each group under its own type's table, so a unit with two global arrays of structures of two types lints clean and a group stated at another type's counts is refused (but a structure global's group restated with its own fact: question 439); `lint_mutate.py` and `lintcmp.py` committed; the diagnostics that named M4.5e2 for forms sent elsewhere re-pointed (question 429); three audit readings, no wrong program verifies, two lint-combine regressions against the base lint found and fixed; three lint admissions equal to the base for the owner (438 to 440); the full check green on the box (18,577 passed, 0 failed); M4.5e1e2 done |
| M4.5e1e2 (the continuation's fourth session) The lint step; three dimensions for automatic locals and for a parameter that takes matrices | 2026-12-01 | `m4.5e1e2e-arrays-of-structures` (not merged at the session's end; nothing pushed; local `main` two commits ahead of `origin/main`) | 0064, for the items built (item 13 "Three dimensions", item 17 "The lint step as built") | Two steps by the owner's word, then a planning session: the Viper lint's known gaps worked through (its table keyed by structure type; older rules tightened; a hole of that change found by an audit round and closed; what the type key cannot tell listed, question 405); `int c[2][3][4]` and `v[i].m[j][l]` as automatic locals with invariant reads and every cell type; a parameter that takes matrices with ranges, contract reads, loops and two places in one contract; the encoder's depth-3 gate split by position; whole values and guarded ranges at this depth rejected (396, 397); two Part E pins that failed on macOS fixed (395); six audit readings, no wrong program verifies; closed inside three dimensions under the twelve-hour rule (402): static storage, members and a range over structures with a matrix member not begun; the third session's reports, lost with its worktree, partly read back from transcripts; the full check green on the box at Commit 9 `8bcf06d7` (18,557 passed, 0 failed, 12 skipped; the long tier ran) |
| M4.5e1e2 (the continuation's third session) Arrays of arrays through two dimensions; `v[i].a[j]`; structure values that hold a matrix | 2026-11-26/27 | `m4.5e1e2d-arrays-of-structures` (not merged at the session's end; nothing pushed) | 0064, for the items built (0024, 0028, 0039, 0059, 0060, 0063 amended) | Part E of the continuation plan through two dimensions, in three commits: matrices as locals, array-of-rows parameters (three spellings and through a typedef), globals, `static` locals and members, with ranges over rows, contract reads, loops and sequencing; an element structure with an array member of scalars (`v[i].a[j]`) in every storage, with the whole-element copy; computed types of arrays of arrays and of structures; structure values that hold a matrix passed, returned and copied whole under the limit of 7 cells; three internal errors of one family found after the first commit and fixed in the second and third (fail closed, question 392); six audit readings, no wrong program verifies; the Viper lint grew by about 2,580 lines with listed gaps, so the next session opens with a lint step (369); three dimensions not built (the owner's context condition), a matrix of structures not built (363), Part F not begun; the full check green on the box at Commit 7 `0a4eb26` (18,190 tests, the long tier included) |
| M4.5e1e2 (the continuation's second session) A structure with an array member on the heap, with owners and markers, behind a heap read, in loops | 2026-11-26 | `m4.5e1e2c-arrays-of-structures` (not merged at the session's end; `main` merged locally by the owner, not pushed) | 0064, for the items built (0040, 0045, 0047, 0052, 0054, 0055, 0058, 0063 amended) | Part D of the continuation plan's six: for a structure whose array members are arrays of scalars, heap storage (`calloc` up to 24 values, question 354), an `owning` or marked member beside the array, markers and `owning` on a pointer to it, contract places through a heap read, a partnerless `ensures` atom, loops that carry such blocks and owners, written `owns` atoms in loop invariants; a structure whose array member holds structures stays rejected there (348); two crashes fixed; two audit rounds and a short read, no wrong program verifies; a lint edit denied by the permission system and not made (357); the full check green on the box at `86442ce` (17,488 tests); closed at the split point (Part E would have passed fourteen hours); an unproved encoder draft of Part E on a branch of its own |
| M4.5e1e2 (the continuation's first session) `restrict` rejected; ranges over structures; arrays of structures in static storage and as members | 2026-11-26 | `m4.5e1e2b-arrays-of-structures` (not merged at the session's end) | 0064, for the items built (0028, 0037, 0040, 0043, 0044, 0045, 0047, 0052, 0054, 0060 amended) | Parts R, C1 and C2 of the continuation plan's six: every `restrict` parameter rejected (the unsound forms no longer verify on the branch), questions 322 and 325 built; `owns_range` and `reads_range` over structures with element reads in contracts; global, `static` and member arrays of structures with their contract reads and by-value passing up to 7 values; four audit reads, no wrong program found; question 343 open (an exit 3, fail closed), 338–342 and 344–347 settled with the advisor; closed at the split point after Part C2 under the 12-hour rule, Parts D, E and F to a further session from the same plan; the full check green on the box at `46f34fb` |
| M4.5e1e2 (first session) Arrays of structures in code; `restrict` | 2026-11-25 | `m4.5e1e2-arrays-of-structures` (not merged at the session's end) | 0064, for the items built (0012, 0037, 0043, 0059, 0060, 0063 amended) | Parts A and B of six: leaf paths and the traps closed; automatic local arrays of structures in code; question 304's rejection as the compilers measure it; `restrict` found unsound on `main` by audit: every form found but the last is rejected, one is recorded open and unsound (item 19, question 326 for the owner); S48 in full (79 fixtures); closed at split point 1 under the 12-hour rule, Parts C–F to the continuation, which was planned afterwards (`.claude/plans/m4-5e1e2b-arrays-of-structures.md`; the owner: reject `restrict`) |
| M4.5e1e1 Arrays of scalars in structures and static storage | 2026-11-25 | `m4.5e1e1-arrays-of-scalars`, PR #37 `76fc7b1` | 0063 (0012, 0024, 0028, 0041, 0043, 0044, 0059, 0060, 0061, 0062 amended) | global and `static` arrays, array members, array typedefs and `sizeof`, C array literals, structure copies and by-value passing up to 7 array elements; a compound-literal sequencing hole open since M4.5c2a closed; questions 301–309, no cut; the full check run by the owner after the session (green) |
| M4.5e1d Pure functions and the exact sum | 2026-11-24/25 | `m4.5e1d-pure-functions`, `68384d1` (fast-forward) | 0062 (0006, 0010, 0011, 0012, 0013, 0024, 0025, 0037, 0041, 0042, 0044, 0061 amended) | a `pure` function that is called or has a contract as a Viper function with its definition check; self-recursion with `decreases`; applications in checks, contracts, calls and loop invariants; the exact sum verifies; testing moved to the x86-64 box; Silicon's prover cap; questions 273–286, no cut |
| M4.5e1c Quantifiers | 2026-11-23/24 | `m4.5e1c-quantifiers` | 0061 (0006, 0011, 0028, 0029, 0037, 0038, 0041, 0059, 0060 amended) | `cerastes_forall` with an inlined `pure` body in contracts, loop invariants and checks; `f__wf` variant M; the fill loop, max, the carrays port, the tutorial chapter; S45 (r) for e1f; Part D cut to M4.5e2 (question 260); questions 253–263 (256–263 built overnight, for review) |
| M4.5e1b Ranges in contracts | 2026-11-11/12 | `m4.5e1b-ranges-in-contracts` | 0060 (0011, 0028, 0029, 0037, 0038, 0039, 0040, 0042, 0059 amended) | `owns_range`/`reads_range` in contracts, element reads in contracts, calls and returns over ranges, loops over parameters' ranges, markers over ranges, `owning(n)` on a parameter, `restrict` with a range, array parameters (two new tags), the carrays port; questions 238–246 |
| M4.5e1a Arrays inside one function | 2026-11-11 | `m4.5e1a-arrays-in-functions` | 0059 (0011, 0012, 0024, 0028, 0032, 0038, 0039, 0042, 0043, 0054 amended) | local arrays as blocks, `a[i]`, `&a[i]`, `p[i]`, the decay, initializers with C's zero fill, `out-of-bounds`, the marked range rows in the driver, loops carrying arrays, sequencing, `sizeof(a)`, `uninit` on arrays; #175, #1162, #138 as errors; array designators rejected (234); the `offset_of == 0` backstops (235) |
| M4.5d2b2d `not_invalidating`, `--strict-owner`, marked fields | 2026-11-10 | `m4.5d2b2d-invalidation-profile` | 0058 (0029, 0042, 0052, 0054, 0055 amended) | `cerastes::not_invalidating` checked at the definition (taken implies returned; `p->q == old(p->q)` spliced, a bodiless borrow's tie implied); `--strict-owner` (P4417R0's p4 and p6); `ref_to_uninit` on fields (marked closures keep flags only where tied) and on pointers to structures with owning fields (closing nothing); N1; two older exit 3s fixed (0054's kept row, the return rows' order), a third to M4.8 |
| M4.5d2b2c Loop limits, long-running tests | 2026-11-10 | `m4.5d2b2c-loop-limits` | 0056, 0057 (0016 amended) | six of d2b2b's loop false alarms lifted (a site the loop cannot fill keeps its flags, the value set of a lone owner, a leaf's ghost through an alias, `main`'s global leaf under an entry snapshot, a site's cells as places, chains at any depth), the escape scan, two exit 3s fixed; five pins kept under the written-invariant rule; the long-running tier (`tests/long/`, `CERASTES_LONG=1`); question 196's two programs past 1800 s, to M4.8 |
| M4.5d2b2b Owning fields | 2026-11-09/10 | `m4.5d2b2b-owning-fields` | 0055 | `owning` on members: the closure of every atom over owning fields (acyclic, any depth), the value rule at stores, named leaves (struct locals, globals, `static` locals, by-value copies) as owners in memory, copies, loops; P4417R0's `[[owner]]` mapped; the session tools `regen_vpr.py` and `vprdiff.py`; seven loop limits pinned for d2b2c |
| M4.5d2b2a Owners in memory | 2026-11-09 | `m4.5d2b2a-owners-in-memory` | 0054 | block sites through loads and on globals; owning and marked globals, `static` locals and address-taken locals (the deep atom; static owners exempt at `main`'s end); written `owns_block` invariants; loop carriers by current state lifting d2b1's four false alarms; the static struct leaf cover; d2b2 split (owning fields and P4418R0 to d2b2b) |
| S8 CI toolchain profiles | 2026-11-06 | `s8b-ci-profiles`, PR #33 | 0053 (0001, 0016, 0031 amended) | CI asserts declared majors and records exact builds; toolchain profiles (`scripts/ci_toolchains.toml`), a matrix with a `profiles` job, cadences `every`/`nightly`/`dispatch`, exclusions; the guard as rules and a schema; GCC builds of cerastes and EDG; a builder evaluation-order bug found by GCC fixed |
| M4.5d2b1 Partnerless results, owning locals | 2026-11-05 | `m4.5d2b1-results-locals` | 0052 | `ensures` atoms with no partner (covered by implicit atoms or given an output amount; bodiless contracts fresh results only), owning automatic locals (leaks at every exit and reassignment, loops), marked locals and P4222R3's strict rules, block-site guards over memory, `cerastes_owns_vlibc_block`, two d2a holes closed; written `owns_block` invariants cut to d2b2 |
| S7 Code style | 2026-11-05 | `s7-code-style` | 0051 (0001 amended) | cerastes's tool code in the owner's Boost style: the pinned clang-format 23.1.3 (`format.sh`, a `check.sh` step, fail-closed guards), then brace initialization, `U` and one declarator per declaration; proved by `object_identity.py` (objects and IR at every commit, macOS and Linux; tokens) and by `.vpr`/`.map` identical over the suite and the VIR self-test; the docs lockfile fixed |
| M4.5d2v vlibc's allocator | 2026-11-04/05 | `m4.5d2v-allocator` | 0050 (0047 amended) | the M4.5d2a re-audit's B1–S3; vlibc's allocator (`vlibc_malloc` and six more, a C23 core over trusted glue, sanitized and threaded tests); blocks know their allocator (the token's value); the pairing check; contract-less library routines; vlibc allocations rejected in C++; two older exit-3 holes fixed; vlibc and vlibm in the owner's Boost style |
| S6 Tutorial and developer guide | 2026-11-04 | `s6-tutorial` | 0049 | a VerCors-style tutorial (seven chapters, 20 verified programs and 24 failing variants, both modes) and a developer guide (eight pages) as sections of the one site; the overview rewritten; the website's landing page; a chapter per concept from now on (questions 131–133) |
| M4.5d2a The heap | 2026-11-03/04 | `m4.5d2a-heap` | 0047 | vlibc's `malloc`, `calloc`, `free` (trusted, reserved identifiers, shapes not names); typed views at `void*` → `T*` (one object, `sizeof(T)`); heap blocks with the free token; `invalid-free`; leaks by `forperm` (after `l_end`, at back edges; `main` included); `owns_block`; `owning`/`ref_to_uninit` on functions; sequencing over block sites; loops over blocks held through locals; d2 split (d2v allocator, d2b) |
| M4.5d1 vlibc in cerastes | 2026-11-03 | `m4.5d1-vlibc` | 0046 | `third_party/vlibc` pinned and guarded; vlibc's shim first in verify mode; library files by path; trust from vlibc's tags, "does not return" from vlibc, reserved names, attributes by position; three routes redirecting trusted calls closed (older than vlibc); `trusted_libc_reason` gone; d2's dependency map |
| M4.5c2b Places through a heap read | 2026-11-03 | `m4.5c2b-heap-read-places`, PR #26 | 0045 | contract and invariant places through loads (`**pp`, `*gp`, `p->q->x`, `*s.q`, `*r.q`) with the entry-state rule, the post-state reading, amounts that follow objects, bodiless ties, heap-reading guards, `eb`/`lb` loop places, written atoms through loads and on struct places, `restrict` over load roots; `live(r.q)` to M4.5d2 |
| M4.5c2a Struct values and struct storage | 2026-11-02/03 | `m4.5c2a-struct-values`, PR #25 | 0044 | by-value struct parameters and results as tuples of leaves, `f().x`, C++ temporaries, compound literals (C objects, C++ values), struct globals and `static` struct locals, member measures, `restrict` beside by-value structs; invariant reads through a loaded pointer pinned; M4.5c2 split, heap-read places and written struct atoms to M4.5c2b |
| M4.5c1 Struct objects | 2026-11-02 | `m4.5c1-struct-objects`, PR #24 `8f45843` | 0043 | C structures with member blocks, struct locals as blocks, `.`/`->`, pointers to members, initializers, copies, `struct S *` objects with `WF_S`, contract atoms on struct places with overlap per leaf cell, markers per leaf; `restrict` closed beside loaded pointers (a hole since 0037); M4.5c split, owning fields and P4418R0 to M4.5d2 |
| M4.5b2b Initialization through pointers | 2026-11-02 | `m4.5b2b-init-markers` | 0042 | P4222's markers (`uninit` on locals, `ref_to_uninit`/`must_init` on pointer parameters), every call flag row `uninitialized`, `--strict-init` with the `// verify-options:` header, the loop row on every loop place (question 89, fixing 0038's nested-loop exit 3); M4.5b2 complete |
| M4.5b2a Globals and `static` locals | 2026-10-30 | `m4.5b2a-globals`, PR #22 `38877b4` | 0041 | mutable globals and `static` locals as `unique` blocks, `program_start` for `main` with initial values by linkage, frames through `owns(g)`/`reads(g)`, implicit atoms for `static` locals; M4.5b2 split, the markers to M4.5b2b |
| M4.5b1c3 Pointers to pointers, owning, `*result`, written atoms | 2026-10-30 | `m4.5b1c3-pointers-to-pointers` | 0040 | `T**` at any depth and pointer cells, `[[cerastes::owning]]` on parameters, `*result` as a value, written `owns`/`reads`/`live` in loop invariants (question 68's false alarms gone); conversions and contract comparisons across `const` rejected (a hole since 0037 closed); M4.5b1 complete |
| M4.5b1c2 Sequencing and placement | 2026-10-29 | `m4.5b1c2-sequencing` | 0039 | writes to cells inside expressions, sequencing on objects (`unsequenced`; same-object shapes rejected like the compilers), calls beside accesses, `return &local;` rejected (R14), `c ? owns : reads` path-precise and partners by path, function measures over memory |
| M4.5b1c1 Loops and jumps | 2026-10-29 | `m4.5b1c1-loops` | 0038 | loops over memory with automatic permission invariants ("every place held"), invariants and loop measures over memory, scope exits at jumps; written atoms in invariants cut to b1c3, function measures over memory to b1c2; the `address_of_local.c` port |
| M4.5b1b Pointer parameters and contracts | 2026-10-28/29 | `m4.5b1b-pointer-params` | 0037 | pointer parameters and results, `&param`; `owns`/`reads`/`live`/`old` in both spellings with ghost amounts; framing per path; `permission` at calls and returns; `pointer-comparison`; `restrict` on owned C parameters |
| M4.5b1a The model, address-taken locals | 2026-10-28 | `m4.5b1a-pointers` | 0032–0036 | the `Block` domain and its four axioms; address-taken locals as blocks, `&`, `*`, NULL, `==`, liveness and scope exits inside one function; `null-dereference`, `permission`, `lifetime`; C's incompatible pointer types as errors |
| S5 Linux CI | 2026-10-28 | `s5-linux-ci` | 0031 | `check-linux` on `ubuntu-26.04` in both tiers; Linux bootstrap; glibc `assert`; the same EDG language on both platforms; eight macOS-only tests tagged |
| M4.5a Memory-model design, `\|`/`^` masks | 2026-10-27 | `m4.5a-memory-design` | 0027–0030 | the C memory model designed and audited (E2, four axioms, member blocks, liveness), ownership annotations, vlibc; `\|`/`^` constant masks decided; S5 Linux CI next |
| M4.4d Exact sets, constant masks | 2026-10-27 | `m4.4d-exact-sets` | 0026 | preconditions and comma values get exact sets, with today's as the fallback; one `requires` per argument accepted; constant masks as remainders, the `bit_mask.c [c23]` hang gone; hooks `force_base_sets`, `drop_exact_set` |
| M4.4c Writes outside the chain, `void` `?:`, `-Wall` shapes | 2026-10-26 | `m4.4c-writes-void-warnings` | 0025 | finding A fixed (a flagged read is an access); writes and snapshots leave the chain; a `void` `?:` statement is an `if`; warnings in `verified`/`error` tests; the static-assertion cross-check in bodies; 13 `-Wall` shape rules; M4.4e planned |
| M4.4b2 Values the front end computes | 2026-10-26 | `m4.4b2-front-end-values`, `8bff6ba` | 0024 | static assertions checked as written (file scope through source sequence lists, now on); wrapped character literals are `conversion` errors; types computed from a constant rejected in `sizeof`/`typeof`/typedefs until M4.5e |
| M4.4b1 Bitwise operators | 2026-10-23/24 | `m4.4b1-bitwise`, PR #9 `effc63f` | 0023 | `& \| ^ ~` and `&= \|= ^=` exact (prelude functions per width with proved range postconditions); seven bitwise `-Wall` shapes rejected; multi-character literals refused; item 5's truth values one verdict in both modes |
| M4.4a No wrapping | 2026-10-23 | `m4.4a-no-wrapping`, PR #8 `00f60d2` | 0022 | unsigned arithmetic and conversions checked (`overflow`, `conversion`, `shift`), `c_wrap` gone; lowering's internal errors exit 3; enumeration `==`/`!=` with possibly negative operands rejected |
| M4.3b Calls in expressions | 2026-10-23 | `m4.3b-calls`, PR #7 `58d208c` | 0021 | calls in guarded operands and loop conditions; the dependency-chain rule (`unsequenced_calls`); explicit termination checks; `self_assignment` |
| M4.3a Side effects in expressions | 2026-10-22 | `m4.3a-side-effects`, PR #6 `d694606` | 0020 | assignments, `++`/`--` and commas as values; C's sequencing rule (`unsequenced_modification`); the first `-Wall` shapes |
| M4.2c Locals without an initializer | 2026-10-22 | `m4.2c-uninitialized-locals`, PR #5 `1c1cc29` | 0019 | category `uninitialized` by a ghost flag; jumps past such declarations; EDG #2656 fixed on fork branch `0022` (pin `f0ed5525af`); `-Wswitch`'s rules |
| M4.2b2 Enumerations | 2026-10-22 | `m4.2b2-enumerations`, PR #4 `4622259` | 0018 | enumeration types with value ranges, every conversion into one checked |
| M4.2b1 Named constants and case values | 2026-10-21 | `m4.2b1-named-constants`, PR #3 `ae2d2a4` | 0017 | `const`/`constexpr` globals and case values checked in each method's prologue |
| S3 Mutation triage | 2026-10-21 | `mutation-triage`, PR #2 `915e372` | — | 17 tests strengthened, 33 twins, 436 reviewed equivalents |
| S2 CI | 2026-10-21 | `ci`, PR #1 `e1f2860` | 0016 | `check.sh` on GitHub's `xcode-27` runner, required on `main` |
| S1 EDG upstream merge | 2026-10-21 | `edg-upstream-merge` | — (0001) | fork `cerastes` merged upstream `main`; 0020's Linux failure was stale box binaries |
| M4.2a Jumps and ends | 2026-10-21 | `m4.2a-goto-noreturn-assert` | 0015 | outward-and-forward `goto`, `noreturn` (category), trusted `abort`/`exit`/`_Exit`, `assert` as `check` |
| M4.1 Control flow | 2026-10-20 | `m4.1-control-flow`, `29a3dd3` | 0014 | `break`, `continue`, `do`, `switch`; the plan re-sequenced (new M4) |
| M3 close-out | 2026-10-20 | `worktree-m3-closeout`, `bfeda03` | — | M3 acceptance, mutation run |
| M2 re-look and M3 Scalar encoder | 2026-10-16/19 | — | 0010–0013 | VIR, emitter, driver, scalar encoding, termination |
| EDG bugs 0003–0007 | 2026-10-15 | fork branches | — | fixed, branches for the owner's PRs |
| M2 Annotation layer | 2026-10-14/15 | — | 0005–0009 | `[[cerastes::…]]` registration in the EDG fork, `<cerastes.h>`, the fork pin |
| M1.5 Documentation site | 2026-10-14 | — | 0004 | Antora docs at cerastes.dev/cerastes/doc/ |
| M1 IL inventory · Gate G1 | 2026-10-13 | — | 0002, 0003 | G1 PASS; in-process back end |
| M0 Bootstrap | 2026-10-13 | — | 0001 | toolchain pins, harness, `check.sh` |
