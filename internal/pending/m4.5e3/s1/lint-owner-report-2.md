# lint-owner, session 1, briefing 2: the hardening of the lint on today's text

**FINAL (06:23Z): `scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py` and `scripts/testdata/fq/` are final; the snapshot for Audit L can be
cut.**  I edit none of them again.  sha256 (first 16): lint_viper `148cde23eca3dd39`, lint_mutate `706b25dafc30c290`, test_lint_viper `67059dbcc0b211c9`,
test_lint_mutate `35e1798aeba36e57`; testdata/fq: README `7d45efd84abb70e8`, forall_max_index.vpr `a881a8e7e6ddd906` (.map `cbd3cea1cfae0839`),
forall_invariant_unframed_read.vpr `37e0090adf55ba39` (.map `385c8a4c81dae95f`).

`S` = `W/build/m4.5e3/s1`, `L` = `S/lint-owner`.  Files changed: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`,
`scripts/test_lint_mutate.py`, `scripts/testdata/fq/` (new), `S/tools/lint_battery.py`.  Nothing else; no commit.

## The two items for the orchestrator: both SETTLED (its message, during this run)

**A: into item 11's "cannot check" list; test-mutator shows the carrier; the pinned listed admission stays.  B: yes, as built; the record is reworded;
F3 adds the global's root with its trigger form (session 4).**  The `D-and-false` survivor and the two changed fixtures: agreed.  As first written:

**A. One survivor on no line of item 11's "cannot check" list: two classes of ONE root read at each other's binder.**  `a[i] <= a[i + 1]`: triggers
`loc(block_of(a), q0)` and `loc(block_of(a), q1)`; a body read moved from `q0` to `q1` is a trigger term of the clause and names one binder, so item 11 (2)
admits it.  Battery: `read-binder-crossed` 4 of 13 pass (9 of 13 passed at the base).  It is a wrong clause if the lowering made it, so by item 11's own
sentence it needs a carrier (a must-fail test with two classes of one root) or a line in the list.  No shape rule closes it cheaply: "every trigger term has
a field read in its quantifier" is false on 2,310 `assert`, 249 `invariant` and 11 `requires` lines of the corpora (`L/everybinder.py`).  Pinned as
`test_listed_admission_two_classes_of_one_root_read_at_each_others_binder`; `fq-read-crossed` is generated only over two roots.

**B. The field rule is scoped to the roots a user quantifier triggers on, narrower than the briefing's "one method, every root".**
No corpus file refutes the wide rule (all three corpora lint clean under it), but six hand-written tests of the lint do, and they pin no weakness item 11
closes (bar perhaps the last): `MemoryModelTests` `test_a_field_flag_after_the_write_of_another_cell_or_type_is_a_problem`,
`test_an_altered_allocation_contract_is_a_problem`, `test_the_local_flag_rule_is_unchanged_by_the_field_form`; `GhostRefTests`
`test_an_entry_snapshot_of_anything_else_is_a_problem`, `test_the_allowed_entry_values`; `GhostValueTests`
`test_a_cell_read_names_an_integer_field_a_variable_base_and_an_integer_index_in_all_three_lines`.  They read one variable `x` at several cell types.
As built: in a declaration, for each X of a trigger term `loc(block_of(X), q<j>)`, every `.v_T`/`.d_T` at `loc(block_of(X), e)` or at `X`, on every
line, names one T.  Every body-read mutant of the battery is still refused (`read-field-swapped` 51 of 51; 23 of 51 at the base).  To go back to the wide
rule: in `lint_root_fields` drop `if not roots: continue` and `or direct.group("x") not in roots` (then the six tests need a decision).  The wide rule
also read `loc(GB_g(), e)`; no trigger is a global's today, so F3 has to add that root with its trigger form.

## What is built (record 0082 item 11)
- One trigger parser (`parse_trigger_term`, `trigger_terms`) and `parse_ghost_name`; the antecedent, tie, pf-framing readers refuse what they cannot read
  (R1), the tie rule refuses an index it cannot read (R4, the reachable hole).
- `address_term_problem` replaces `computed_loc_problem`: every application naming a binder is a trigger term, or `block_of`/`offset_of`/`len`/`old`/a
  prelude operator function, or in `__wf` the framing slot `loc(block_of(X), q)`; `let`, `exists`, `unfolding` and the like are refused.
- Binder-free receivers: `X`; `loc(block_of(X), offset_of(X) + E)`; in `assert` rows only `loc(GB_g(), 0)` and `loc(member(..), <literal>)`.  Positive
  fixtures name the `lower.cpp` writers (`cell_value` over `place_of`, `elem_slot`, `global_ref`, `member_ref`, `bound_args`).
- R5: ghost names parsed in the domain rule and in `WfContext.hvq`; a row's ghosts are its method's own parsed names.
- Literal `false`: refused in any antecedent and in any condition before a quantifier; admitted only on an `invariant` line whose entry run AND body-end run
  hold the covering row (two forms).  Literal `true` as a whole consequent refused.  A guarded `bool` read's `? .. : false` is admitted (tested).  A
  program's own `false && a[i]` is refused (the front end does not fold it: edg-backend); record 0082 says an exception is made by source line.
- `loop_framing_runs` (a refactor of `loop_clause_scopes`, same output).  `lint_quantified_rows` and `witness_entries` not edited.
- `lint_mutate.py`: 14 `fq-` classes before `"loop-test-dropped"`, `FQ_CLASSES` by prefix.

## Existing expectations changed (name each)
1. `WfQuantifierTests.test_a_class_read_in_both_states_has_one_trigger_set_per_state`: the clean row `obl="true"` is now `obl="(q0 >= 0)"` (it pinned a
   literal `true` consequent).
2. `GhostDomainTests.lines` and `..._two_methods_of_one_domain_each_is_clean`: the fixture formals `v_a`, `v_b` are now `a`, `b` (the fixtures' ghosts
   `hvq_m__1__a_pre`, `hvq_m__2__b_pre` named a root that is no formal: H6).  The expectations are unchanged.

## The carriers (battery `S/tools/lint_battery.py`, 21 corpus files; `L/battery-hard.md`, `L/battery-summary.txt`)
| limit of the list (today's text) | mutant | passes the hardened lint |
|---|---|---|
| a tie (b)'s slot shifted | `fact-b-slot-shifted` | 10 of 10 |
| a `__wf` row's ghost has the clause's state | `wf-row-state-swapped` (trigger and body together) | 2 of 3 |
| a binder-free read's root | `free-root-swapped` (`assert`, `invariant`, `__wf` framing rows) | 6 of 6 |
| a false guard in another spelling | `D-false-spelled` (`&& (0 == 1)`) | 44 of 76 |
| a true consequent in another spelling | `E-true-spelled` (`(0 == 0)`) | 62 of 75 |
| a program's own `false` | none: the lint refuses legal text; the carrier is a test with such a program | - |
| (not on the list: item A) | `read-binder-crossed` over one root | 4 of 13 |
Test-mutator plants each fault and finds the must-fail test that turns red.

The other survivors are equivalent texts: `D-and-false` 1 (a second `false` on the covered flag row), `set-dropped` 1 (one state's trigger set of an
`assert` row: triggers restrict instantiation only).  Base against hardened, per class: `L/battery-summary.txt` (body reads: 25 to 38 of each class passed
at the base, 0 now; `D-and-false` 46, now 1; `E-true-literal` 62, now 0; `wf-slot-root-swapped` 5, now 0; `ghost-swapped-in-body` 2, now 0).

## M4.5e1f (the coordinator's message)
- The merge `git merge-file -p` of W's `lint_viper.py`, `1d95a36f9e`'s (the merge base) and e1f's `87a88f54dc` is clean (exit 0): `L/merged/scripts/`.
  Merged, it needs record 0081 beside ours; `L/merged/internal/decisions` links both sets.
- My rules read only the `src` that `_lint_vpr_once` hands down, never the raw text, so they read e1f's view.  Their least `inhale` binds `k`, which no rule
  of mine reads.  (`lint_mutate`'s `fq_mutants` reads raw lines, as the tool does; its patterns are `q<j>` quantifiers only.)
- Third corpus `g1/vpr`, `g1/st`: 0 refused (see "Runs").

## Runs
All on this workstation, on the FINAL files (the checksums above; `lint_viper.py` last written 05:55:20Z, `lint_mutate.py` 05:55:30Z, `test_lint_viper.py`
05:53Z, `test_lint_mutate.py` 05:37Z; no file changed after a run below started on it; the checksums read at 06:22Z and at 06:27Z agree).

| run | on | result | log in `L` |
|---|---|---|---|
| hardened lint, `S/base/vpr` | `148cde23eca3dd39` | 17738 files clean, 0 refused | `lint-vpr-2.log` |
| hardened lint, `S/base/st` | same | 5615 files, 0 refused; the one "problem" is that the directory has no MANIFEST | `lint-st-2.log` |
| merged lint, e1f's `g1/vpr` | the merge of the same file with e1f's | 17894 files clean, 0 refused (token check included) | `lint-g1-vpr.log` |
| merged lint, e1f's `g1/st` | same | 5691 files, 0 refused; the one "problem" is the missing MANIFEST | `lint-g1-st.log` |
| `test_lint_viper.py`, 8 shards | started 05:55:42Z | 3235 tests, 8 shards OK | `tlv/` |
| `test_lint_mutate.py`, 4 shards | started 06:03:56Z | 45 classes, 199 tests, 4 shards OK | `tlm/` |
| `test_viper_tokens.py` | after those | 126 tests OK, 1 skipped | `test_viper_tokens.log` |
| `lint_mutate.py`, the 14 `fq-` classes, `--expect-refused` | 19 of the battery's 21 files, `--max-per-class 20` | no clean mutant; every class has mutants | `fq-mutate.log` |

The base lint of e1f's corpora was not run: with 0 refused by the merged lint there is nothing to compare.  An uncapped `fq-mutate` run over all 21
files hit its 15-minute limit and gave no result; the capped run above replaced it.  An earlier shard run (before the field rule was scoped and the
two fixtures were renamed) had 10 FAIL lines: the six tests of item B (one with two subtests) and three `GhostDomainTests`.

## Not run
The full check, `check.sh`, any Silicon or front end, `lint_mutate` over a whole corpus.  No `counsel` call (0 of 3).
