# lint-owner-m2 report 1 (M4.5f3 session 4): Audit MR's blocking finding in the lint

Outcome: Task 1 done (rule L5, twins, mutants killed); Task 2 done (I13 tests what it says and is refused); Task 3 determined:
**row 57 is NOT compared with the callee's `requires` at the call's argument** (finding for the orchestrator, not fixed). All proofs green.
Files changed (nothing else; nothing committed): `scripts/lint_viper.py`, `scripts/test_lint_viper.py`. Scratch: `build/m4.5f3/s4/lint-owner-m2/`.
Tags: [R] read or run this session, [I] inferred. Time: 21:52 to 22:24 UTC (2026-12-14).

## Task 1: a lemma holds no node predicate (rule L5)

Corpus scan [R] (`build/m4.5f3/s4/lint-owner-m2/scan.py`: every lemma method from its `// C/C++ lemma` marker to its closing `}` at column 0, every line that
holds the substring `PL_`, shapes counted after replacing ids): 200 lemma methods (140 `m1/vpr`, 27 `m1/selftest`, 33 `scripts/testdata`);
**exactly one line shape, 4 times**: `  assert forperm x: Ref [PL_<name>__<k>(x)] :: x == null`
(`m1/vpr/tests/memory/lemma_owning_field_member.c.{c23,c++20}.vpr:70` and the `negative/..._wrong_return` pair). No `requires`, `ensures`, `decreases`, `fold`,
`unfold` or held row names `PL_` in any real lemma. The exemption is `x == null` because a lemma has no `ensures` instance
(`src/vir/lower.cpp:22687` `predicate_leak_rows`, the list-predicate branch) [R]. The lemma's `__wf` method of that file holds no `PL_` [R: `ln__wf`, lines 164 to 173].

Rule [R `scripts/lint_viper.py`, `lint_lemmas`, new `LEMMA_NODE_PRED_WORD_RE` / `LEMMA_NODE_LEAK_ROW_RE` beside `EXHALE_WORD_RE`]: for each lemma method, every line
from its head `d.line` to its closing brace `d.end_line` whose code has a word-start `PL_` (`(?<![\w$'])PL_`) must be exactly (after `rstrip`)
`^  assert forperm x: Ref \[PL_[A-Za-z0-9_]+__[0-9]+\(x\)\] :: x == null$`; any other such line is refused at its own line with a message that names record 0074 item 16 (f).
Docstring (L5) and the header's lemma paragraph updated. One problem line per offending line (the witness gives 22 lines; noisy, fail-closed).
The map rows of the leak row are unchanged (the rule reads text only). A `P_` user predicate in a lemma stays admitted (the 31 `part_l` fixtures with `P_nodes`; item 16 (f) says "node predicate cerastes writes" = `PL_`).

Audit MR's witness [R]: `python3 scripts/lint_viper.py build/m4.5f3/s4/audit-mr/issue1_lemma_instance_measure.vpr` -> 22 problems (lines 61, 62, the `unfold`/`fold`/held rows ...), was "1 files clean".

Twins, new class `LemmaNodePredicateTests` (8 tests, `scripts/test_lint_viper.py`, before `InstanceMeasureRowTests`); fixture `testdata/part_m/partm_method_tree_dispose.vpr` with ops (no new data file):
- witness (both rows, `unfold`/`fold` in the body): refused at 61, 62 and every `fold`/`unfold acc(PL_tree__0(` line;
- witness with the second row dropped: still refused (61, 62);
- a `requires` alone, an `ensures` alone, a `decreases` alone, an `unfold` alone, a `fold` alone, a held row `assert perm(PL_...) >= write` alone, a `perm(PL_...)` condition of an `if`: each refused at its own line, nothing else refused by the rule;
- the leak row kept: the control (the lemma cut down: no unit `requires`, a bare `decreases`, no statements, both leak rows) is clean; it is the real encoder shape;
- the leak row in other forms refused: exemption `false`, two exemptions, other indentation, `assert perm(PL_..(x)) <= write`, a `perm` bound, a trailing conjunct, a predicate name without id, the word `PL_` alone, two rows on a line;
- a local `v_PL_tree__9` (the word inside a longer name) is no predicate; the fixture's ordinary function keeps all its `PL_` lines (clean);
- the rule is the only thing that refuses the witness: with `LEMMA_NODE_PRED_WORD_RE` emptied the witness is clean again (the Audit MR hole), checked in-test.

Mutants of the new rule, all KILLED (`mutate.py` in the scratch dir, a copy of `scripts/` per mutant, `LemmaNodePredicateTests`) [R]:
m1 rule off; m2 head only; m3 body only; m4 any exemption; m5 any indentation; m6 no lookbehind (a `v_PL_` name refused); m7 any `assert` admitted; m8 `fold`/`unfold` admitted;
m9 clause lines (`requires`/`ensures`/`decreases`) admitted; m10 only the first lines read; m11 leak row unanchored at the end; m12 any predicate name in the leak row (first SURVIVED; killed after adding the "name without the encoder's id" and "the word alone" rows to the leak-row test).

Not covered by the rule (not done): a lemma's `__wf` method is not read by L5 (the encoder writes none with `PL_`; the lemma itself would hold the same contract).

## Task 2: mutant I13 (Audit MR issue 2)

`InstanceMeasureRowTests.instance_mutants` I13 is now on `tree_dispose` (`partm_method_tree_dispose`, line 62): line 59 gets a second formal `p_u__1: Ref` that no `requires` holds a unit of, line 62 becomes `decreases PL_tree__0(p_u__1)`, both map rows kept; the fragment is the note
"no `requires` holds `acc(PL_tree__0(p_u__1), write)`" [R: the refusal also carries the map-id refusal "which a `decreases` line cannot produce"]. No `, 0 + 0` any more. Control added:
`test_a_formal_without_a_unit_beside_the_real_measure_is_clean` (the same head with the real measure over `p_t__0` is clean, so the mutant differs by the one line). `InstanceMeasureRowTests`: 11 tests OK. The lint refuses it; nothing to stop on.

## Task 3: is the row above a lemma call compared with the callee's `requires` at the argument? **No** (finding, not fixed)

`scripts/testdata/part_l/ctest_cellarg_param.vpr` (line 52 `var v_p__0`, 54 to 56 the three cell rows, 57 `assert ((v_p__0.v_int >= 0) ? 1 : 0) != 0`, 58 the call) [R, all by `lint_vpr` in-process; script in my transcript, ops through `ProbeTwinTests.build`]:
- A, the consistent swap (declare `var v_q__1: Ref`, `v_q__1 := v_p__0`, rows 54 to 57 and the call over `v_q__1.v_int`): **admitted, 0 problems**. This is Viper the encoder writes for another program (`lem(*q)` over a pointer local; same shape as `ctest_cellarg_malloc`), so not a defect.
- B, row 57 turned into the wrong precondition (`>= 5`), the call unchanged: **admitted**.
- C, row 57 over another declared local than the call's argument: **admitted**.
- D, row 57 deleted: **admitted**. E, row 57 = `assert true`: **admitted**.
B to E are Viper no encoder rule writes. Effect [I]: Silicon still checks the callee's precondition at the call itself (the `call.precondition` row at line 58, category `internal`), so a wrong or missing row 57 cannot make a failing call verify; what is lost is the user-facing `precondition` message at 57 (a failure would surface as an internal-category error: fail closed). Per the briefing I stopped there: finding for the orchestrator (the existing tests pin only rows 54 to 56 and the argument's value grammar).

## Proofs (one pass, at the end)

- CLI lint with the token check [R]: `m1/vpr` "10541 files clean" (12m45s, `cli-m1vpr.out`); `m1/selftest` as a directory refuses only "`.vpr` files but no MANIFEST" (the directory has none; the same on the base), as the 4441 files passed by name: "4441 files clean" (`cli-selftest-files.out`);
  `testdata/part_m`, `part_l`, `predicates` top-level files by name: "135 files clean". (A directory argument of `testdata/*` gives the MANIFEST message, and `predicates/probes/` holds deliberate refusals: not corpus; I passed files.)
- `scripts/lintcmp.py --base <17004054 scripts/ under scratch> --new scripts --jobs 6` over `m1/vpr` and `m1/selftest`: "TOTAL files 14982, newly refused files 0, new-not-in-base lines 0, gone lines 0" (base 0 problem lines, new 0 on both) [R: `lintcmp.out`].
- `scripts/test_lint_viper.py` full: "Ran 2281 tests ... OK" (722 s; 2272 before + 9 new) [R: `test_lint_viper.out`].
- `scripts/test_lintcmp.py`: OK (13 tests). `scripts/test_lint_mutate.py`: "Ran 59 tests ... OK" [R].
- No harness change (`run_tests.py` untouched); no verifier or Silicon run by me; no `run_tests.py` run.

## Not done / notes
- Task 3's finding (above) is yours. Not touched: a method in no recursion cycle with an instance measure (Audit MR note 3, declared limit); the continuation-line admission by `lint_vpr` alone (note 4); the `site_of` amount count in `lintcmp.py` (note 9).
- The L5 message repeats on every offending line of a lemma (22 for the witness); fine for a refusal, but say if you want one line per lemma.
- No processes left (checked with `ps`: no lint, lintcmp, test or java of mine). State file: `build/m4.5f3/s4/lint-owner-m2-state.md` (stale text; the report is current).
