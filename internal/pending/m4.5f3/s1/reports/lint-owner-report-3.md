# lint-owner report 3 (M4.5f3 session 1, Part A: A3's real Viper, the AL fixes S1 to S3)

2026-12-10 ~20:50 UTC. Marks: [R] read or produced this session, [I] inferred. Nothing committed. No process of mine left running (ps checked).

## Outcome

The lint holds on A3's real output: every emitted sequence shape is accepted; the only problems are the MANIFEST's six missing files. Audit AL's three should-fix items are done (S1 membership, S2 `__wf` requires, S3 test evidence), with twins; the test files pass after the last change. No encoder mistake found. No rule needed to loosen for A3's text.

## 1. The lint over A3's real output [R]

| tree | command | result |
|---|---|---|
| `build/m4.5f3/s1/a/vpr` (10104 files; 130 hold the block) | `python3 scripts/lint_viper.py build/m4.5f3/s1/a/vpr` (twice: before the AL fixes, `lint-owner/a_vpr.out`, and after, `a_vpr2.out`) | 6 problems both times, all MANIFEST: `seq_of_out_of_range`, `seq_of_unsigned_negative`, `seq_of_variable_element` x (c++20, c23) "listed but not there (fewer files than the 10110 the run expects)". The orchestrator said these 6 are being corrected; every file that exists is clean. |
| `build/m4.5f3/s1/a/selftest/*.vpr` (4361 files; 28 hold the block) | `lint_viper.py build/m4.5f3/s1/a/selftest/*.vpr` (before: `a_selftest2.out`; after: `a_selftest3.out`) | clean, both times |
| `build/m4.5f3/s1/a/selftest` as a directory | | 1 problem: "`.vpr` files but no MANIFEST" (the self-test directory has none: pass its files as arguments, as the base's was linted; not a finding) |

The lint has no `-j` option (one process, one `java`; about 15 min for the 10104 files, 3 min for the self-test).

Open points of lint-owner #2, confirmed on the real text [R: grep over `a/vpr` and `a/selftest`, and the clean lint]:
- the `pf_`/`pg_` heads are one line (a wrapped head is refused by D1; none is refused); heads seen: `function N(N: Seq[Int]): Seq[Int]`, `function N(): Seq[Int]`, `function N(N: Ref, N: Int): Seq[Int]`, `function N(N: Seq[Int], N: Int): Int // cerastes:result lo hi`, and so on;
- a `pf_` `__wf` method's formals are the function's formals then `res` (`method N__wf(N: Seq[Int], N: Int, res: Seq[Int])`; a ghost `hv_e0_pre: Int` after `res` on an existing Ref/Int shape, unchanged);
- `sq_in(res, lo, hi)` and `sq_in(<formal>, lo, hi)` appear as whole clauses (261 `__wf` requires of that shape); every other `__wf` `requires` that mentions a sequence names an `hva_` ghost (scan `lint-owner/wfscan.py`: after dropping the `hva_` lines the only class left is the own-range line);
- nested applications (`hva_f(hva_g(x))`) lint clean;
- `sq_empty()` is the default of every guarded sequence application: `(sq_in(arg, lo, hi) ? pf_f(arg) : sq_empty())`, 52 in `tests/annotations`, never another default [R: grep].
Token corpus test `CERASTES_TOKEN_CORPUS=build/m4.5f3/s1/a/vpr:build/m4.5f3/s1/a/selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table`: OK (1 test, 78 s before the fixes, 69 s after).

Real-text mutation check that the rules read the real shapes [R: `lint-owner/dm/`]: on `seq_typeof_drop.c.c23.vpr` changing a range bound to 2147483646 at a `res` range line, a formal's range line, a fact (i) line and a callee `ensures` line gives one refusal each at the line; deleting fact (i) shifts the map and is refused by the map rule.

## 2. Audit AL's items

**S1 (membership `in`), done.** `seq_membership_problem(code)` (lint_viper.py, before `lint_vpr`), called for every code line of the bracket-gate loop (not an `elif` of it): the count of `in` words must equal the count of `let` plus `unfolding` words on the line. Per line, not per file: the property holds line by line on all 11296 files of `a/vpr` plus `tests/viper-smoke`, and on the 4361 self-test files (0 mismatching lines) [R: `lint-owner/inperline.py`]. The block is masked, so its `x in s` is not seen. Twins (`SequenceTests`): `test_a_membership_outside_the_block_is_refused_at_its_line` (a `pf_` body, requires, ensures; a method's requires and ensures; an assert; a `__wf` row; a loop invariant: the probes x06, a07 to a10, a22, a23, p06 as one-line mutants of the clean program; and a membership beside a bracket pair: both refusals at the line), `test_a_membership_beside_a_let_or_an_unfolding_is_refused_and_the_binders_alone_are_clean` (function-level: 8 clean lines, 7 refused lines, split `let`/`in`), `test_a_let_binder_stays_clean_end_to_end`. The 7 probes x06, a07-a10, a22, a23, p06 are each refused now at the line [R: run over `build/m4.5f3/s1/audit-al/probes`].

**S2 (`__wf` requires), done, with a scope note.** `lint_wf_sequence_ranges` now refuses every `requires` of a `__wf` method that applies no `hva_` ghost and mentions a `Seq[Int]` formal or a `sq_` identifier unless it is the whole clause `sq_in(<formal>, lo, hi)` of a `Seq[Int]` formal (the existing checks: standard range, equal to the function's own line). `hva_` lines stay `hva_fact_problem`'s (a stray conjunct beside a fact is refused there: twin). Checked against A3's real text first: no other such line exists (section 1). Probes x01, x03, d04 to d08, d12 to d14, d28 are refused now; d01 to d03, d05, d09 were refused before and still are; d11, d30, d33, d34, d40 stay clean [R]. d10 and d29 (`requires false`) stay clean: the known unpinned S9 admission, cited in the docstring (`internal/notes/s9.md:142`) and pinned by `test_listed_admission_an_integer_requires_false_of_a_definition_check` (fails when a rule closes it). The docstring now states the shape pin and the admission. Twins: `test_a_requires_of_a_definition_check_that_mentions_a_sequence_is_exactly_the_functions_range` (16 `pf_` cases, 3 ordinary-`m__1__wf` cases, 2 beside a fact), `..._own_range_lines_and_unrelated_requires_stay_clean` (the outer-parenthesised whole clause is the same assumption: `norm_viper` strips it, accepted), `..._an_ensures_of_a_definition_check_is_a_row_not_an_assumption`.

**S3 (test evidence), done.**
- The two S60 fixtures are required (`assertTrue(is_file)`, and a block must be found in each); only the `build/vpr` glob is optional. The comment above `SQ_PRELUDE_TEXT` now says what is compared: the two fixtures, the regenerated `seq_*.vpr` when present, and that the lint itself refuses a differing block on every regenerated file (`check.sh` lints `build/vpr`). I did not add a comparison against `build/m4.5f3/...` (a scratch directory that will not exist).
- Source-mutation battery, rerun after the last edit with a new harness that runs the real `SequenceTests` (the old one ran a stale copy of the class: `lint-owner/srcmut2.py`, output `srcmut2.out`): 47 mutants (35 of the earlier set that still apply, 12 new for S1 and S2): **46 KILLED, 0 SURVIVED, 1 SKIP** (the SKIP, `comments stay`, mutates code that report 2 had removed; obsolete). Two survivors on the first run of the new mutants were closed by twins (a membership beside a bracket pair; an `ensures` of a `__wf` method). The earlier on-disk `srcmut.out` (2 SURVIVED, 3 SKIP) was a subset run against the stale class and is superseded.
- Weak assertions: the structural block edits (`seven of eight`, ninth function, two copies, missing `decreases`, split block, `pf_`-shaped `sq_len`, other names) each assert the fragment and the line; the `let` binder case asserts its line has no problem.

## 3. The three test files, once each after the last change [R]

- `python3 scripts/test_lint_viper.py`: Ran 2099 tests, OK (2092 before: +7 net of the new twins; SequenceTests has 40; wall about 12 min; the harness prints an odd elapsed time, "721845s", which is not wall time). No `expect:`-style expectation edited: the diff of the file against HEAD is additions only [R: `diff`].
- `python3 scripts/test_viper_tokens.py`: 118 tests, OK (1 skipped: the corpus test, without the variable; run with it above: OK).
- `python3 scripts/test_lint_mutate.py`: 59 tests, OK.
- `lint_viper.py` was edited only before these runs (the module docstring's list of the `Sequences` functions does not name `seq_membership_problem`: left, to keep the tested text).

## Findings and notes for the orchestrator

1. The six missing MANIFEST files are the only problems over `a/vpr`. After the regeneration is corrected, rerun `lint_viper.py build/m4.5f3/s1/a/vpr` (15 min) for the 6; I expect clean (their shapes equal their siblings'), not verified.
2. Lint-owner finding 2 / AL N1 (guard `G` and default `d` of a `(G ? pf(args) : d)` application, body arithmetic rows) stays unpinned for integers and sequences: all 52 real defaults are `sq_empty()`, so a rule is possible if wanted (a default must be `sq_empty()` for a `Seq[Int]` callee); I did not add it (outside the AL items; "keep changes to what A3's real text needs"). Say if you want it.
3. `internal/notes/s9.md:142` is cited in the lint docstring and the listed-admission test; the note is not mine to edit.
4. Untracked S60 fixtures `tests/viper-smoke/memory/s60_a_prelude_fns.vpr` and `s60_a_wf.vpr` are now REQUIRED by a lint test: the orchestrator must commit them with the test.

Files changed this instance: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`. Scratch: `build/m4.5f3/s1/lint-owner/` (`srcmut2.py`, `wfscan.py`, `inperline.py`, outputs `a_vpr*.out`, `a_selftest*.out`, `final_*2.out`, backups `*.before_s123.py`). State: `build/m4.5f3/s1/lint-owner-state.md`.
