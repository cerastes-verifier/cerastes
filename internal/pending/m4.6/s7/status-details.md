# M4.6 session 7 (2026-12-19): details behind the status entry

The orchestrator's state log (`build/m4.6/s7/orchestrator-state.md`, copied here as `orchestrator-state.md`) has every
step with its time. Reports: `ci/` (question 656), `g/` (question 654), `m/` (Part M), `l1/` (question 657), `mac/`
(the macOS diagnosis for session 8).

## Commits (branch `m4.6`)

| Commit | What | Audit rounds |
|---|---|---|
| `98316ff2` | question 656: the push and pull-request jobs in parts (`static` + `tests-K-of-4` per reference profile) | Audit CI PASS (3 should-fix, fixed), re-read CI2 PASS |
| `2b679a72` | question 654: the lint compares trusted rows with their grouping | Audit G: **BLOCKING against the claim, not the code** (a strict tightening; the three families and the views closed; the wider pass still accepts some regrouped composite clauses of declared functions' contracts on real output: open, handoff §8) |
| `0ef16977` | Commit 9, Part M: `main(int argc, char **argv)` as the entry (record 0075 item 17) | Audit M0 (pre-code) PASS 7 should-fix taken; Audit M PASS 3 should-fix fixed; re-read M2 PASS 2 fixed; re-read M3 PASS 1 pinned (third round); Audit ML (the lint rows) BLOCKING 1 fixed; re-reads ML2, ML3 PASS |
| `f7524d0b` | question 657: a held group beside a loop's place (record 0075 item 9) | Audit L1 PASS (5 should-fix: 2 reworded/listed, 1 case added, 1 test set, 1 limit listed); the lint's rule: Audit L1L PASS (5 lint-layer should-fix, not taken: every text they show accepted is refused by Silicon) |

## Questions

654, 655, 656 (session 6's open questions; the owner's answers (a), found in the main checkout's handoff); 657 (asked
with the question dialog at 05:43Z, answered (a) at about 13:00Z: the dialog blocked the session); 658 (asked in text,
answered (b) in minutes). All in `internal/questions.md`.

## Expectation corrections (question 160; new tests only, each with its reason in its header)

- Part M: `main_args_reject_decreases.c` (tag guessed `contract_on_main` -> `unsupported_expression`);
  `main_args_global_noreads.c` (a `lifetime` line removed: only `permission` printed); two re-registered as `lifetime`
  before any run (`main_args_pass_load.c`, `main_args_global_reload_other.c`, decision 8); five first-run source
  corrections, no `expect:` line changed (`main_args_globals*.c` unused variable, `main_args_cmp_*.c` own overflow).
- Question 657: the back-edge error at the loop's closing brace (two tests), `free_heap`, `read_past`,
  `wrong_postcondition`.
- Record 0075 item 17's text: the use row's category is `lifetime` (not `permission`); `argv[i][j]` fails
  `out-of-bounds` and `permission`; an `ensures` naming `argv` is `unsupported_annotation`.

## Deviations from the plan

- D1: Part M's backstop (`check.cpp`) edited by the il-analyst (the plan's §6 names edg-backend; the file is the
  il-analyst's by §7).
- D2: questions 654 and 656 (the owner's answers) built as their own commits before Commit 9; question 657 (the owner's
  answer) built after it.
- D3: forms refused with home M8 beyond record 0075 item 17's list (an array bound on `argv`, a default argument, a
  marker on a parameter or on `main`, a C `static main` with parameters, a non-`int` result, a bodiless `main` with
  another list, a measure, a predicate loop in the entry).
- D4: an `ensures` of `main` that holds an atom or names `argv`: refused, home M8.
- Part D (the pages and the tutorial) and the row's close were not started (the handoff's session 8, as question 645
  had them).

## Limits listed (all fail closed)

See `internal/notes/m8.md` "From M4.6 session 7" and record 0075 items 9 and 17: an `ensures` of the entry deeper than
the encoder's limit refused as naming `argv` (`main_args_reject_ensures_argc_deep.c`, a pre-approved flip for its
fixer); places through a loaded pointer or a global pointer beside a held group in a loop; a parameter's place lent to
a callee beside a literal; a wrong program's same-field store beside a group prints an internal check too; the checker
crash at about 205 nested levels (on the tip too); `argv` cannot be used outside `main`; the lint's site-7 hole
(question 654's remainder); the trusted pointer-identity contract (unsound before Part M; `m8.md`).

## Survivors and mutation evidence

Part M: `viper_mutate.py` over the must-fail tests (334 + 217 mutants); 41 unkilled groups tabled by test-mutator-m3: 12
killed by new twins, 29 argued (rows true in every C state, sibling-merged rows, one equivalent; groups 25 and 27's
reasons **inferred, not run**). Question 657: 114 snapshot mutants (`snapmut.py`): dropping the subtraction changes 36 of
38 verdicts.

## The full check

Not completed, stopped on the owner's word (2026-12-20 about 01:24Z). Local (8 jobs, 18:03Z): killed at 18:59Z by
Claude Code's memory reaper in the long tier (3,611 passed, 0 failed). Box (64 jobs, `--init`, 21:00Z to 01:24Z, load
1,750 to 2,800 from others' CI): 22,005 passed, 87 failed (all timeouts: 86 Silicon, one front end), 13 skipped, at
about 75% of the tests (`box-check-partial.log.gz`).
