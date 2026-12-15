# lint-owner-m2 (M4.5f3 session 4): Audit MR's blocking finding in the lint, one round, about 45 minutes

You are the lint-owner (a test-mutator instance): you own `scripts/lint_viper.py`, `scripts/test_lint_viper.py` and
`scripts/lintcmp.py` with its test for this round, nothing else. Read `build/m4.5f3/s4/briefings/common.md` (the rules
for every agent: worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`, no commits, at most 2
concurrent verifier runs for you, one `run_tests.py` runner at a time, stop every process you start, no `&` loops).
Keep a state file `build/m4.5f3/s4/lint-owner-m2-state.md`; write your report to
`build/m4.5f3/s4/lint-owner-m2-report-1.md` and hand it back. Scratch under `build/m4.5f3/s4/lint-owner-m2/`.
**The box is running the session's full check: do not touch it.**

**Read first:** `build/m4.5f3/s4/auditor-report-7.md` (Audit MR, all of it) and its witness files under
`build/m4.5f3/s4/audit-mr/A/` (`issue1_lemma_instance_measure.vpr` + `.map`, `make_lemma_witness.py`, `scan_lemmas.out`,
`mut/v03_other_held_formal.vpr`); record 0074 items 16 (f) and 19 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`);
`lint_lemmas` (`scripts/lint_viper.py` about line 17109, rules L1 to L4) and the method-head measure rule (about 6301 to
6321).

**Task 1 (blocking, the cap's only kind): a lemma holds no node predicate.** The encoder never writes a lemma that
holds an instance of a node predicate cerastes writes (`src/vir/check.cpp` about 5175, `holds_list_instance`; about
5343, a `fold`/`unfold` of one in a lemma's body: record 0074 item 16 (f)). Today the lint admits such a lemma
(Audit MR's witness: `requires acc(PL_tree__0(p_t__0), write) && ...`, `decreases PL_tree__0(p_t__0)` with both rows,
`unfold`/`fold` in its body: "1 files clean"). Add a rule to `lint_lemmas`, by positive identification: in a lemma
method (from its head through its closing brace) every `PL_<name>` word stands only on a line of the form(s) the
encoder writes in a lemma, which Audit MR found to be the leak row at its end, `assert forperm x: Ref [PL_<p>(x)] ::
x == null` (4 real files: `lemma_owning_field_member.c` and the negative `..._wrong_return` pair, both modes): **check
the real corpus yourself** for every form a lemma method holds a `PL_` word in (`build/m4.5f3/s4/m1/vpr/` 140 lemmas,
`m1/selftest`, `scripts/testdata/part_l`), list them in the report, and admit exactly those forms (with their map
rows as today). Anything else naming `PL_` in a lemma is refused with a message naming record 0074 item 16 (f). Twins
in `test_lint_viper.py`: Audit MR's witness (refused), the witness with the second row dropped (still refused: the
lemma text alone), a `requires` unit alone, an `unfold`/`fold` alone, a held row `perm(PL_...)` alone, the leak row
kept (clean control).

**Task 2 (should-fix, Audit MR issue 2):** mutant I13 of `InstanceMeasureRowTests` (`scripts/test_lint_viper.py`
about 30633) is refused by its appended `, 0 + 0`, not by what its text says. Make it test what it says (a measure over
a formal whose unit no `requires` holds, both rows kept, on the `tree_dispose` fixture, line 62) and confirm it is
refused; if the lint admits it, say so and stop: that is a finding for me, not a fix.

**Task 3 (determine, Audit MR note 7):** is the row above a lemma call compared with the callee's `requires` at the
call's argument? Take `scripts/testdata/part_l/ctest_cellarg_param.vpr` (line 57 is that row) and make one mutant that
swaps the argument of the call and of its rows for another declared local of the right type, consistently; run the
lint. If it is refused, report it. If it is admitted and the mutant is Viper no encoder rule writes, report it and
stop: do not fix it, it is a finding for me.

**Proofs, one pass at the end:** the lint (CLI, with the token check) over `build/m4.5f3/s4/m1/vpr`,
`build/m4.5f3/s4/m1/selftest` and `scripts/testdata/{part_m,part_l,predicates}`: 0 problems; `scripts/lintcmp.py
--base <a checkout of 17004054's scripts/ under your scratch> --new .` over `m1/vpr` and `m1/selftest`: 0 newly
refused; `test_lint_viper.py` full; `test_lintcmp.py`; `test_lint_mutate.py`; each new rule's mutants killed
(name them). Nothing else is in scope: list anything else you notice under "not done".
