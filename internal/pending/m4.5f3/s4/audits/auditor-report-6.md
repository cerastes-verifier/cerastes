# auditor-report-6: Audit M (M4.5f3 session 4): Part M (record 0074 item 20) and the lint's last Part L round

Written 2026-12-14 about 19:20 UTC, about 25 minutes of work. Read-only: I wrote only under
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/audit-m/` and this file.
Short forms below: W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3` (session worktree),
AW = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` (detached at `refs/tmp/f3-s4-snap-m1`,
`b4bef6c5`), A = `W/build/m4.5f3/s4/audit-m`. Tags: [R] read in code or in output I produced, [I] inferred.

## Verdict

**No blocking finding. Two should-fix, five notes.**

- **Part M: the new row and the driver's acceptance cannot turn a failing run into a verification**, and the id is
  accepted only with the reason `insufficient.permission`, only by a row of that id, only at the error's own `.vpr`
  line. The row stands on every instance-measure `decreases` line of a method or loop and nowhere else.
- **But the one C witness does not show the cause the row names** (issue 1): in `decreases_tree_swapped.c` Silicon's
  error belongs to the second, correct call and to the caller's entry-state instance, in a state Silicon reaches only by
  continuing past the first call's failure. The verdict (exit 1) is right; the record's and the test's explanation is not.
- **The lint's last Part L round: the three narrowings, the admission and the residue rule hold against my probes**,
  except that the admission's placeholder `__D<k>` (and the older `__C<k>`) is itself accepted as a value when the
  program writes it literally (issue 2).
- **Not read:** the lint's `KIND_IDS` change for Part M. `W/build/m4.5f3/s4/lint-owner-m-report-1.md` did not exist at
  19:16 UTC (only `lint-owner-m-state.md`, which lists tests and proofs as TODO), so per the instruction I did not read
  `git diff 879d6f0f -- scripts/lint_viper.py`. The committed lint (879d6f0f) does not know the new id.

## Issues

1. **Should fix (wording of the record and the test; no verdict changes). The C witness's `predicateinstance.no.access`
   is not "the measured instance is open, or is not the one passed on, at that call".**
   Files: `AW/tests/annotations/negative/decreases_tree_swapped.c:5` (the `Pins:` comment),
   `W/internal/decisions/0074-ghost-sequences-and-ghost-code.md:607-640` (item 20 and its "As built"),
   `AW/src/vir/lower.cpp:9834-9835` (comment), the row text at `AW/src/vir/lower.cpp:9841-9842`.
   - [R] The driver prints, in both modes, exit 1: `:29: error: termination: at a recursive call the list or tree this
     measure counts is open, ...` and `:35: error: termination: the recursion through this call ...` with its note
     (`A/dts-c23.out`, `A/dts-c++20.out`). The expectations L35 and L29 match.
   - [R] Silicon on the emitted program with `--numberOfErrorsToReport 1` reports one error only, the termination error
     at the first call (`A/expA.out`, `.vpr` line 286). The instance error exists only when Silicon continues past it.
   - [R] With the second call (`tree_both(t->right, NULL)`, C line 36, `.vpr` line 363) replaced by `inhale false`, the
     instance error is gone (`A/expE.vpr`, `A/expE.out`): it belongs to the second call, which is the correct one (the
     twin `tests/memory/own_tree_rec_both_trees.c` differs by the first call only [R diff]).
   - [R] Silicon's message names `PL_tree__0(p_t__0)`. Silicon prints the failed precondition with the application's
     actual arguments (`W/third_party/silicon/src/main/scala/rules/Evaluator.scala:620-622`), no call passes `p_t__0`,
     and the predicate's formal is `p` (`A/dts-c23.vpr:32`), so the failed read is the caller's own measure under `old`
     (`.../termination/transformation/MethodCheck.scala`, `oldTupleExp`), not the callee's instance at the call.
   - [R] `assert old(perm(PL_tree__0(p_t__0))) == write` inserted right before the second call fails (`A/expH.vpr`,
     `A/expH.out`), although the precondition gives exactly that. So in the state Silicon continues from, its pre-state
     heap no longer holds the measured instance. The encoder's own row `assert perm(PL_tree__0(v_t_x2d_x3eright__3)) >=
     write` before that call passes (no error at it), so the callee's instance is held there.
   - [I] Why Silicon's pre-state heap loses the chunk: not determined. My guess is the old heap written back at
     `Evaluator.scala:1165-1166` after the failed check's `||` was evaluated in two branches. A minimal `.vpr` would
     settle it; test-mutator's hand-made variants did not reproduce it (its report).
   - Consequence: the run already has a true error at the call, so exit 1 is right and nothing is hidden. The second
     message sits at the measure's line and names no call, so it points at no wrong line; its stated cause happens to
     fit the first call's bug. But the record and the test header state a mechanism Silicon's output contradicts, and
     the cause the text names (the callee's instance missing at the call) is reached only by the hand-made pin
     `termination_instance_method.vpr` [R `A/pinM.out`: "access list(x.next)", the substituted callee measure].
   - From C I could not make the row the only error: a measure whose instance the `requires` lacks is refused at exit 2
     (`A/c1_measure_not_required.c`, `.out`); a second call on a consumed subtree gives `permission` and two
     `termination` errors at call lines, no instance error (`A/c2_double_call.c`, `.out`). [R]
   - Fix: correct the record's "As built" and the test's `Pins:` line to what is observed (a second error Silicon reports
     at the measure's line for a later recursive call once an earlier call's termination check has failed); decide
     whether the user text should still assert a cause.

2. **Should fix (lint, positive identification; no soundness consequence found). The cell placeholders are accepted as
   values when written literally.** `AW/scripts/lint_viper.py:17450` (`__D<k>`, new in this round) and `:17431`
   (`__C<k>`, older).
   - [R] `A/lint/K2.vpr`: `f_lem__0(v_p__0.v_int + __D0)` with `__D0` undeclared: clean. `A/lint/K2b.vpr`: the same with
     `var __D0: Int` declared and never assigned: clean (the declaration is not refused either). `A/lint/K2d.vpr`
     (`+ __D1`): refused ("`__D1` is no local or formal"), so it is the placeholder that passes.
     `A/lint/KC0.vpr`: `f_lem__0(loc(block_of(v_a__0), offset_of(v_a__0) + 0).v_int + __C0)`: clean.
   - [I] No wrong verification follows: an undeclared name is Viper's error, and a never-assigned local is an arbitrary
     value, which the lemma's own precondition check (the `call.precondition` internal row) still meets. It is a name
     the encoder never writes, admitted as an integer value without rows.
   - Fix: refuse a line that holds `__C<digits>` or `__D<digits>` as a word before the substitution, or use a
     placeholder that is no Viper identifier. A twin for each.

3. **Note. What the row changes for future defects.** `AW/src/driver/report.cpp:188-196`. Any
   `predicateinstance.no.access` with `insufficient.permission` at an instance-measure line is now a user's
   `termination` error where it was exit 3, also when an encoder defect causes it. Fail closed both ways.
   `W/internal/decisions/0073-owning-trees-and-mutual-cycles.md:131` and `0071-recursive-owning-fields.md:164` still say
   the id "stays `internal`" with no pointer to 0074 item 20 [R grep]. At a loop the text speaks of "a recursive call"
   (the record: the same text, the owner's answer).

4. **Note. Invariant 2 for the loop row.** No must-fail reaches the loop row through the driver's map (the owner's
   answer Q-s1-1). `partm_loop_nodes_dispose` checks the row count and the text, not the loop row's id
   (`AW/src/viper/selftest_cases65.inc:63-78`); the id comes from the one function `instance_measure_row`, pinned by the
   method case, and the lint's `KIND_IDS` (not read) is where a loop's id would be checked.

5. **Note.** `AW/src/viper/selftest_cases55.inc:433-434` (the call at 434): `fail_only("termination", ..., 2U, 0U)` picks the failing row
   by map order (termination.failed first). `k.fail("termination", loc, 1U, "termination.failed")` says the same without
   the order. The case's generated header is unchanged (edg-backend-m report 3; I did not re-diff it).

6. **Note.** The new message is in no page of `W/doc` [R grep for "is not the one passed on" and "cannot be shown to
   descend"]; invariant 8 wants it by the end of the milestone.

7. **Note. Still not run by anyone:** `run_tests.py` on the three new tests and the `partm_*` self-test files (one
   runner at a time; I did not ask). I ran the driver and Silicon directly instead; see below.

## The briefing's questions, answered

Part M:
- **Into a verification?** No. `AW/src/driver/pipeline.cpp:74-104`: any failure is exit 3, any mapped error exit 1, exit 0
  needs neither and Silicon's "verified". `map_errors` drops no Silicon error (`AW/src/driver/report.cpp:126-218`). [R]
- **The id with another reason?** A tool failure: `report.cpp:188-196`; `unknown` and `timeout` fail earlier (`:128-137`).
  The id cannot take a bracket (`report.cpp:75-89`). Driver self-test: 218 checks passed on `frozen/m1`. [R]
- **On a line without an instance measure, or from an error at another line?** A row is a hit only with the same
  `.vpr` line and the same id (`report.cpp:143-149`). The plugin's other reads (at an `unfold`, in a predicate's body:
  `.../termination/transformation/NestedPredicates.scala`, `generatePredicateAssign`) carry those lines' positions,
  which have no such row: exit 3 as before. [R code; not probed]
- **The row where no instance measure stands?** My own scan (`A/scan_rows.py`) over `W/build/m4.5f3/s4/m1/vpr`: 10541
  files, 786 rows on 786 instance-measure lines of methods (326 at a head, 460 in loops), each beside exactly one
  `termination.failed` row with the same C position, exact text, no third row; the 400 instance measures of Viper
  functions (getters) have none; none in a `__wf` method; 0 violations. Self-test output: 43 rows on 43 lines, 47 getter
  lines without, 0 violations. One setter each (`AW/src/vir/lower.cpp:28063`, `:32224`), none for `LFunction`
  (`:33948`); the emitter reads the field at `AW/src/viper/emit.cpp:333` and `:467` only. A lemma with an instance
  measure: I did not test the refusals il-analyst-m reports.
- **Two errors at one line merged?** The two rows of a line have different ids and texts, so they give two user errors;
  the harness matches errors one to one (`AW/scripts/run_tests.py:1201-1249`). Two Silicon errors of the same id at one
  line become one user error, as for every row. [R]
- **Harness tables and driver disagreeing?** `python3 scripts/test_run_tests.py -k Classify` in AW (driver = the frozen
  m1 copy): 11 tests OK. Both tables insert the row after "Loop might not terminate", category `termination`. The
  harness has no special case for that category. [R]

Lint, the last Part L round (`A/lint-ll2-to-879.diff`, 118 lines; AW's lint is byte-identical to 879d6f0f's [R cmp]):
- **A cell read without its three rows?** Refused: `K5` (a row with `&& true`), `K7` (a statement between the rows and
  the call: all three reported). Rows are compared whole, whitespace aside (`lint_viper.py:17387-17396`, `:17446-17448`).
  Control `K0` and two reads of one cell (`K9`) are clean. [R]
- **A cell of another variable?** Refused, three rows named (`K6`). [R]
- **A read outside a lemma call's argument?** `direct=True` has one caller, the lemma call (`lint_viper.py:17649`); the
  ghost-local caller (`:17808`) keeps the default. [R code; the owner's twin not rerun]
- **The residue rule passed by a name the encoder never writes?** Not by my probes. A lemma with its body on its head
  line (`K1`) is refused by several rules, the residue among them, because the marker rule does not take it for a lemma. The
  head exemption covers lemma heads only, and a lemma head is one line of `p_<name>__<k>` formals (K1's message). The
  only never-written name I got through is issue 2's placeholder. [R; I for names next to `$ ' .` being other names]
- **The narrowings:** a whole-line call in a `__wf` body is refused by the new rule (`K8`); the same call on the opening
  line (`K3`) and inside a one-line `if` (`K4`) by the older one-thing-per-line rules. The `label`/`goto` narrowing I
  read only (`lint_viper.py:17637-17638`); not probed.

## Reproduced and not reproduced

Reproduced [R]: the frozen m1 hashes; `decreases_tree_swapped.c` in c23 and c++20 (exit 1, L29 and L35); the two smoke
pins through Silicon directly (one error each, 18.13 and 21.15: `A/pinM.out`, `A/pinL.out`);
`partm_method_tree_both_swapped.vpr` (two errors, lines 185 and 308, as its header says) and `partm_loop_nodes_dispose.vpr`
(verifies); the driver self-test (218); the VIR self-test (4441 written, 1162 rejections, 0 problems; the swapped case's
`.vpr` identical to m1's); the row census (786/326/460/400); the Classify agreement tests.
Not reproduced: the F2 `.vpr` byte-identity over the corpus and the 538-map diff (I scanned the result, not the diff
against l2b); `rejections.py`; GCC 15 and format; P3 itself (the test is P3 plus a header [R diff]); the lint owner's
mutants, corpora and differential; test-mutator's variants a to h.

## Housekeeping

No process of mine is running (a `lint_viper.py build/m4.5f3/s4/m1/vpr` run seen at 19:15 UTC is not mine and I left it).
At most 2 verifier runs at a time. One side effect outside my directory: my `test_run_tests.py` run created the
git-ignored `AW/scripts/__pycache__/` (four `.pyc` files, 19:06 UTC); I left it.
