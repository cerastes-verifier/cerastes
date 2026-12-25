# lint-owner-b, report 2 (S14 s2): Commit E's lint (question 1421)

**Patch** `lint-owner-b/commit-e-lint.patch`, against `$W/scripts` at 11ad2d1c84 with the current `check.sh`; `git -C $W apply --check` passes [R]. It lands with Commit E's lowering, never alone (it refuses the base's texts).

## Rule (`read_return_unfolds`, `lint_viper.py`)
Accepts only: a run of guarded `unfold`s, one per `ensures` block site over a node (on a formal or the result), in order, with the exact guard on the first link cell and one `unfold.failed internal` map row each, directly before
`assert <x0> != null` (first block site), in a tail that holds each site's token row and runs into `goto l_end` / `label l_end`, not in a `while`. The run is taken out, so every other rule reads the old text (`lint_vpr` keeps its call chain).
New mutate classes `return-unfold-*` (7); tests `ReturnUnfoldTests`, `ReturnUnfoldClassTests`; fixtures `testdata/return_unfold/` (NEW: `git add`).

## Proofs [R]
- e2 corpus (`e2/vpr`, `e2/st`, 22,117 files): clean (the one line is `st`'s no-MANIFEST note).
- Mutants of every block (211 blocks, 168 files): 1,413, none lints clean.
- Base texts (Part F before E): 174 methods, 176 `return` tails, 144 files refused by presence (measured before Part F's final source).
- `test_lint_viper.py` by class on the final code: 229 of 250 classes OK, 2855 tests, no failure but the 3 helper classes (`Check`, `Row`, `FnCheck`); **the rest not run** (stopped on your word).
- `test_lint_mutate.py`: `ReturnUnfoldClassTests`, `LandingClassTests` OK, before the last restructure of `lint_vpr`; the other classes not run on the final code.
- The one failure met (`FlagTests.test_the_rule_runs_in_lint_vpr`, the call chain) was fixed in the code, not the test.

## To check in review
Three older fixtures predate the block and were refused: `testdata/predicates/{node_folders,node_item_site,tree_site}.vpr(.map)`. I added ONLY the block(s) and map row(s), where e2 emits them (they are not re-copied whole: their text is stale for other reasons); their docstrings say so. So they are no longer "copied unedited".

## For `internal/notes/s9.md`
## Added by S14 session 2 (question 1421; record 0071 item 6): what the lint does not see of the `unfold` before a `return`'s rows
- An `unfold` over a local, right before a run or anywhere in a body, passes: it is the body's, read by the older list rules (sound: it only exchanges a held instance for its body).
- Presence hangs on the site's token row: a tail that lost both the block and that row is not missed by this rule (the row rules and `viper_mutate.py` see the row). A dropped block makes a correct program fail, no wrong one verify.
- The place is "directly before `assert <x0> != null`"; the rows of atoms and literals before the run are not read by it.
- A site is read from the `ensures`' token atom and the `cerastes:struct-types` witness; an `ensures` line that mixes `&&` with a weaker operator at its top gives none, and a block over its pointer is then refused (fails closed).
- The map row's position is compared with the first block row's, not with the `return`'s own (as record 0038 item 9a(5)).

## For `internal/notes/m4.8.md` (pin, M8)
The lint refuses the encoder's own text of a function that holds a string literal and whose `ensures` hands back a list node's block (record 0075 item 10 (i), "a holder's return rows stand just before the `goto l_end`": fold-on-demand blocks stand between); older than S14 (the base's text is refused too); fails closed; no test has the form.

## `edg-backend-c/encoding-e.patch`, "Who checks what"
Right but for its last sentence before "Self-tests". Replace "It refuses such an `unfold` ... with no run before it." by:
"It refuses every `unfold` of a node predicate over a formal or a result that stands outside such a run, whatever its guard (a written one too), and a tail, of a `return` or of the body's end, that holds a node site's token row with no run before it; an `unfold` over a local is the body's and stays with `lint_list_blocks`."

Counsel calls: none. No process of mine is left.
