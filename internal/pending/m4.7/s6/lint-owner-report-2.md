# lint-owner, report 2: Part L in the lint (record 0076 item 22), audit L's points included; and audit K's S5

**Outcome: built, audit L's items 1 and 6 closed, proof green.** Two patches:
- `$S/part-k2b.patch` (S5: one test, `test_lint_viper.py`, against refs/tmp/m4.7-s6-k2). The mutant it names fails it [R].
- `$S/part-l-lint.patch`, against that state (snapshot + k2b). It **replaces** the one the auditor read. `git apply`
  on those four files gives W's files byte for byte [R]. It adds `scripts/testdata/q76_pairs/` (26 files, 612 K),
  a new directory that no briefing lists: emitted Viper for the two suites.

## The rule
`lint_instance_lists`: for a clause list of two or more instances, before each call and each exit (landings too) stand
exactly the rows rebuilt from the contract, once, with no held or pair row of the same values beside them: separation
rows of each place against each instance, held or counted rows, liveness, pair rows (strict; node order; weak only for
two different nullable user predicates alone), and the two counted leak rows. The counted row is accepted nowhere else
outside a loop. Map entries and the counted texts are checked. `lint_place_lists`/`lint_place_rows` admit two places.
`lint_pg_applications` admits a getter's guard that names a place's value beside a plain pointer.
`lint_mutate.py`: classes `pair-*` (11).

## Audit L
- **Item 1, closed.** The cell-shape rule runs at every call. `cell2/*.vpr` and `cell/two__cell.vpr` are refused with
  item 15's message. [R]
- **The open question: yes, the patch skipped a rule.** `lint_predicates`' held-row rule judged each plain argument
  (a formal, result, local or `null`; a list predicate's depth-1 link). The counted row replaces the second held row
  and is taken out of that rule, so the second argument's shape was not judged. It is now, for every plain instance
  at a call.
- **Item 6, closed.** At a return every value is the clause's own text (`res` as written); no row is taken on its
  own word.
- Each has a test and a class (`pair-call-cell`, `pair-call-argument`, `pair-result-term`).
- The auditor's 303 mutants: 299 refused; the 4 accepted are `d1_pos`'s loop rows (its item 5, older, not touched).
  His 16 probe files: clean. [R]

## Proof, on the final code [R: `lint-owner/l/final.txt`; the four files are unchanged since]
- `l1/st`: 5,197 files clean. `l1/vpr`: 15,444 files clean.
- Part L's C tests through the hook (`frozen/l1`): 28 files written, 28 clean.
- `test_lint_viper.py`: 2,895 tests OK, in 6 shards. `test_lint_mutate.py`: 135 OK. `test_viper_tokens.py`: 121 OK
  (1 skip). `test_lintcmp.py`: 13 OK.
- `lint_mutate` classes over the fixtures: every mutant refused.
- Against `base/` (with the first version of the patch, not repeated): the only refusals were files whose rows Part L
  changes; in `base/vpr` exactly the 30 files of 15 programs.

## Limits, for your decision (all fail closed for emitted files; they are what a changed file could slip past)
1. A list whose instance over a name stands beside that name's block site is not judged for rows: `lint_predicates`
   refuses it anyway (record 0073 item 4), and an existing test wants that one problem only.
2. A getter guard in call and return rows may name the place's value where the method or a callee has a two-instance
   list with a place of that predicate. That is as loose as the rule already is for locals.
3. In `f__wf`'s guard row, two places' values may stand as the same ghost.
4. A loop's instance rows can still be dropped unseen (audit item 5, older): notes.

## Not run
`check.sh`; C tests through Silicon (the lint needs none).

My processes are stopped [R: `ps`, 04:06Z]. My context is large (I estimate past 300k tokens): brief a fresh instance
for further work.
