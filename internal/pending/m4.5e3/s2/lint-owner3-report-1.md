# lint-owner3 report 1: Audit TL2's Blocking 1 (M4.5e3 session 2)

W = the worktree m4.5e3; S = W/build/m4.5e3/s2. No commit; new testdata `git add -N`. No verifier (Silicon) run, no `counsel` call (0 of 3), no permission denied, no process of mine left.

## The repair (Blocking 1; the auditor's repair is right)
`scripts/lint_viper.py:18224-18225` (`leaf_framing_row_problem`): where the row begins with `forall` there is no prior, the first `==>` is the quantifier's own, and the whole line is the conclusion. A Viper quantifier at the start of a line extends to its end, so nothing else can precede it; a wrapped `(forall ..)` has no top-level `==>` and was already right.

## Other splits at the first top-level `==>` in this part's rules (looked at; none has the same fault)
- `leaf_framing_row_problem`, `body = _split_top(q[2], "==>")`: inside the quantifier; `(D) ==> E` is enforced for a conclusion by `wf_assert_verdict`.
- `method_leaf_sites.cells`: quantified clauses are diverted by `split_guard` first. A quantifier inside a conjunction would be split at its own `==>`, but its receiver names the binder, so it yields no site (fails closed).
- `method_leaf_atoms.cells`: a quantified conjunct there is parenthesized (no top split).
- `method_leaf_sites` global-array path, `_struct_pointer_range`: inside a quantifier body.
- `_false_guard_covered`, `quantifier_literal_problem`, `split_guard`, `loop_prior_verdict`, `wf_assert_verdict`: each tests for a leading quantifier first, or parses it as a quantifier.

## Twins, class, fixture
- Fixture `scripts/testdata/fq/leaf_bare.vpr` + `.map`: the auditor's `first.c` as the tool emitted it (map path cut to `leaf_bare.c`): `f` is his `frst` (no atom), `g` has its atom after the quantifier. Both rows are `assert forall .. ==> false`. README line added.
- `test_lint_viper.py:11388-11403`, `LeafFramingRealTests.test_bl1_a_row_without_a_prior_is_judged`: clean as emitted; the four true consequents refused on both rows (lines 91 and 107).
- Mutation: `fq-leaf-frame-test` extended (`lint_mutate.py:4311-4336, 6085`): the `false` of a `permission` leaf row becomes `(0 == 0)` / `(q0 == q0)`; `generate` passes the map. The older frame mutants needed a slot test in the row, so none reached these. `test_lint_mutate.py:475-482`: 4 mutants on `leaf_bare`, all refused. Count stays 34 classes. `leaf_bare` is not in `FILES` (its clause reads its dummy, as `leaf_unframed`).
- Weakening (repair switched off in a copy): red, 8 failures (all 4 consequents on both rows).

## Run (this workstation, load 60 to 90)
| run | result |
|---|---|
| `test_lint_mutate.py`, all, 4 shards | 208 run, OK |
| `test_lint_viper.py LeafFramingRealTests LeafWfTests LeafQuantifierTests` | 30 OK |
| lint `S/base/vpr` (2 jobs, 40 min) | 17908 files clean |
| lint `S/f2/st` | 5743 files, 0 refused (the one "problem": no MANIFEST) |
| lint `S/f2/vpr` `forall_struct*` | 50 files, 0 refused (same) |
| lint `S/edg-backend2/l2-emit` | 6 files clean |
| auditor's `A/v` plants `frst0_plant`, `frst_plant` with `frst.c`'s map | refused at L54; `frst.c`, `first.c`, `thr2.c` as emitted clean |
The full `test_lint_viper.py` was NOT run by me (edg-backend2's run on l2 does not hold this repair).

## For the orchestrator: a fault the audit did not name (the tool's text is right; a gap of the net)
In `leaf_bare`'s `g` (`cerastes_forall(x_pos, p, n) && cerastes_reads_range(p, n)`), replacing the row's `false` by the range test of the atom that stands AFTER the quantifier lints clean (`lint_vpr`, run). `method_leaf_sites` takes every atom of the method, without clause order. Item 11 (5) says "a site of the method", so the rule's text is met, but no line of "What the lint cannot check" names it, unless "a consequent not true ... in another spelling" is read to cover it, and I found no carrier: no test with `permission` has an atom after the quantifier that would cover its read (textual scan of tests and doc examples).
The scalar form is the same and older: the lint of `S/base-wt` admits the later atom's test and also `(0 == 0)` on a scalar `false` row (run; emitted with the `silicon_timeout` hook, `S/lint-owner3/emit/later.vpr`): scalar rows' consequents were never judged.
What I would do: one limit line, "*Of a framing row:* which of the method's sites stand before the quantifier (a site of a later clause is admitted)", and one must-fail (test-mutator's file; draft, NOT run):
    void late(const struct P *p, int n)
        CERASTES_REQUIRES(0 <= n)
        CERASTES_REQUIRES(cerastes_forall(x_pos, p, n)) // <- permission
        CERASTES_REQUIRES(cerastes_reads_range(p, n))
    { (void)p; (void)n; }
It carries only if Silicon, with the plant, reports no `permission` at that line (the auditor saw that for a tautology on `frst`; for this spelling not run).
