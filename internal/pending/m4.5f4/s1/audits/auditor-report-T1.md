# Audit T, round 1 (M4.5f4 session 1, Part T, snapshot 04dd0953 over 61b20ca2)

**Verdict: no blocking finding.** All five checks hold; there is one should-fix in the test files (a displaced gate decorator), one should-fix-or-record (a must-fail with two expected errors), and six nits.

Nothing was edited or committed, the advisor was not called, and no process of mine is running. `git status --short` in the audit worktree is empty after my runs. My outputs are in `/tmp/claude-1000/audit-T1` (outside both worktrees; safe to delete).

## What I reproduced and what I did not

**Reproduced:**
- The six C tests on the frozen driver, in c23 and c++20.
- All 24 `s58_*.vpr` fixtures with the harness's command line as keyed.
- Ten greedy runs: the five option-dependent fixtures and the kept c23 Viper of the five new C tests.
- The driver self-test on the frozen binary (203 checks passed).
- The two new Python test classes from the snapshot (7 and 3 tests, OK).
- The counts in the S58 (e)(ii) evidence files.
- The spike's selection against the committed key over the Part T regeneration in `build/m4.5f4/s1/t/vpr`.
- Two soundness probes of my own (one Viper file with seven methods under both modes, one C file on the frozen driver).

**Not reproduced or not determined:**
- The 408-file double run itself (about 65 minutes); I checked its outputs only.
- `run_tests.py`'s own verdict on the fixtures. I did not run it because it writes under `build/`; I compared Silicon's error count and positions with the `expect:` lines by script, not the `assert:assertion.false` ids.
- Silicon's `summarise`/`lookupComplete` and the constrainable consume (wildcards): read in outline only.
- Silicon's function recorder under a retry in the complete mode (the getters `pf_`): not read.
- `test-mutator-report-2.md`: not read.

## Check 1: the three command lines agree — HOLDS

| Starter | Command line | Key |
|---|---|---|
| Driver | `src/driver/silicon.cpp:75-94` (`silicon_arguments`, pushes the option at line 90; used at 176-177) | `vpr_declares_predicate`, `silicon.cpp:56-73`, on the emitted text in memory |
| Harness | `scripts/run_tests.py:2520-2526` (`silicon_command`) | `vpr_declares_predicate`, `run_tests.py:2506-2512`, through `silicon_exhale_args` (2515-2517); constants at 2502-2503 |
| Mutation tool | `scripts/viper_mutate.py:400-402` (`run_silicon`) | the harness's `rt.silicon_exhale_args(path)` |

- All three pass the single argument `--exhaleMode=2`, right after `--numberOfParallelVerifiers <n>` and before the path.
- The only caller of the driver's `run_silicon` is `src/driver/pipeline.cpp:48`.
- A grep of `scripts/` and `src/` finds no fourth Silicon starter; the other hits are old scripts under `internal/pending/`.
- Frozen `cerastes --selftest`: "203 checks passed", exit 0. `SiliconExhaleModeTests`: 7 tests OK. `ExhaleModeTests`: 3 tests OK.

## Check 2: positive identification, errs toward today's line — HOLDS, with one wording exception

**Emitted Viper cannot miss it and cannot get it wrongly.**
- The encoder writes a predicate only at `src/viper/emit.cpp:488` and `:493`, both `p.line(0, "predicate " + ...)`, so always at column 0.
- A grep of the emitter sources finds no block comment being written.
- Not determined: whether `d.head_comment` (emit.cpp:493) can contain a newline. Reading where it is set would settle it.

**Files with a predicate that would miss the option (hand-written Viper only):**
- an indented declaration;
- `predicate` followed by a tab or a newline;
- a declaration after another token on the same line (for example after `*/`);
- a predicate that comes in through `import` or a `define` macro;
- an unreadable file (`OSError` returns False).

What follows from a miss is today's greedy run, so only the old two-chunk `internal` report: fail closed. No tracked `.vpr` under `tests`, `scripts/testdata` or `doc` has any of these shapes (grep: no indented predicate, no `import`, no `/*`).

**Files with no predicate that would get the option:**
- A hand-written file with a block comment in which a line starts at column 0 with `predicate `. The header's "a file with no predicate never gets the option" is not literally true for that shape. The consequence is a sound mode on a file that did not need it; only "byte for byte" breaks. No such file exists and no test covers it (nit N1).
- A bare `\r` line end: Python's text mode treats it as a line start, while the driver and the spike's `grep` split on `\n` only. No tracked file under `tests/viper-smoke` or `scripts/testdata` contains a CR (nit N2).

## Check 3: S58 (e)'s evidence supports item 13 as built — HOLDS

**Counts as the analyst's report states them:**
- `e2-set.txt`: 408 lines. `e2-set-skipped.txt`: 224.
- `e2-spike.out` and `e2-plain.out` both end "948 passed, 0 failed, 0 skipped, native-ok runs: clang 134, GCC 134"; their sorted PASS lines are identical.
- Times: real 29m10 against 36m08, user 388m58 against 386m16, a ratio of 1.007.
- `e2-spike-wrap.log`: 674 `predicate` starts and 2 `plain`; it is byte-identical to `spike-e/wrap.log`.
- The 2 plain starts are driver runs of `program.vpr`. They fit `tests/memory/pred_unread_predicate.c`, the one C file in the set whose emitted Viper has no predicate (two modes).

**The committed key selects the same files as the spike.**
- The wrapper's test is `grep -q '^predicate '` on the last argument, the same line test as the committed key for `\n`-separated files.
- In the Part T regeneration (8854 kept `.vpr` from 4602 sources), 534 files from 267 sources declare a predicate by the committed key. All 267 are in `e2-set.txt`. No `tests/long` test emits one.
- Of the 85 tracked `.vpr` with a predicate line at 61b20ca2, 64 are in the set. Of the other 21, the ten I printed are `scripts/testdata/predicates/*` and one `internal/pending` file, which the harness does not run. I did not print the remaining eleven.

**Gap (nit N6):** (e)(ii) covered harness runs only. The mutation tools' runs now also use the option, so a mutant that greedy mode killed only by its incompleteness may now survive. That is test strength, not soundness. Not determined whether `test-mutator-report-2.md` covers it.

## Check 4: soundness of `--exhaleMode=2` — HOLDS within what I read

**What I read in the pinned Silicon (`third_party/silicon`, 6b540aa4):**
- `Config.scala:557-586`
- `rules/ExecutionFlowController.scala:104-157`
- `rules/ChunkSupporter.scala:101-146` and `222-236`
- `rules/MoreCompleteExhaleSupporter.scala:280-427` in full, the rest by grep
- `rules/Evaluator.scala:427-470`
- `rules/HeapSupporter.scala:223-262`, and `323-360` (the quantified branch of `evalCurrentPerm` only)
- `verifier/DefaultMainVerifier.scala:357-368` and `444`, by grep

**Why the option cannot hide a real error, as far as that reading goes:**
- Under mode 2 the initial state is greedy (`DefaultMainVerifier.scala:363`, `444`), so every first attempt is the same as today.
- Only the retry after a fatal first attempt runs in the complete mode (`ExecutionFlowController.scala:134-151`), and the flag is restored after the action (line 153). Greedy mode makes the same retry, greedily.
- The complete consume takes `ite(args equal, min(chunk perm, needed), none)` from each chunk and asserts that nothing is still needed. That is sound.
- `forperm` guards each chunk with `IsPositive(ch.perm)`, so residual conditional chunks cannot wrongly satisfy or fail a leak row.
- `exhaleModeQP` does not depend on `--exhaleMode`; its default is the same before and after.

**Probe 1** (`/tmp/claude-1000/audit-T1/probe/p1.vpr`): two instances held, `p == a || p == b`.

| Method | What must fail | Mode 2 |
|---|---|---|
| m1 | `perm(P(a)) + perm(P(b)) >= 2` after one exhale of `P(p)` | fails at line 7 |
| m2 | a second exhale of `P(p)` | fails at line 13 |
| m3 | `forperm x [P(x)] :: x == a` after the exhale | fails at line 19 |
| m4 | `assert false` after both instances are exhaled | fails at line 27; the `forperm ... :: false` before it verifies |
| m5 | the frame of `a.f` across unfold, write, fold through `p` | fails at line 36 |
| m6 | exhale of `P(p)` with `p` unconstrained | fails at line 41 |
| m7 | unfold of `P(a)` after unfolding `P(p)` | fails at line 47 |

Mode 2 reports exactly these seven. Greedy reports seven errors too, but all at the first exhale or unfold of `p`.

**Probe 2** (`/tmp/claude-1000/audit-T1/probe/c1.c`, frozen driver, c23):
- `f1` calls `nodes_pass(p)` with `p == a || p == b`: no error.
- `f2` calls `nodes_drop(p)` twice: `permission` at the second call (line 34), exit 1.
- The only other report is the expected `leak` in `nodes_drop` itself.

**Error mapping.** The diff touches only `silicon.cpp`, `silicon.h` and `selftest.cpp` in `src/driver`; the output parser and the report code are unchanged. In the `s58_e_*` runs the user's row is the same `[0]` line at the same position in both modes; mode 2 only drops the second, internal, error. Exit status was 1 for every user error and 0 for every verified run.

**No emitted Viper changes.** The diff has no change in `src/backend`, `src/vir` or the emitter; the one line changed in `src/viper/selftest_cases52.inc` is a comment. `build/m4.5f4/s1/t/vprdiff.log` ends "0 allowed, 0 unexpected" (I read its last line only). No inhale, assume or axiom is added to emitted Viper.

**Not determined:**
- `summarise`/`lookupComplete` and the constrainable consume. One kept file has no `wildcard`, so that path is probably not reached.
- The non-quantified branch of `evalCurrentPerm`: not read; probe m1 and the held rows exercised it.
- The function recorder under a complete-mode retry (getters). Reading `MoreCompleteExhaleSupporter.scala:67-222` and running a getter must-fail under both modes would settle it; the only evidence today is the unchanged 408-file set.
- The TODO at `ExecutionFlowController.scala:110-114` (an action that branches, first branch succeeds, second fails) is not new with this option.

## Check 5: the tests — HOLDS, with findings F1 and F2

**The six C tests on the frozen driver, c23 and c++20 (12 runs), all as their `expect:` lines say:**

| Test | Result |
|---|---|
| `tests/memory/pred_two_chunks_alias.c` | verified |
| `tests/memory/pred_two_chunks_disjunct.c` | verified |
| `tests/memory/negative/pred_two_chunks_call_held.c` | one `permission` at line 34 |
| `tests/memory/negative/pred_two_chunks_loop_entry.c` | one `permission` at line 28 |
| `tests/memory/negative/pred_two_chunks_fold_nested.c` | `lifetime` at line 32 and `permission` at line 34 |
| `tests/memory/negative/pred_loop_back_edge_two_chunks_dropped.c` | one `permission` at line 75 |

No run reported `internal`; every failing run exited 1.

**The aliasing path.** In the three must-fails `p` is unconstrained, so the paths `p == a`, `p == b` and `p == NULL` exist; the runs show no further error on them.

**The same kept c23 Viper under greedy Silicon:**

| Test | Greedy |
|---|---|
| alias | verified |
| disjunct | 1 internal error (loop invariant on entry) |
| call_held | 2 errors (the user's row plus the callee's precondition) |
| loop_entry | 2 errors (the user's row plus the invariant on entry) |
| fold_nested | 3 errors (the two user rows plus `Folding ... might fail`) |

So four of the five new tests fail if the driver drops the option.

**The S58 fixtures.** All 24 files under `tests/viper-smoke/memory/s58_*.vpr`, run with the harness's line as keyed, match their `expect:` lines in outcome, error count and positions (for example `s58_c_feasible_a_fail` 19 errors, `s58_c_leaf_in_site_fail` at 350 and 362). Under greedy, `s58_d_alias` and `s58_e_ternary` give 1 internal error each, and `s58_e_call_held`, `s58_e_fold_nested` and `s58_e_loop_entry` give 2 each, as the analyst's table says.

## Findings

**Blocking:** none.

**Should fix**

- **F1. The Silicon gate now sits on the wrong class** (`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-T/scripts/test_viper_mutate.py:373-374` and `:420`).
  - The new `ExhaleModeTests` was inserted between `@silicon_gate(TOOLS, e2e_required())` and `class SiliconTests`. At 61b20ca2 the decorator was on `SiliconTests` (lines 373-374 there).
  - `ExhaleModeTests` uses a fake `java` and needs no tool, yet it is now skipped when the tools are missing, so the new cases can pass vacuously there.
  - `SiliconTests`, which runs real Silicon, has lost its gate: without the tools it runs ungated instead of skipping, and `CERASTES_REQUIRE_E2E=1` no longer produces its message for that class.
  - Fix: move the decorator back above `class SiliconTests` and leave `ExhaleModeTests` undecorated.
  - It fails closed.

- **F2. `pred_two_chunks_fold_nested.c` expects two errors, not the intended row alone** (`tests/memory/negative/pred_two_chunks_fold_nested.c:1-2`).
  - It expects `lifetime @ L32` at the store `m->next = p` as well as `permission @ L34`.
  - Its header documents this, both are user rows, and the test still fails if the option is dropped (3 errors under greedy).
  - But it does not meet the briefing's criterion that the intended row is the only error.
  - Either reshape it so the nested held row is the only report, or record the exception where the test list is kept. I did not determine whether a contract can make `p` live without holding its instance.

**Nits**

- **N1.** A block-comment line starting `predicate ` gives a file with no predicate the option (`scripts/run_tests.py:2506-2512`, `src/driver/silicon.cpp:56-73`). Either word the comments as "a line that starts with `predicate `" or add the case to the twins at `scripts/test_run_tests.py` (`test_only_a_line_that_starts_with_predicate_and_a_space_counts`) as known.
- **N2.** The Python key splits lines on a bare `\r`; the C++ key does not. Opening the file with `newline="\n"` would make them equal.
- **N3.** The driver's key and the Python key are two implementations with no test feeding both the same texts. `test_one_definition_serves_the_harness_and_the_mutation_tool` ties only the harness to the mutation tool; the driver's cases are at `src/driver/selftest.cpp:298-328`.
- **N4.** `tests/memory/pred_two_chunks_alias.c` verifies under greedy too, as its header says, so it pins nothing of Part T. Yet `call_held` and `fold_nested` name it as their twin. `pred_two_chunks_disjunct.c` is the positive that depends on the option.
- **N5.** Record 0070's amendment says "an unfold through a pointer of unknown alias verifies" (`internal/decisions/0070-recursive-predicates.md`, the "Lifted by record 0071 item 13" sentence). The only test of that is the hand-written `tests/viper-smoke/memory/s58_d_alias.vpr`; no C test unfolds through such a pointer. My C probe covered a call, not an unfold.
- **N6.** The mutation tools' runs were not part of (e)(ii); see check 3.
