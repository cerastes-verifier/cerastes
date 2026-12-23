# lint-owner (a test-mutator instance), M4.7 session 3: the lint for contract types (Part B)

Read first: `$S/briefings/common.md`, `$S/briefings/part-b.md`, record 0076 item 5 ("The trusted method's contract is the dispatcher's without `fp != NULL`, clause for clause ... the lint compares the two") and item 8; `$W/internal/notes/m4.7.md` (every line that says
"lint"); session 2's `$W/internal/pending/m4.7/s2/lint-owner-b-report-1.md`, `-c-report-1.md`, `-c-report-2.md`, `-d-report-1.md`. Role `lint-owner`: report `$S/lint-owner-report-<k>.md`, state `$S/lint-owner-state.md`, scratch `$S/lint-owner/`. Your files:
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py` (edit them in the tree: Commit 3, which comes first, is cut without them).

**The task.** Today the comment `C/C++ contract type` on the two methods of a function type switches the lint's clause rule off for that method (`scripts/lint_viper.py` near 22165 and 22586): a hole the moment a contract type reaches a real program, since `fnptr_ext_<k>`'s `ensures` are
assumed. Replace the switch by a rule that reads the clauses: positively identify both methods of K; the trusted method's clauses equal the dispatcher's, clause for clause, without `fp != NULL` and with item 8's implicit atoms a set of its own; the facts that a clause of the type
brings are held to the same rules as those of any method without a body (0037, 0052 item 2a, 0054 item 2, 0055: what the lint already checks for a declared-only function must hold for `fnptr_ext_<k>` with a contract); a plain type's two methods have no clause (as now); the comment is no longer trusted for anything but its text. If the
Viper text does not say something the rule needs, say what mark `src/vir/lower.cpp` should write (the il-analyst writes it; propose the exact text); do not weaken the rule.
**Material:** the VIR self-test's contract-type cases (`src/viper/selftest_cases75.inc`; write the files with `$W/build/cerastes-vir-selftest <dir>`): they have contracted types already. Real programs come when Part B's reader is built; I tell you.
**Tests:** a passing and a failing unit for each rule in `test_lint_viper.py`; `lint_mutate.py`'s mutants of the two methods killed (a clause dropped from one, changed in one, added to the trusted one, `fp != NULL` moved, an implicit atom twice). Run `test_lint_viper.py`, `test_lint_mutate.py` and `test_viper_tokens.py` once at the end, `CERASTES_JOBS=1`, `nice -n 19`
(your share: 1 run). The base lint is the oracle for everything that is no contract type: no file it accepts today may be refused (run it over the self-test's output; the regenerated corpus comes later).
Report 1: the rules, their tests, what they cannot see.
