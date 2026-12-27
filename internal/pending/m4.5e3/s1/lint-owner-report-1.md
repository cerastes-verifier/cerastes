# lint-owner, session 1, briefing 1: T-L's reading and the hardening's design

The table, the plan of the hardening and the questions: `build/m4.5e3/s1/t-l.md`. Forms: `lint-owner/forms.md`. No script of W edited.

## Result
- Every rule that reads a trigger or a ghost name is listed (t-l §1). One fail-open skip is reachable today: `quantifier_tie_problem`
  passes a row whose index it cannot read (16594). The ghost declaration rule checks the prefix only (17465).
- H2 and H3 confirmed by probe: ten fragments admitted (`lint-owner/probe_holes.out`); at file level most body-read mutants lint
  clean (38 of 51 read off its trigger, 25 of 33 read over another root; battery at the base).
- The proposed closure rule (R2), the one-suffix rule (R3), the refused unreadable index (R4) and the ghost name grammar (R5) each admit
  every occurrence in the 17738-file baseline, as counted by scripts that restate the rule (`closure.py`, `names.py`). **The rules
  themselves are not written, so the lint under them has not been run over anything.**
- `witness_entries` and `lint_quantified_rows` need no edit; M4.5e1f's lint hunks are in other functions.
- A `__wf` row cannot be aligned with its clause (exactly one candidate for 3424 of 8327 rows).
- Leaf table: 574 (file, type) pairs in 539 files have neither leaf rows nor `alloc_struct_`.

## For the orchestrator (t-l §6.6)
1. `D && false` lints clean in every `assert`/`invariant`/wf-`assert` mutant (46) and the corpus itself writes `&& false`: no shape rule.
   By T-L's table this is a blocking outcome: a decision is needed (my proposal: record it as a limit, with the wf row's state and the
   shifted tie slot).
2. R2 is item 11 (2) read as "every address term naming a binder", with the framing-slot form for `__wf` rows.
3. Binder-free reads inside a body: one shape in the corpus; other lowering shapes unconfirmed; ask il-analyst-L before a rule.
4. T-L's third outcome (leaf names on the head line) looks needed from session 2.

## Ran
Base `quantifier_problem` on hand fragments; `lint_vpr` through `S/tools/lint_battery.py` on 8 fixtures and 21 corpus files (2 jobs);
parsing scripts over `S/base/vpr` (`forms.py`, `names.py`, `closure.py`, `leaves.py`, `mkforms.py`, all in `lint-owner/`).
## Not run
The lint's test scripts, the corpus lint, the token check, any Silicon or front end. No `counsel` call (0 of 3).
The briefing took about 38 minutes, about half of them waiting for the baseline's regeneration.
