# lint-owner (a fresh instance, a test-mutator), M4.5f3 session 4: the lint and Part L's Viper (lemmas)

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; **your share: 1 verifier run**: the lint's own
`java`); your session 3 predecessor's briefing `internal/pending/m4.5f3/s3/briefings/lint-owner-g.md` (your role, files,
method), its state `internal/pending/m4.5f3/s3/state/lint-owner-state.md` and its last report
`internal/pending/m4.5f3/s3/reports/lint-owner-report-4.md`; record 0074 items 11, 15 to 17 and **19**
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`; item 16 "Settled before Part L's code (session 4)" (g): a
lemma's method keeps the `f_` prefix; the lint refuses `decreases _` on a method with a body), and record 0067 (the
lint). Item 19: "a lemma's method and call, a ghost local and its assignment are an ordinary method's, call's, local's
and assignment's"; the bracket gate admits `Seq[Int]` "in a declaration".

**Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests (`scripts/test_lint_viper.py`,
`scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`) and testdata (`scripts/testdata/`). Reports
`build/m4.5f3/s4/lint-owner-report-<k>.md`, state `build/m4.5f3/s4/lint-owner-state.md`; scratch
`build/m4.5f3/s4/lint-owner/`.

**Why now:** Part L (lemmas, record 0074 items 16 to 18) makes the encoder write Viper the lint refuses: today
`python3 scripts/lint_viper.py build/m4.5f3/s4/il-analyst-l2/lemma-vpr/*.vpr` reports **80 problems in 25 files** (the
orchestrator ran it): `Seq[Int]` method formals and locals (the bracket rule: "`[`: an inhale-exhale assertion"), a
lemma body's sequence local copied from a sequence parameter ("the value `p_a__0` of a ghost local ... the value is int,
the local is seq"), and `requires sq_in(p, lo, hi)` in a lemma's method and its `__wf` method ("states the range of a
sequence of a `pf_` or `pg_` function's definition check alone"). The il-analyst's list of the shapes:
`build/m4.5f3/s4/il-analyst-l2-report-2.md` §4 — a lemma's method `method f_<name>__<id>(p_a__0: Seq[Int], p_n__1: Ref)`;
first `requires sq_in(p_a__0, lo, hi)` per sequence parameter (in parameter order, beside the integer range lines),
then the pointer well-formedness lines and the user's clauses; `decreases` empty, `decreases sq_len(p_a__0)` or a
getter-length form; locals `var v_a__0: Seq[Int]`, copies `v_a__0 := p_a__0`, `v_rest__1 := sq_drop(v_a__0, 1)`; its
`__wf` method with the same `requires sq_in` line; a call `f_<name>__<id>(args)` preceded by `assert sq_in(<arg>, lo,
hi)` per sequence argument, then the callee's `requires` as asserts; a getter application as an argument inline as
`(perm(P_nodes__0(v)) > none) ? pg_node_values__2(v) : sq_empty()` (Part G's item 17 shape). Emitted examples: the 25
files of `build/m4.5f3/s4/il-analyst-l2/lemma-vpr/` (from the VIR self-test's lemma cases) and
`build/m4.5f3/s4/il-analyst-l2/out5/lemma_*.vpr`. The C tests' own Viper comes later (the reader's last half is being
built now; the orchestrator will give you its regeneration directory for a final pass).

**The work:** rules for exactly these shapes, each **positive identification** (a `Seq[Int]` formal and `requires
sq_in(p, lo, hi)` with the element type's exact bounds only on a method whose C function is a lemma, identified by
something the emitter writes, not by "any method"; tell the orchestrator what identifies a lemma's method in the Viper
and whether the encoder must write a marker for it (a comment line is one line in `lower.cpp`'s `function()`, today
`// C/C++ function `lem``): if positive identification needs one, say so before you write rules; a sequence local only
at the method's top, assigned only from a sequence parameter, prelude applications and the guarded getter shape; the
`assert sq_in` row only before a call of a lemma's method and only over that call's sequence argument; `decreases
sq_len(<sequence formal>)` only on a lemma's method), each with its mutation battery in the tests and fixture pairs
under `scripts/testdata/` from the emitted examples (not hand-written shapes the encoder does not write). A shape you
cannot admit without widening an older rule is a question, not a rule: report it. **Proofs:** the lint's three test
files pass; both lint commands report 0 problems over the lemma examples and over the VIR self-test outputs
(`build/cerastes-vir-selftest <dir>`: 4435 lowering cases); a differential against the base lint (`git show
3e70c9cc:scripts/lint_viper.py`) over the base's Viper (`build/m4.5f3/s4/base/vpr`) and the self-test outputs: **0 files
the new lint refuses that the base lint admits**, and every file the new lint admits that the base lint refused is a
lemma shape (list them). Report 1, then hand back (an audit reads your rules before Commit 6).
