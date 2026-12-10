# lint-owner #3, M4.5f3 session 1: the sequence rules against A3's real Viper; the lint's tests before Commit 1

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent; your share: 1 verifier run, plus the lint's
own `java` per lint run; a lint over a whole regeneration uses `-j` workers: keep it at `-j 4`); `build/m4.5f3/s1/
briefings/lint-owner-1.md` and `lint-owner-2.md` (your role, files, the rules SQ1 to SQ6 and the answers); your
predecessor's `build/m4.5f3/s1/lint-owner-report-2.md` and state file `build/m4.5f3/s1/lint-owner-state.md` (take it
over); record 0074 items 4, 6, 11 and 19 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`: item 11 now
lists the emitted shapes). Audit AL is reading your predecessor's rules on a snapshot (`refs/tmp/f3-al`) right now: a
change you make after it is read again, scoped to the change, so keep changes to what A3's real text needs.

**The work.** Part A is frozen (`build/m4.5f3/s1/frozen/a/`). The edg-backend is regenerating every kept Viper with
it into `build/m4.5f3/s1/a/vpr/` (the base's 9,974 files and about 140 new ones of the sequence tests) and the VIR
self-test into `build/m4.5f3/s1/a/selftest/`; I will tell you when both exist (wait for my message before you read
them). Then: (1) **the lint over both** (`scripts/lint_viper.py build/m4.5f3/s1/a/vpr` and the self-test's `.vpr`
files, `-j 4`): every file clean, the sequence programs included; each refusal of an emitted sequence shape is either
an encoder mistake (report it with the file and line: the il-analyst's or the edg-backend's to fix, not yours to admit)
or a rule that does not match the record's shape (fix the rule, positive identification, with its twin); confirm the
lint-owner #2's open points (the `pf_`/`pg_` heads are one line; a `pf_` `__wf` method's formals and `res`; the
nested applications; `sq_empty()` as the guarded default). (2) **The token corpus test:**
`CERASTES_TOKEN_CORPUS=build/m4.5f3/s1/a/vpr:build/m4.5f3/s1/a/selftest python3 scripts/test_viper_tokens.py
AllowListTests.test_the_corpus_of_the_table` (check the variable's exact form in the test) passes with the four new
tokens used. (3) **The lint's tests, once each, after your last change:** `scripts/test_lint_viper.py` (the whole
file: about 16 minutes), `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`. Report as
`lint-owner-report-3.md`: the lint's result over both trees (files, problems, each problem's cause), every rule
change with its twin, the three test runs' counts.
