# Carriers of the lint's limits (record 0082 item 11), today's text, frozen base `104d615009`

C = `S/test-mutator/carriers` (planted `.vpr`, `.out`, `plant.py`, `vac.py`, `verdict.py`). Verdicts: the harness's mapping (`viper_mutate.map_errors`) on Silicon's output,
(category @ C line). Planted line = line of the emitted `.vpr`. Every unplanted run of a draft or of the four guard files gave exactly its `expect:` lines.
L = `C/land/` (land-ready files). "existing" = a test in `tests/` today.

| limit | row kind | planted line (change) | test that turns red, its `expect:` | before -> after |
|---|---|---|---|---|
| tie slot +1 | `__wf` tie | `ptr_spec_wf_ties_wrong` c23 L481: `offset_of(p) - 1` -> `(offset_of(p) - 1) + 1` | existing `tests/memory/negative/ptr_spec_wf_ties_wrong.c` (`overflow @ L43`) | 5 overflows (expect lines) -> 4, L43 lost |
| tie slot +1 | `__wf` tie | tie draft L313 (`tie_last`) | L `forall_wf_tie.c` `verified` | verified -> `overflow @ L27`* |
| tie slot -1 | `__wf` tie | tie draft L291 (`tie_first`) | L `forall_wf_tie.c` `verified` (no existing carrier found) | verified -> `overflow @ L18`* |
| tie, other formal's ghost (slot kept) | `__wf` tie | tie draft L340 (`tie_formal`) | L `forall_wf_tie.c` `verified` | verified -> `overflow @ L36`* ; the lint ALSO refuses this one |
| tie, other formal's ghost and slot | `__wf` tie | tie draft L368 (`tie_formal_wrong`) | L `negative/forall_wf_tie_wrong.c` `overflow @ L18` | 1 overflow -> verified |
| `_pre` for `_post`, value and trigger | `__wf` obligation | state draft L163: all `..a__0_post(` -> `_pre(` | L `negative/forall_wf_state_wrong.c` `overflow @ L25` | reported -> lost |
| `_pre` for `_post`, a guard's scalar ghost | `__wf` framing | state draft L185: `hv_e0_post` -> `hv_e0_pre` | same file, `permission @ L33` | reported -> lost (file verifies) |
| `_pre` for `_post`, trigger only | `__wf` framing, no ghost in the condition | root draft L259: `{ ..a__0_post(q0) }` -> `_pre` | **none, and none can be written: no verdict depends on it** | no change |
| binder-free root | method clause and return row | root draft L77, L103: `a[res]` -> `b[res]` | L `negative/forall_unindexed_root_wrong.c` `postcondition @ L24` | 1 -> verified |
| binder-free root | loop invariant rows | root draft L202-204: `a[m]` -> `b[m]` | L `negative/forall_unindexed_root_loop_wrong.c` `invariant-preserved` (see note) | 1 -> verified |
| `D && (0 == 1)` | framing | `array_rows_forall_beside_unframed` L87 | existing `negative/` test of that name, `permission @ L14` | 1 -> verified |
| `D && (0 == 1)` | flag | `forall_check_local_unwritten` L67 | existing, `uninitialized @ L21` | 1 -> `check @ L21` (other category) |
| `D && (0 == 1)` | obligation | `forall_site_overflow` L82 | existing, `overflow @ L15` | 1 -> verified |
| `D && (0 == 1)` | clause (`ensures` line and return row) | `forall_ensures_three_wrong` L50, L85 | existing, `postcondition @ L21` | 1 -> verified |
| `D && (0 == 1)` | negated clause (`!(forall`) | `forall_not_converse_only` L40 | existing `tests/memory/forall_not_converse_only.c`, `verified` | verified -> `postcondition @ L19` |
| `D ==> (0 == 0)` | framing | as above, L87 | `array_rows_forall_beside_unframed` | 1 -> verified |
| `D ==> (0 == 0)` | flag | L67 | `forall_check_local_unwritten` | 1 -> `check @ L21` |
| `D ==> (0 == 0)` | obligation | L82 | `forall_site_overflow` | 1 -> verified |
| `D ==> (0 == 0)` | clause | L50, L85 | `forall_ensures_three_wrong` | 1 -> verified |

`*` Measured in the draft that holds all four functions in one file (`C/forall_carrier_tie.c`; the line numbers are the DRAFT's). `L/forall_wf_tie.c` holds the three
verified functions with the same method texts (checked); its line numbers differ by its own header.
Note: the loop variant was run with `b[0] == 100` BEFORE the quantifiers; the base lint refuses that text (below). `L/...loop_wrong.c` has it behind: same `__wf` text,
loop method text differs, lint clean, **not run with Silicon**.
Tried and no carrier: `tests/memory/pure_sum_int.c` with its tie -1 (`(n - 1) - 1`): still verifies.

## Existing mutation classes
- `viper_mutate.py`: no class plants a tie fault, a state swap or a wrong root. A tie row's map entry is `internal` (seen on L481), so no class targets it.
  `assert-dropped` / `clause-dropped` leave the same proposition as a false guard or true consequent (row vacuous), so they cover those two limits where a twin exists
  (by reading; not run), except on a negated clause, where a false guard strengthens. `guard-true` is the opposite fault.
- `lint_mutate.py`'s tie classes test the lint, not Silicon.

## What the base lint says of the planted files (CERASTES_JOBS=1)
- Clean (the lint does not see it): tie shifts in the lowering's spelling (`offset_of(a) - 1`, `+ p_n`, `+ 0`), both state swaps, false guard and true consequent on framing,
  flag, obligation rows, true consequent on a clause.
- Refused: a tie to another formal's ghost with the slot kept; a false guard on an `ensures` line, plain or negated.
- `root_base` (UNPLANTED): 6 refusals, lines 179-181 and 216-218, "the guard of an `assert` reads the heap" / "a condition of the prior of an `assert` reads the heap",
  for the invariant `.. && b[0] == 100 && cerastes_forall(..) && cerastes_forall(..)`: a legal program whose Viper the lint refuses today.

## Two classes of one root read at each other's binder (lint-owner report 2, item A; the battery's `read-binder-crossed`)
Plant: the value read `loc(block_of(a), q1).v_int` in the body moved to `q0` (`a[i] <= a[i + 1]` becomes `a[i] <= a[i]`); triggers unchanged. 4 Silicon runs, frozen-base text;
files in `C/crossed/`. **Existing tests carry it; no draft is needed.**

| limit | row kind | planted line (change) | test that turns red, its `expect:` | before -> after |
|---|---|---|---|---|
| read at the other binder | contract clause (`requires` L53) and its call row (L145) | `q1).v_int` -> `q0).v_int` | existing `negative/forall_neighbours_caller_unsorted.c`, `precondition @ L26` | `precondition @ L26` -> lost; `postcondition @ L19` instead (the clause no longer gives `a[0] <= a[1]`); hardened lint: clean |
| read at the other binder | loop invariant (L81) | the same, L81 | existing `negative/forall_sorted_loop_reversed.c`, `invariant-preserved @ L19` | `invariant-preserved @ L19` -> lost; `postcondition @ L27` instead; lint of the run text refuses (the prior copy on L82 differs); with L81 and L82 both planted it lints clean (not run with Silicon) |

By reading, not run: the two reads SWAPPED (`a[i + 1] <= a[i]`) is not vacuous; `forall_neighbours_caller_unsorted.c` would stay red-blind to it (its array is unsorted both ways),
the reversed-loop test would lose its error, and the positive `tests/memory/forall_neighbours.c` would fail.

## Briefing 3: counsel report 2's carriers and the two that had not been run (6 Silicon runs; files, `mkplants.py`, `.out` in `S/test-mutator/carriers3/`)
Text: `S/k2/vpr` (c23) and `S/k2/st`. Hardened lint (`W/scripts/lint_viper.py`, the CLI, `-j 1`) on every planted file and its unplanted copy: **all clean**. Planted runs only; "before" is the test's `expect:` (not re-run).

| limit | row kind | planted line (change) | test, its `expect:` | before -> after |
|---|---|---|---|---|
| `old` dropped from a class read in a method | loop invariant | L78-80: `old((` -> `((` | existing `negative/inc_all_second_invariant_wrong.c`, `invariant-preserved @ L18` | 1 -> verified: **carrier** |
| the same | `ensures` + return row | L56, L90: `old(loc(..).v_int)` -> the read | existing `negative/forall_set_one_old_second_write.c`, `postcondition @ L21` | still `postcondition @ L21`, from L89 (`a[j] == v`, same category and line): **NO carrier**, not the one counsel read |
| the user's index constant changed the same way everywhere | clause and `__wf` | L43, L96: `((q0 - offset_of(p_p__0)) - 1)` -> `(q0 - offset_of(p_p__0))`, 4 + 4 | existing `negative/ptr_spec_forall_offset_index_wrong.c`, `postcondition @ L18` | 1 -> verified: **carrier** |
| the constant of a class's tie | clause | L45: the tie's `+ 1` dropped | self-test `e2c4_two_args_p_p1_false_fail`, `assert:assertion.false @ L87` | 1 -> verified: **carrier** |
| read at the other binder, invariant and its prior | loop invariant | L81 AND L82: `q1).v_int` -> `q0).v_int` | existing `negative/forall_sorted_loop_reversed.c`, `invariant-preserved @ L19` | lost, `postcondition @ L27` instead: **carrier** (lint clean: supersedes "not run" above) |
| binder-free root, loop | every line that restates `a[m]` | L99, 100, 120, 121, 122, 124, 137, 138: `a[m]` -> `b[m]` | landed `negative/forall_unindexed_root_loop_wrong.c`, `invariant-preserved @ L23` | 1 -> verified: **carrier** (supersedes "not run with Silicon" above) |

Not covered: the `ensures` form of the `old` limit has no carrier among the must-fail tests (the only one with `old` under a quantifier in an `ensures` is the file above). By reading, not run: it would carry with
`&& a[j] == v` removed (a new test or a new draft; an existing file's text and `expect:` were not touched). One direction only was planted for the two constants (the drop).

## The `ensures` form of the dropped `old` (new test `tests/memory/negative/forall_old_kept_wrong.c`; replaces "no carrier" above)
| limit | row kind | planted line (change), both modes | test, its `expect:` | before -> after |
|---|---|---|---|---|
| `old` dropped from a class read in a method | `ensures` + return row | L55, L88: `old(loc(..).v_int)` -> the read | NEW `negative/forall_old_kept_wrong.c`, `postcondition @ L19` | 1 -> verified, c23 and c++20: **carrier**; planted text lints clean |

## Audit L, B3 and "Your questions" 2: the other faults the lint admits (6 Silicon runs; `S/test-mutator/carriers4/`, `mkplants.py`)
Text: `S/k2/vpr` (c23). Lint: `S/l1-wt/scripts/lint_viper.py` (refs/tmp/e3-s1-l1), CLI, `-j 1`: the six planted files and their six unplanted copies **all clean**. "Before" is the test's `expect:` (not re-run).

| limit | row kind | planted line (change) | existing test under `tests/memory/negative/`, its `expect:` | before -> after |
|---|---|---|---|---|
| class read replaced by a binder-free one of the same root | `ensures` + return row | L50, L85: `loc(block_of(p_a__0), q0)` -> `.., offset_of(p_a__0) + 0)`, all 4 non-trigger places a line | `forall_ensures_three_wrong.c`, `postcondition @ L21` | 1 -> verified: **carrier** |
| the same | loop invariant and its prior | L85, L86: `loc(block_of(v_a__0), q0)` -> `.., offset_of(v_a__0) + v_j__2)` | `forall_max_index_smaller.c`, `invariant-preserved @ L24` | lost, `postcondition @ L32` instead: **carrier** (`+ v_j`, not `+ 0`: by reading `a[0] <= a[j]` would still fail) |
| narrowing conjunct in the antecedent | framing | L70, L92: `&& (q0 != (offset_of(v_a__0) + 3))` | `forall_invariant_outside_array.c`, `permission @ L20` + `out-of-bounds @ L20` | `permission` lost, `out-of-bounds` stays: **carrier** |
| the same | flag | L67: `&& (q0 != (offset_of(v_a__0) + 2))` | `forall_check_local_unwritten.c`, `uninitialized @ L21` | `check @ L21` instead: **carrier** |
| the same | obligation (E's read: permission) | L82: `&& (q0 != (offset_of(p_a__0) + p_n__1))` | `forall_site_one_past.c`, `permission @ L15` | 1 -> verified: **carrier** |
| a row that is not there | obligation (arithmetic) | L82 dropped: `viper_mutate.py`'s own `assert-dropped` mutant (`generate` + `apply_mutant` of l1-wt, one Silicon run; not the tool's `main`) | `forall_site_overflow.c`, `overflow @ L15` | 1 -> verified: **killed** |

Not covered, by reading only: a narrowing conjunct that leaves out ONE element of an **arithmetic** obligation row. In the must-fail overflow tests with a row under the binder (`forall_site_overflow`, `forall_wf_state_wrong`) every element can fail, so no single element left out loses the error; the argument obligations are rows outside the binder.

## A false consequent in another spelling (1 Silicon run; `S/test-mutator/carriers5/`)
| limit | row kind | planted line (change) | existing test, its `expect:` | before -> after |
|---|---|---|---|---|
| a quantified `requires` that is `false` in another spelling than the literal | contract `requires` | L56: the consequent -> `(0 == 1)` | `negative/forall_unindexed_root_wrong.c`, `postcondition @ L24` | 1 -> verified: **carrier**; `W/scripts/lint_viper.py` (sha256 e42a5befc1f4174b): planted and unplanted clean |

## Audit L re-read (`S/auditor-report-4.md`): the state of a framing row (F2) and the site's arguments, `E` and root (F1)
| limit | row kind | planted line (change) | test, its `expect:` | before -> after |
|---|---|---|---|---|
| a framing row in another state than its site's | framing, loop entry | c23 L64: the entry row moved above `v_i__1 := 5` (map renumbered), the auditor's plant on the new file's own Viper | NEW `negative/forall_invariant_entry_state.c`, `permission @ L18` | 1 -> verified: **carrier**; planted and both unplanted files lint clean (W/scripts, sha256 e42a5befc1f4174b) |
| a site's trailing argument | `ensures` + return row | `S/auditor-l2/plant/argument.vpr` L50, L85: `3` -> `2` | existing `negative/forall_ensures_three_wrong.c`, `postcondition @ L21` | 1 -> verified (Audit L's run): **carrier** |
| an operator or constant of `E` | the same | `plant/operator.vpr` L50, L85: `< 3` -> `<= 3` | the same | 1 -> verified (Audit L's run): **carrier** |
| the pointer argument: trigger, range and every read over another root | the same | `plant/root2.vpr` L77, L103 | existing `negative/forall_unindexed_root_wrong.c`, `postcondition @ L24` | 1 -> verified (Audit L's run): **carrier** |

Audit L's three were not rerun; their `.out` files were read through the harness's mapping (`verdict.py`).
