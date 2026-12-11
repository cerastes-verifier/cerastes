# lint-owner (a fresh instance), M4.5f3 session 3: the lint and Part G's Viper (ghost locals, item 17's held row)

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent; **your share: 1 verifier run**: the lint's own
`java`); your session 2 predecessor's briefing `internal/pending/m4.5f3/s2/briefings/lint-owner-b.md` (your role and
files), its state `internal/pending/m4.5f3/s2/state/lint-owner-state.md` and report
`internal/pending/m4.5f3/s2/reports/lint-owner-report-3.md` (Part B's rules); record 0074 items 11, 15, 17 and **19**
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`), and record 0067 (the lint). Item 19 says: "a lemma's
method and call, a ghost local and its assignment are an ordinary method's, call's, local's and assignment's", and the
bracket gate admits `Seq[Int]` "in a declaration".

**Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests (`scripts/test_lint_viper.py`,
`scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`) and their testdata (`scripts/testdata/`). Role name
`lint-owner`: reports `build/m4.5f3/s3/lint-owner-report-<k>.md`, state `build/m4.5f3/s3/lint-owner-state.md` (new).

**Why now:** Part G (ghost locals, record 0074 items 13, 15, 17) makes the encoder write Viper the lint refuses today
(`lint_viper.py` about lines 316 and 16859 say a ghost local "is Part G's and stays refused"). The il-analyst's report
`build/m4.5f3/s3/il-analyst-report-2.md`, section "Exact Viper shapes for the lint-owner", lists them, with one emitted
`.vpr`/`.map` per shape in `build/m4.5f3/s3/il-analyst/examples/` and the 26 self-test outputs in
`build/m4.5f3/s3/il-analyst/st4/ghost_*` (the lint finds 19 problems there, all in the sequence and getter files):
1. a ghost `Int` local: an ordinary `var` and assignment (clean today);
2. a ghost `Seq[Int]` local: `var v_g__1: Seq[Int]` at the method's top, assignments of prelude applications
   (`v_g__1 := sq_empty()`, `v_g__1 := sq_cat(v_g__1, sq_one(1))`): the declaration is refused by the bracket rule;
3. a loop's automatic invariant for a sequence ghost: `invariant sq_in(v_g__1, lo, hi)` (mapped `internal`, ids
   `invariant.not.established` and `invariant.not.preserved`); an `Int` ghost's is the usual range invariant;
4. a user invariant naming a ghost: the ordinary clause shapes (`sq_len(v_g__1) == v_i__0`);
5. item 17, a getter in a `check` or a ghost initializer or assignment: `assert perm(P(v_n)) > none` (mapped
   `permission`), then the application guarded as `(perm(P(v_n)) > none) ? pg_g(v_n) : sq_empty()` standing in an
   assignment's right-hand side or a `check`'s assertion; the lint refuses the `> none` guard (it expects an equality
   with a held pointer) and the application in an assignment's right-hand side. The il-analyst offers another guard
   or none (one line in `lower.cpp`'s `apply_check_getter`): **if a different emitted shape is safer to identify
   positively, say which and why before you write rules for this one**; the orchestrator relays it.

**The work:** rules for exactly these shapes, each **positive identification** (a `Seq[Int]` `var` only at a method's
top and only assigned prelude applications, ghost locals and integer arithmetic the encoder writes; the `sq_in`
invariant only with the type's exact bounds on a `Seq[Int]` local; item 17's row and guarded application only as
written, over a held instance), each with its mutation battery in the tests and fixture pairs under
`scripts/testdata/` from the emitted examples (not hand-written shapes the encoder does not write). Then run the lint's
three test files and both lint commands over the 26 `ghost_*` self-test outputs and the examples (0 refused). A shape
you cannot admit without widening an older rule is a question, not a rule: report it. Run a differential against the
base lint on the base's Viper (`build/m4.5f3/s3/base/vpr`, the base lint `git show 6cbd327f:scripts/lint_viper.py`):
no file the base lint refused may become admitted except the new shapes (session 2's process note 3).

Hand back with `lint-owner-report-1.md`. Later: the C tests' emitted Viper (the test-mutator's ~74 files) through the
lint, on a frozen build the orchestrator names.
