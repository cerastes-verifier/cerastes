# Audit LA-r2 (S11 session 1): the re-read of S1 to S3. Verdict: BLOCKING (1: the S3 hunk refuses correct programs' text), 2026-12-22 03:25Z

Scope read: `git diff df905660 cb9497fd -- scripts` (12 files). The snapshot's lint is `$S/c1/lint_viper.py` byte for byte (sha256 bcb59589...,
tests 9d908f09...). Lint under audit: `git archive cb9497fd scripts internal/decisions` into `$S/audit-la-r2/snap`; the text before it
(df905660) the same way; oracle `$S/base-wt/scripts/lint_viper.py`. Probes in `$S/audit-la-r2/` (`src/` C, `vpr/` their text from
`frozen/a1` and `frozen/base`, no Silicon; `sil/` the two texts run through Silicon with their `.slog`; `check.py`, `diffrun.py`,
`survey2.py`, `off2.py`, `emit.sh`, `run_one.sh`). Every lint run `CERASTES_JOBS=1`, no whole-corpus lint. 2 Silicon runs, one at a time,
foreground, finished; 9 emissions through the regeneration hook. Nothing in the repository was edited; no process of mine is running.
[R] = output I produced this session; [I] = inferred.

## Outcome

- **S1: passed** [R]. **S2: passed** [R] (each weakening fails a test). **Item 1: the diff stays inside the rule** [R].
- **S3: the hunk refuses correct programs' text** [R]: two programs that Silicon verifies, clean under df905660's lint and under the base
  lint, refused by the snapshot. Fail closed (no wrong program is passed), but introduced by this diff, against the audit's oracle, and on
  text the BASE binary emits too. One line removes it (tried in a scratch copy, below).
- **Item 5: the comment says what is judged and what is not**, with one sentence that the code does not match (N1).

## Blocking

**B1. `scripts/lint_viper.py:15697-15699` (snapshot; the `lp is None` branch of `lint_cell_place_chains`): in a method with a token ghost
every chain that no loop holds is refused.** The lowering writes such chains in correct text. `_chain_occurrences` takes any nest whose
condition holds `> none)` (15586), on any line of the body (15688-15689), so it reads:
- `if (lvloc(block_of((... && (kv_<place> > none)) ? q.v_ptr_T : null)) == lvloc(block_of(X))) { }`: the rows after a loop that carries a
  written atom or a site place;
- `t__N := (perm(X) > none) ? X.v_ptr_T : null`: a call's read of an owning field;
- `exm_LN__0 := (perm(X) > none) ? X.v_ptr_... : null`: an exit row of a list (not probed in a token method).

Where they stand in a1 [R] (`survey2.py` over `$S/a1/vpr` and `$S/a1/st`, 17594 files, the lint's own reader): 3389 chain occurrences
after the last loop of their method or in a method without a loop (2336 `if`, 842 `exm_`, 211 `t__`), **all in methods without a token
ghost**. A token method of a1 holds 689 chains, all with a cell arm, all bound (545 header, 72 entry, 72 back-edge). That is why the
rule-only runs are clean; it is a fact of the corpus, not of the lowering. One function more that allocates an array of the pointer's
type puts these lines into a token method:

1. `src/s3_guard.c` = `tests/memory/heap_guard_invariant.c` (`expect: verified`) plus `int g(int n)` that allocates and frees an `int`
   array. Text of frozen/a1, c23: Silicon **`finished verification successfully in 27.21s`** (`sil/s3_guard.a1.c23.slog`).
   Snapshot lint: **10 problems**, lines 271 to 280, `the value chain over v_pp__0 stands in no loop: no framing can be bound to it
   (record 0065 item 19a)`; line 271 is `if (lvloc(block_of(((v_pp__0 == p_pp__0) && (kv_p_pp__0__0 > none)) ? v_pp__0.v_ptr_int :
   null)) == lvloc(block_of(p_pp__0))) { }`. df905660's lint: 0. Base lint: 0. The c++20 text: 10. **The text of frozen/base: 8
   problems**: what is refused is older than Part A (H1's token ghost beside an older place's rows).
2. `src/s3_field2.c` = `doc/modules/ROOT/examples/memory/owning_field_local.c` with a loop over a heap `int` array in `main` before
   `buf_put(&s, 1)`. a1, c23: Silicon **verified in 18.59s**. Snapshot lint: **1 problem**, line 423, `t__6 := (perm(loc(member(v_s__0,
   0), 0).v_ptr_int) > none) ? loc(member(v_s__0, 0), 0).v_ptr_int : null`; df905660's lint: 0; base's text: 1 problem.
3. `src/s3_field.c` (the same, the call BEFORE the loop): the same line stands before the `while`, is taken for an entry row of it, and
   passes: clean in both lints [R]. So the verdict turns on where the line stands, and the hunk does not close S3's "everything but": a
   chain without a cell arm that IS bound to a loop passes unjudged all the same (`framed_here` and `arms_here` both empty, 15700-15706)
   [I, with this probe].

Why I class it blocking and not should-fix: the diff makes the lint refuse correct text that the text before it accepted, the base lint
(the audit's oracle, handoff section 4) accepts it, and the shape needs nothing of S11. A test of that shape in another session's corpus
goes red at `check.sh` with a message that blames record 0065 item 19a. Whether M4.6 session 10's or M4.7's corpus holds one: **not
determined** (their worktrees are not mine to read; a rule-only run of this text over their Viper at the merge would settle it). No
soundness content: if you weigh a false refusal of the backstop as should-fix, the verdict reads "passed with should-fix (B1 owed)".

Remedy tried, in a scratch copy only (`if arms_here:` restored before the `add`, S1's fix kept; the copy is deleted, the patch is these
two lines) [R]: the five probe texts clean; the 155 texts of Audit LA and LA-r (below) verdict for verdict as the snapshot, every mutant
still refused; of the 24 tests one fails, `test_a_chain_without_a_cell_arm_that_no_loop_holds_is_refused` (`test_lint_viper.py:36990`, new
in this diff: it pins the refusal, both halves). That is LA-r's S3 answered by its other branch, "its admitted shape is named": a chain
no loop holds with no cell-place arm is another place's chain and is not judged. NOT run on the remedy: the 356 arm mutants, the rule-only
corpus runs, the whole `test_lint_viper.py`. LA-r's S3 was my predecessor's inference ("would cost nothing", [I]); it was wrong outside the
corpus.

## Item 1: the diff stays inside the rule [R]

`lint_viper.py`: four hunks, 14 lines in, 10 out, all in the section of `lint_cell_place_chains`: its comment (15448-15454),
`_loop_of_line` (15591-15600), the docstring (15604-15605), the unbound branch (15697-15698). `_loop_of_line` has two callers, both in
`lint_cell_place_chains` (15667 the framing's loop, 15695 the occurrence's). For a framing line (it must start `assert ` or `invariant `,
15664) the new binding is the old one: an `invariant` line lies in `head < n < open` of the loop `_loop_of_invariant` gave [I]; [R] by
the differential below. `test_lint_viper.py`: 65 lines in, none out, five methods, all in `CellPlaceChainOccurrenceTests`. Fixtures: ten
new files in `scripts/testdata/s11/`; the five `.vpr` are byte for byte LA-r's probe texts (`measure_ok`, `measure_bad`, `guard_ok`,
`nested_bad_inner`, `nested_outer_only`). `scripts/check.sh` is not in this range.

## Item 2: S1 [R]

| text | df905660 | snapshot |
|---|---|---|
| `audit-la-r/vpr/measure_ok.vpr`, `guard_ok.vpr`, `measure_bad.vpr` | refused (1, 2, 1) | clean, rule and whole lint |
| `audit-la-r/sil/measure_bad.decreases_arm_removed.vpr` | clean | refused, line 100, "0 times, not once" |
| `audit-la-r/mut/guard_ok.vpr.value-arm-other-tag.L109.0.vpr` | clean | refused (2: "0 times", "which no framing of its loop names") |

Differential over 155 texts (`diffrun.py`: Audit LA's `fixture`, `real`, `two`; LA-r's `sil`, `vpr`, `mut`, `mut-real`), rule and whole
lint: exactly these six verdicts change, nothing else. The first mutants are still refused (`arm_removed_L97`, `_L98`, `_all`,
`about_zero_drop1`, `aam_wrong_swap`, `two_drop`, `two_swap`); `about_zero.vpr`, `two.vpr` and LA-r's twelve unmutated probes are clean.
The settled forms stay clean, as ruled: `about_zero.chain_to_dummy_L97`, `range_bad.range_arm_removed`, the 127 chain-to-dummy mutants LA-r saved.
a1 holds no `decreases` chain with a cell arm (the 545 header chains of token methods are on `invariant` lines), so S1 is exercised by
the fixtures alone.

## Item 4: S2 [R] (`off2.py`, in memory, the 24 tests of the two classes; unweakened: 0 failures)

| weakening | test methods that fail |
|---|---|
| body-first (an inner loop's entry rows bound to the enclosing body's loop) | `test_nested_loops_each_bind_their_own_rows` (both fixtures) |
| chains on `assert` lines unjudged | `test_a_chain_on_an_assert_line_is_judged` (both lines), the two no-loop tests |
| chains on `decreases` lines unjudged | `test_a_chain_of_a_measure_is_held_to_its_own_loop`, `test_a_measure_that_lost_its_arm_is_refused` |
| header = `invariant` lines only (df905660's binding) | the same two |
| the `while` line taken for a header line | `test_a_chain_without_a_cell_arm_that_no_loop_holds_is_refused` |
| an unbound chain passed, cell arm or not | the two no-loop tests |

## Notes

N1 (should fix, with B1). The comment's "WHAT IS JUDGED ... on `invariant`, `assert` and `decreases` lines" (15452) and "a chain is the
nest ... with some C over a place's amount" are narrower than the code: the occurrence loop reads every line of the body and every
`> none)` condition, `perm(X) > none` included. That is how B1's `if` and `t__N :=` lines are reached. The rest of the comment is right:
cell disjuncts only, not the range arm, not a clause whose chain is gone; `internal/notes/m4.8.md`, "From S11", is in the snapshot
(line 358), so the reference resolves.
N2. No text of a1 has a chain on a `while` line (0 of 42 969 occurrences, all methods); a guard that reads the heap is lowered to
`while (true)` (`guard_ok.vpr:91`). The refusal of that line costs nothing known.

## Reproduced, and not

- Reproduced: the identity of the snapshot's lint and tests with `$S/c1/`; S1's three claims; the next-loop-arm mutant refused; five
  weakenings of the lint-owner's list fail a test (my own patches, plus the `while`-line one); the fixtures' identity with the probes;
  on a1 (vpr and st), no chain in a token method stands unbound.
- Not run: the whole `test_lint_viper.py` (2584), `test_lint_mutate.py`, `test_viper_tokens.py`, `format.sh --check`; the rule itself
  over the base, a1 and b1 corpora; the 356 arm mutants; the survey over base and b1; the `exm_` form in a token method; Silicon on the
  c++20 text and on the base binary's text of the two probes; Part B's step 2 in the working tree (not in the snapshot).

## Closure (2026-12-22 03:46Z): B1's remedy confirmed. Verdict: PASSED

Read: `git diff cb9497fd refs/tmp/s11-s1-c1 -- scripts` (`refs/tmp/s11-s1-c1` = a9a6774e; 6 files). The lint and the tests there are
`$S/c1/` byte for byte (sha256 d1eaa583..., 8f0fe17d...). Nothing outside `scripts` differs between the two commits [R]. Lint under
audit: `git archive a9a6774e scripts internal/decisions` into `$S/audit-la-r2/fix`; `closure.py`, `fix.tsv` beside it. No Silicon run,
no whole-corpus lint, nothing in the repository edited, no process of mine running.

1. **The code change is the remedy, and S1's fix is kept** [R]. Against cb9497fd the lint has two hunks: the comment, and the unbound
   branch (`if arms_here:` before the `add`, the message back to "has a cell-place arm and stands in no loop"). Against df905660 the only
   code that differs is `_loop_of_line` (S1) and the docstring: the unbound branch is df905660's text again, line for line.
2. **The correct texts are clean, the mutants keep their verdicts** [R]. `s3_guard` (a1 c23, a1 c++20, base c23), `s3_field2` (a1 c23,
   base c23), and `s3_field`, `s3_atom`: rule 0, whole lint 0. The 155 texts of Audit LA and LA-r (`fixture`, `real`, `two`, `sil`, `vpr`,
   `mut`, `mut-real`): verdict for verdict and message kind for message kind as cb9497fd (0 lines differ); the nine arm mutants are
   refused (`arm_removed_L97`, `_L98`, `_all`, `about_zero_drop1`, `aam_wrong_swap`, `two_drop`, `two_swap`,
   `measure_bad.decreases_arm_removed`, `guard_ok...value-arm-other-tag.L109`). The two new fixtures are my texts byte for byte
   (`cell_chain_after_site.vpr` = `s3_guard.a1.c23.vpr`, `cell_chain_after_call.vpr` = `s3_field2.a1.c23.vpr`), the ones Silicon verified.
3. **A chain with a cell arm that no loop holds is still refused, and tested** [R]. By hand in `cell_chain_measure.vpr` (the chain of its
   `decreases` line put after the loop's close): refused on an `assert` line, on an `if` line, on an assignment, and on the `while` line,
   each "has a cell-place arm and stands in no loop". Tests, source-level weakenings of the branch (26 tests of the two classes, control
   0 failures):

   | weakening | test methods that fail |
   |---|---|
   | an unbound chain never refused | `test_a_chain_that_no_loop_holds_is_refused`, `test_a_cell_arm_on_the_line_of_a_while_is_refused` |
   | an unbound chain always refused (cb9497fd's text) | `test_a_chain_without_a_cell_arm_that_no_loop_holds_is_not_judged`, `test_the_lowerings_chains_of_other_places_outside_any_loop_are_accepted` (both fixtures) |
   | the `while` line taken for a header line | `test_a_cell_arm_on_the_line_of_a_while_is_refused`, `test_a_chain_without_a_cell_arm_..._is_not_judged` |
   | body-first; `assert` unjudged; `decreases` unjudged; header = `invariant` lines only | as in item 4 above, each still fails (2, 3, 4, 5 failures) |

   The accepted-fixtures test is not vacuous: it requires an unbound chain in a token method of each fixture.
4. **The comment says what is judged and which lines are read** [R]: the cell-place disjuncts of each occurrence, in a method with a
   token ghost; the occurrences read "on every line of the method's body and of its loop headers, whatever the line says (`invariant`,
   `assert`, `decreases`, `if`, an assignment), with any condition that compares `> none`, `perm(X) > none` included"; an unbound chain
   refused when it has a cell-place arm, without one "another place's chain and is not judged", with the two shapes and this audit named;
   not judged: the range arm, a clause whose chain is gone. That matches the code (15586, 15688-15702). N1 is closed.

Left as it is, stated in the comment: an unbound chain without a cell arm passes whatever it reads (by hand: the same chain with its cell
arm removed, after the last loop, 0 problems). No line of correct text is its original, since an unbound chain with a cell arm is itself
refused [I].

Not run in this closure (the lint-owner's figures, not reproduced): the whole `test_lint_viper.py` (2586), `test_lint_mutate.py`,
`test_viper_tokens.py`, `format.sh --check`, the rule over the base, a1 and b1 corpora, the 356 arm mutants. Still not determined:
whether M4.6 session 10's or M4.7's corpus holds a shape this rule refuses (a rule-only run at the merge).
