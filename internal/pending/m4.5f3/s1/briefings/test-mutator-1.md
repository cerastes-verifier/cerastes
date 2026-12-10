# test-mutator, M4.5f3 session 1: Step 0 (the Flips' lists, Part A's tests pre-registered), Commit R's test lines

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent), then the plan
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §1 (scope, "Not built", **the Flips F1 to F4**), §2 (record
0074's rule text: items 1 to 7, 10, 11, 19, 20 closely), §3 (Part A's test list and proofs), §8; `tests/README.md`
(the `expect:` grammar and categories); `internal/pending/m4.5f3/planning/backend.md` §3 (the M4.5f3 mentions and the
pins); `internal/pending/m4.5f3/planning/spike-seq.md` and `syntax.md` (the sequence surface: `cerastes_seq(T)`,
`cerastes_seq_empty(T)`, `_of`, `_len`, `_at`, `_concat`, `_take`, `_drop`; the draft header is
`internal/pending/m4.5f3/planning/spikes/syntax/cand_b.h`).

**Your files:** `tests/` (viper-smoke included), the doc examples under `doc/modules/ROOT/examples/`, the harness
(`scripts/run_tests.py`, `scripts/test_run_tests.py`) and its tables, `scripts/viper_mutate.py`; scratch under
`build/m4.5f3/s1/test-mutator/`. **Machine share: 5 verifier runs.** Role name for report and state files:
`test-mutator`.

## 1. The Flips' lists, computed by rule (now; read-only)

For each Flip, write the rule you used (a grep, a script, a query over a regeneration) and the list it gives, and
compare it with the plan's list. **A file the rule finds that the plan's list does not name is a STOP** (report it at
once; change nothing).
- **F1** (Commit R): every line under `src/`, `scripts/`, `doc/`, `tests/` that names M4.5f3 (50 at `fff1fa2f`:
  `backend.md` §3 says 26 in `src/`, 5 in `doc/`, 19 test comments; check the count) and `internal/notes/m8.md`.
- **F2** (Part M, session 4; list it now): every function or loop whose `decreases` is an instance measure (its
  Viper `decreases` line names a `P_…(…)` predicate instance, a method's or a `while`'s): the tests whose `.map`
  gains one row (their `.vpr` unchanged), and the lint's committed maps under `scripts/testdata/` that hold such a
  line. Use the base regeneration `build/m4.5f3/s1/base/vpr/` once the edg-backend reports it; the source grep first.
- **F3** (Commit 2, session 2; list it now): tests whose loop invariant holds two instances of one user predicate
  that may both be null: the plan names `tests/memory/negative/pred_loop_pair_two_nulls.c` (retired then) and
  `pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_pair_back_edge.c`,
  `pred_loop_back_edge_two_chunks_dropped.c` (their Viper changes, outcomes kept); `doc/modules/ROOT/pages/memory.adoc`
  lines 2720 to 2722 follow.
- **F4** (Commit 4): none expected (the pin move changes no Viper); say if your rule finds any test that depends on
  EDG's handling of a `[[…]];` at file scope or of an unknown attribute's argument.
Report as `test-mutator-report-1.md`.

## 2. Part A's tests, pre-registered (now; a list, not files)

About 60 files: `tests/annotations/seq_*.c` (must-verify) and twins and pins in `tests/annotations/negative/`. For each:
the file name, what it shows, the record item it tests, and its `expect:` line(s) (a must-fail names one error at one
line for one cause; a pin names its tag and line). The plan's §3 list: each operation (`_empty`, `_of`, `_len`,
`_at`, `_concat`, `_take`, `_drop`, `==`, `!=`, `?:`) with a twin failing its row at its line (item 5's rows:
`out-of-bounds`); mistyped operands (item 2: refused, tag `sequence`); the length in each position of item 6 (a
comparison operand and a measure exact; arithmetic, a `return`, an argument, a conversion, an initializer each with a
`conversion` row, with a twin whose bound the program does not state); item 4's element range (a `_of` element out of
`T`'s range: `conversion`; a sequence parameter's range used; a result's range proved); `seq_sum`, `seq_reverse` and a
function from a range to a sequence (`pure`, recursive, `decreases(cerastes_seq_len(s))`) with a twin each; a sequence
of `char`; a sequence in each refused place of §1 that Part A owns (a member, a global, an ordinary local, parameter
or result of an ordinary function, behind a pointer or a cast, in code: `spec_call_in_code` or `sequence`; a sequence
of a non-integer element type; sets): one pin each, home M8; a harness self-test case that compiles the header with
`-Wpedantic` (`scripts/test_run_tests.py`). Both C23 and C++20 modes as the harness runs them. Write the list to
`build/m4.5f3/s1/test-mutator/part-a-tests.md` and report it as part of report 1. **The files are written after the
orchestrator files record 0074** (a probe may still change a macro's shape); then they are run, once each, on a build
the orchestrator names.

## 3. Commit R, your lines (after the orchestrator says the baseline is in)

`build/m4.5f3/s1/briefings/commit-r-homes.md`: the table and the rules (no line added or removed, no `expect:` line
touched). Yours: the 19 test comment lines and `doc/modules/ROOT/examples/annotations/predicate_in_range_rejected.c`
line 3. Report the diff (`git diff --stat` and the lines) when done.

## 4. S60's fixtures (when the second il-analyst reports them)

`build/m4.5f3/s1/s60/` holds `.vpr` fixtures with header comments; you commit them as
`tests/viper-smoke/memory/s60_*.vpr` with their twins, in the viper-smoke format (see the existing files there), and
run them once through `run_tests.py` when the orchestrator gives you the runner.
