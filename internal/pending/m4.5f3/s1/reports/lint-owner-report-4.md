# lint-owner report 4 (M4.5f3 session 1: audit A2r, should-fix 1)

2026-12-10 ~21:50 UTC. Marks [R] read/run this session. Nothing committed; no process of mine left running.

## Outcome

The regression is closed. My S2 fix skipped every `__wf` `requires` that held an `hva_` WORD; it now skips only a clause that APPLIES an `hva_` ghost function declared in the file (the dispatcher's test), and a new rule refuses a formal or result named `hva_*`. All the auditor's refused probes are refused, x3 and the real files are clean, and every check below is green.

## The change (scripts/lint_viper.py only, plus its tests)

1. `lint_wf_sequence_ranges`: `hva_names` = the `hva_` functions of the file's ghost domains (`ghost_function_types`), `hva_applied` = `(?<![\w$'])(?:names)\s*\(` exactly as `hva_re` in `classify_quantified_lines` (:13687). Skip only when it matches; every other `requires` that mentions a `Seq[Int]` formal or a `sq_` identifier is the own range line or refused. `HVA_WORD_RE` removed (unused). Docstring and message say "applies no `hva_` ghost function of the file".
2. New `lint_hva_formal_names` (called after `lint_wf_sequence_ranges`): the formals of every function, method and predicate and the results of a method must not start with `hva_` ("the encoder names a formal `p_<name>__<k>`"). Checked first: no emitted file has one: the lint over `build/m4.5f3/s1/a2/vpr` is clean with the rule on [R].

## Probes (`build/m4.5f3/s1/audit-a2r/v/`) [R]

Refused now: w05b, w05c, w05d, w05e, x1, x2, y1 to y4 (each at the function's and the `__wf` head by the name rule; w05b, w05d, w05e also at the range line by the range rules; y5, w01, w02, w10 to w12 as before). Clean: c00, x3 is refused at its range line as `p_s__0` [0,0] (as the auditor says), w09 (`requires false`: the known S9 admission), w13, w14. The w07* probes fail the token check on the probe's own layout (as the auditor's wrapped-layout files do), not this change.

## Twins (SequenceTests, now 42 tests)

`test_a_formal_named_hva_is_refused_in_a_function_and_its_definition_check` (renamed `s`, renamed `res`, an ordinary method's formal and result, an ordinary `__wf`'s formal, a predicate's formal; look-alike names clean; the domain's ghost function name no formal) and `test_an_hva_word_that_is_no_application_does_not_excuse_a_requires` (w05b/w05d ranges refused at the range line with the formal renamed, w05c conjunct, y2 to y4 false fact with a renamed formal, an `hva_` function no domain declares, a declared ghost's name with no parenthesis, an `hvq_` ghost application, the x3 control). One existing test's fragment follows the reworded message.

## Source mutation, rerun on the change [R: lint-owner/srcmut2.py, srcmut3.out]

57 mutants of `lint_viper.py` against the real SequenceTests: **56 KILLED, 0 SURVIVED, 1 SKIP** (the SKIP is the obsolete `comments stay`). 10 new for this change: skip on any `hva_` word, skip on any ghost function (hvq_ too), application without parenthesis, name rule not called, name rule dropping functions / methods / predicates / results, the prefix loosened two ways. Two survivors of the first run (the last two: skip by any ghost function, application without parenthesis) were closed by the hvq_ and no-parenthesis twins.

## Corpus and tests, once each after the last change [R]

- `lint_viper.py build/m4.5f3/s1/a2/vpr`: 10118 files clean. `lint_viper.py build/m4.5f3/s1/a2/selftest/*.vpr`: 4361 files clean.
- `CERASTES_TOKEN_CORPUS=build/m4.5f3/s1/a2/vpr:build/m4.5f3/s1/a2/selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table`: OK.
- `scripts/test_lint_viper.py`: 2101 tests OK (2099 before; the file diff against HEAD is additions only). `scripts/test_viper_tokens.py`: 118 OK, 1 skipped (the corpus test, run above). `scripts/test_lint_mutate.py`: 59 OK.

Files changed this round: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`. Backups of the pre-round files: `lint-owner/lint_viper.before_a2r.py`, `test_lint_viper.before_a2r.py`. State: `build/m4.5f3/s1/lint-owner-state.md`.
