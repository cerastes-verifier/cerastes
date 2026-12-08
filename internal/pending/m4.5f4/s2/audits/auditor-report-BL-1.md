# Audit BL round 1 (the lint for Part B, record 0071 item 14) — saved by the orchestrator from the hand-back (condensed)

Snapshot 27e15040 over dcaed298; ~30 of 45 minutes; all output /tmp/claude-1000/auditBL/. Lint run from a
byte-identical copy of the snapshot's scripts/ with links to the worktree's build/tools (the briefing's command
fails: the snapshot has no build/tools/viper-tokens.jar and the token check is mandatory). Silicon with the harness's
options (`--exhaleMode=2`), one run at a time.

**Verdict: no blocking finding.** No lint-clean Viper verifies a wrong program.

- **SF1.** The lint admits list `fold`/`unfold` forms (guarded unfolds, a written fold, a fold on demand) inside a
  `while`, which the encoder cannot emit in Part B (the b2 binary rejects every such program: loops dereferencing a
  node `unsupported_statement ... Part C`; any allocating loop in a list program `internal_inconsistency ... Part
  C`). atk2b/atk2c (lint clean) still fail in Silicon at the back-edge PL row; atk2d (a fold on demand in a body) is
  lint clean under the pre-diff lint too: not new with this diff, but the diff adds three forms. Record 0070's loop
  rules carry the weight (`loop_has_fold`, lint_viper.py:6448; exactly one token row and one PL row at the back edge,
  :6687-6706). The docstring (:256, "Not here until Commit 3") reads as if list loops were refused. Decide: refuse
  list fold/unfold inside a `while` until Part C, or record the reliance and add twins (atk2b/atk2c).
- **N1.** The new forms resist leak laundering only through three older adjacency rules (only leak rows between
  `label l_end` and the brace, record 0067 item 15; the predicate-loop back edge :6687-6693; the ordinary-loop back
  edge :6326-6336); atk1a/atk1b refused, atk1c (a written fold before `label l_end`) lint clean, Silicon still reports
  the leak. Worth a comment at `lint_list_blocks`.
- **N2.** Row presence of a written fold is not a lint rule (by design, :5596-5597): all 12 rows of a written fold
  deleted from `own_list_null_below_fold_value_unset.c`'s Viper: lint clean, Silicon `fold.failed` (internal, a
  cerastes bug report), fail closed but the user category (`uninitialized`) lost. Not determined whether
  `viper_mutate.py` kills each deleted row of a written fold.
- **N3.** The written fold's held row is compared through `norm_viper` (whitespace and grouping parentheses
  dropped): S3/S5 spellings lint clean; same meaning; the guard, the null step and the unfold's row are exact.
- **N4.** `test_every_mutant_is_refused_for_its_reason` (test_lint_viper.py:25351-25357) accepts the fragment
  anywhere in the file's problems and asserts no minimum count; no vacuous pass found.
- **N5 (encoder, outside the audit).** `loop_int.c` (a loop that only allocates an `int`, in a file that declares a
  list type) is answered with an internal inconsistency (exit 3), not a diagnostic. Fail closed; invariant 3.
- **Attacks:** leak laundering (atk1a/b refused; atk1c clean but Silicon errs); 49 mutants of `list_written.vpr`
  (guard weakened G1-G17, guard body, after-guard, written unfold W1-W7, other arguments, written fold F1-F15, null
  step, amounts, other statements naming `PL_`): all refused at the mutated lines; placement and map mutants: all
  refused; guarded unfolds inserted over every pointer at every boundary of four wrong programs: lint clean, Silicon
  still reports each program's own error.
- **Reproduced:** fixtures byte-identical to the emitter's self-test output (4252/955/0); 224 guarded unfolds over
  the 120 own_list files, lint clean; 7 listpb self-test files lint clean; eight Part B tests (c23) give their
  `expect:` verdicts and lint clean; twins 10 tests OK (23 + 30 mutants); teeth: 6 of 7 weakened checks caught, the
  survivor redundant. **Not reproduced:** the full lint test files; "8990 clean" beyond 120; "54 clean" (build/vpr
  overwritten).
