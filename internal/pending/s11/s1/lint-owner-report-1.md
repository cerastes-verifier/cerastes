# lint-owner report 1 (S11 session 1, phase 1), 2026-12-21

## Outcome

- **Base lint on the planning's hand edits** [R, `$S/lint-owner/battery-base.log`, token check on]:
  - **Part A (`spike2/`, 7 files): 0 problems each.** (The hand edit's added lines have no map entries; the battery
    supplies stand-ins, see "Battery". Without them the only problems are "no entry in the position map".)
  - **Part B (`spike4/`, 3 files r1, r2, r2b): 1 problem each, all the same rule:** the leak row's exemption term
    (`carried_term_family`, `scripts/lint_viper.py:5422`). The `kt` family's alias guards do not know
    `(O != null) ==> (block_of(P) != block_of(O))`. Everything else in the three files is accepted.
- **Predicted T-L for Part A: no rule** (no lint rule reads a cell place's guard; nothing to admit). **Not yet tested:**
  conjuncts 3 and 4, the case splits, the read-chain arms in user rows, the written-site rows, `flag_follows`'s clause
  (the hand edit had conjuncts 1 and 2 only). The first regeneration decides them.
- **Predicted T-L for Part B: one admission**, at line 5422 to 5448.
- No file under `scripts/` changed by me. No Silicon run. No process left.

## 1. Part A: rules and tests that read a loop place's guard, a cell place's conjunct or a `tk_` ghost

How searched [R]: `grep` over `scripts/lint_viper.py` for `tk_`, `LOOP_TOKEN`/`LOOP_TK`, `kv_ kd_ vs_ ds_ kt_ kl_`,
`block_of` beside `!=`/`==`, and a function-by-function map of every line that names `invariant`/`.invariants`; the same
terms over `test_lint_viper.py`, `test_lint_mutate.py`, `lint_mutate.py`, `testdata/`. "Accepts" below is from reading
the named function; "passes" for the hand-edited text is from the run.

| Rule (`lint_viper.py`) | What it accepts today | Part A's text | Change |
|---|---|---|---|
| `loop_place_ghosts` 15121 (`LOOP_TOKEN_RE` 15067) | a local assigned once `tk_* := perm(loc(block_of(B),(-1)).tok) > none`; amounts `perm(loc(block_of(B),0).v_T/.d_T)` | the cell place adds no ghost of these shapes (`kv := perm(B.v_T)` is not the slot-0 form) | none |
| `loop_place_guard_problem` 15164, `_conjunct_` 15233, `_row_` 15319 | the **quantified** whole-block place: guard = token invariant's guard, then `tk`, then disjointness terms | not dispatched: the cell place has no quantifier | none. It does not read `!tk_` at all |
| dispatch in `lint_quantified_rows` 15524 (`loop_place_bound` 15677; 15840, 15863) | rows/conjuncts over `block_of(B)` of a `tk`/amount variable | same | none |
| `lint_perm_locals` 3719 | amounts are `perm(...)` snapshots, not assigned in the loop | `kv_`/`kd_` pass | none |
| `lint_heap_token` 9179 | where `tok` may stand | the cell place has no `.tok` | none |
| `lint_flags` 21957 | `d_` flags; `ds_` snapshots allowed | passes | none |
| `lint_held_snapshots` 21095 (`held_lends`) | snapshots of a **formal's** place under held groups | the place is a pointer local's (`x not in formals`) | none [I for held groups beside a cell place; no hand edit has one] |
| `lint_abp_ghosts` 3991, `lint_loop_entry_ghosts` 3832 | global-pointer, `ev_ hs_ dup_ ad_` ghosts | not used | none |
| `lint_offset_loops` 12662 | only functions with a range atom at an offset; L2 reads interval tests | conjunct 3's "outside the range place" terms exist today in units without the array | none [I: not exercised] |
| `lint_leaf_places` 8175, `lint_loop_row_presence` 7347 | `lvloc` places; leak rows | cell places are in neither | none |
| `_loop_conjunct` 13271 (amounts form 13218 to 13320) | quantified heap array part conjuncts | not quantified | none |
| `classify_quantified_lines` 14688, `loop_prior_verdict` 13732 | user quantifiers and priors (whole-text copies of the loop's clauses) | a read-chain arm with `!tk_` is a new conditional arm in a user row | **unknown: not in the hand edits** [I: no rule found that names arm conditions beyond `QUANT_FORBIDDEN_RE`/`GUARD_BAD_RE`, which a local's name passes] |
| `lint_body_global_cells` 17276, `lint_body_index_rows` 17219 | global and index rows | not touched | none |

Tests and fixtures with loop-place text [R]: `test_lint_viper.py` 3988 and 4258 (`HeapTokenTests`, a `kt` place), 4466
(owner alias guards), 7150 to 7200 (the `kt` family and its refusals), 21493 to 21660 (whole-block place: `GUARD`,
conjunct pinning, null-safe form 21589, structure part 21608); `testdata/heap_views/loop_place_{fill,read,range_param,
owner_ad,two_blocks,struct_part}.vpr`; `testdata/part_h/emitted_{st_hc_calloc_loop_zero,st_hc_malloc_loop_no_zero,
heap_char_borrow_range,heap_char_fill_loop}.vpr`. `lint_mutate.py`/`test_lint_mutate.py` have no `tk_` or class for it.
Part A changes none of them [I]; the fixtures stay as older emission.

## 2. Part B: `(O != null) ==> (block_of(X) != block_of(O))`

| Site | Reads today | Passes? | Change |
|---|---|---|---|
| leak row terms: `carried_term_family` 5422 (via `forperm_exemption_problem` 5450) | alias guards `block_of(P) != block_of(X)`, `!ad_*`, `!((P != null && X != null) && block_of(P) == block_of(X))` | **no** [R, three files] | admit `(O != null) ==> (block_of(P) != block_of(O))`: `P` the term's own pointer first, as in the untested form; the tested name **is the second name of the pair** (`(?P=o)`), and `O != P` |
| token invariant, its value line, ending/back-edge rows | no rule reads the guard's structure (`lint_heap_token` checks only where `tok` stands) | yes [R] | none |
| whole-block place guard: `LOOP_DISJOINT_NULLSAFE_RE` 15072, `loop_place_guard_problem` 15164 | already admits the form (`O` the other root, or the part's root); copies `GT` from the token invariant, so a null-tested `GT` follows | yes [R: s18, `test` 21589] | none |
| pairwise guards of heap array parts (quantified) | `_loop_conjunct` with any guard free of permissions/quantifiers (`GUARD_BAD_RE` 3068) | yes [I: no hand edit has two parts] | none |
| written sites: `carrier_row_problem` 14888, `written_part_partners` 15432, `_na_conjunct` 15364 | `X ==> block_of(..) != block_of(..)` already counts as a disjointness term | yes [I] (T-B: unchanged) | none |
| `lint_leaf_places` 8175 | `lvloc` disjointness, already in its null form | unchanged by 19b | none |

Tests for the admission (session 2): new "clean" cases beside 7165 to 7169; refusals beside 7188 (tested name = the
place's own root, a third root, `== null`, `||`, reversed pair, the consequent negated).

## 3. Battery: `$S/tools/lint_battery.py`

`CERASTES_JOBS=1 python3 $S/tools/lint_battery.py --out DIR [--scripts DIR] [--map-from NEW=BASE ...]
[--no-token-check] [--no-lint] FILE.vpr ...` (`--help` is safe on this script). One edit per mutant; output
`DIR/manifest.tsv`, `DIR/results.tsv`, a table by (class, line kind); a verdict is relative to the unmutated input.
`--map-from` carries the base's map onto a hand-edited file (added check lines get stand-in entries; on real lowering
output the file's own `.map` is used). Wrapper for the hand edits: `$S/lint-owner/run_battery_spikes.sh OUT`.

Base lint over 295 mutants of the 10 files [R, `battery-base.log`]:

| Class | refused | clean | note |
|---|---|---|---|
| drop-tk | 0 | 64 | |
| flip-tk | 0 | 64 | |
| other-tk | 0 | 16 | only s18 has two `tk_` ghosts |
| out-of-guard | 0 | 64 | |
| no-null-test | 12 | 17 | refusals only on s18's existing whole-block place (its rows and invariants must agree) |
| wrong-root | 15 | 14 | as above; on r1/r2/r2b all clean |
| own-root | 15 | 14 | as above |

On r1/r2/r2b the mutants of the leak row line are counted clean because the input is already refused there with the
same message; they are judged once the admission exists. Not in T-L's list, so not generated: a dropped or changed
apart conjunct (conjuncts 3 and 4). I can add it if wanted.

## What a clean mutant means (for T-L's row 2)

[I] No Part A mutant can make a wrong program verify: each changes the guard of a loop invariant, which Silicon proves
at entry and back edge before assuming it (a wrongly widened place fails the entry check, a narrowed one loses
permission), or of a back-edge row, which repeats what the invariant's preservation already checks (only the error's
category would change). On Part B the one place where a guard is not an invariant Silicon re-proves is **the leak
row's exemption**: a wider guard there exempts more tokens, so the admission must be positive identification of the
other root, as in the table above. None of this has been run with Silicon.

## For the orchestrator

1. **T-L row 2 asks "with what was run".** Proposed: after the test-mutator's must-fail twins and the first
   regeneration, I run Silicon on a sample of one mutant per (class, line kind) against the twins of the same program
   (more than 40 runs if all twins are taken: the box, or my 1-run share over time). Say if the argument above plus the
   sample is enough, or if every mutant is to be run.
2. **No rule is proposed for Part A**, although `!tk_<tag>` is then checked by nothing in the lint: record 0067 writes
   no new row rule, and Silicon is the oracle for invariants. T-L's "admit exactly the new form" applies only if the
   first regeneration is refused.
3. **Phase 2 input I need:** the first regeneration's changed files (V-A's 38 programs and 30 self-test cases, with
   their `.map`s) and the base's for the same names.

Working tree: the changes `git status` shows (`memory.adoc`, `tests/memory/*loop_cell*`) are other agents'.
