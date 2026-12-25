# Proof of the merge of `s14` (813b96edfc) into Commit 1 (edg-backend-e)

Merged in `merge-wt` (detached at snapshot l6 = `41d2dbf58a`, `git merge --no-commit --no-ff 813b96edfc`, uncommitted). Commit 1 (`38060d9205`) differs from l6 only in `internal/` (`git diff --stat`), so this is the merge of Commit 1. Frozen `frozen/merged`; outputs `merged/`
(**Part C's baseline**; keep it) and `s14side/` (S14's own branch: build, self-test, regeneration, rejections, texts). Run 19:20Z to 19:50Z. All [R].

## Resolved (the files to take from `merge-wt`; `edg-backend-e/resolve.py <dir>` redoes the first four on a fresh merge)
- `src/viper/selftest.cpp`: includes 103, 104, 105 (the calls were merged in that order).
- `scripts/lint_viper.py`: both calls `literal_rows=.. | freezes.rows | kept.marked`; S14's comment line stays.
- `scripts/test_lint_viper.py`: both blocks of classes.
- `internal/encoding.md`: **not** "both" at its one conflict: the old S14-session-1 section "The clause `CERASTES_KEEPS` ... behind a refusal" was deleted by S14 (its as-built section stands above, merged); ours stays. The result is `s14`'s file plus our 31 lines.
- `scripts/check.sh`: floors 5497 and 1717 (counted, the expected sums).
- Yours, unresolved: `internal/{handoff,status,questions}.md`, `internal/notes/README.md`, `internal/notes/s9.md`, `plan.md`.
`W`'s own merge in progress agrees with `merge-wt` in every other file of `src scripts tests include doc` (`diff -rq`).

## Proofs
| | Result |
|---|---|
| build, format | no warning of ours (`-Werror`); `format.sh --check`: 170 files conform |
| (a) self-test | 5497 lowering + 1717 rejection cases, 0 problems; 10994 files, each byte-identical to S14's or ours, none missing; the 8 the sides differ in are S14's (Commit E) |
| (b) against `s14side` | `unfreeze.py s14side/vpr merged/vpr`: 16812 compared, 40 files of 24 programs (the list of l3 and l4), **0 not explained**; only new 160 (our tests) |
| (b) against `l4` | `unopen.py` (over copies with run-id lines taken out): 16668 compared, 138 files (69 programs) changed, 170 blocks, **0 problems**. S14 states 70 and 172: the seventieth is `negative/own_walk_limit_block_site_contract.c`, which S14 removed (its 4 files are the only ones of a side missing from `merged`) |
| (b) both, neither | **no program is changed by both sides** (the 24 and the 69 are disjoint). Unlike both sides: only the 3 tests new in l6 since l4; `frozen/l4` over the merged tree's text gives the same 12 files |
| (c) rejections | 8854 lines, none outside both sides; no line of ours missing; S14's 15 missing are our flips'. Texts: s14side to merged = base to l4 (11 gone, 38 new, 2 differ: struct_local); l4 to merged: 0 differ, 42 new |
| (d) lint | `merged/vpr` (16972) and `merged/st` (5497): clean. (The first run's one "problem" was that the directory `merged/st` has no MANIFEST; its files were then linted by name.) |
| (e) lint suites whole | `test_lint_viper.py` 3138 + `test_lint_mutate.py` 177 tests, 289 classes, 0 failed, 0 skipped (`edg-backend-e/suites.log`) |
| (f) new T-L | none: `merged` equals `s14side` on every file of S14's programs, so none of them has a frozen local |

## A walk and a frozen local never meet in one function
Record 0070 item 11 (`predicate_loop_by_ref`, read by the encoder and `check_program`) refuses a predicate loop, K1 and K2 walks included, in a function with any cell local, used by the loop or not; a frozen local is a cell. Older than S15 (a `const` array
was a cell at the base), fail closed. So briefing 7's programs as worded are all `unsupported_statement` at the loop (`edg-backend-e/interplay/refused/`): a `const` local lent inside a walk, a walk beside a frozen array, a `return` in a walk with a frozen local
in scope; a `CERASTES_KEEPS` part reading a `const` local whose address is taken is refused too. A `const` scalar with no address taken is no cell and unaffected (`walk_keeps_reads_noaddr.c` verifies).
By reading, from the same rule: `written_amounts` cannot meet a walk, nor the driver's marked map ids a freeze; the order of `lint_kept_walks` and `lint_freezes` is moot for emitted text (no method has both; both sets of rows are line numbers of one file, views
blank lines and never delete).

## Interplay programs for Audit C (`edg-backend-e/interplay/`, each with `_wrong`; `frozen/merged`, c23 and c++20)
| program | what | verified | wrong |
|---|---|---|---|
| `two_keeps.c` | a `CERASTES_KEEPS` walk with `break`; beside it a function with a `const` scalar lent and a `const` array read in a loop with a `return` | 4 functions | `postcondition` L68, L72 |
| `two_owning.c` | an owning-list walk with a `return`; the same second function | 3 functions | `postcondition` L45, L49 |
| `block_lend.c` | S14's Commit E: a node handed over by its block, lent to a call; frozen scalar and array at the `return`s and the closing brace | 3 functions | `check` L37 |
| `block_loop.c` | the same with the `return` in an ordinary loop: the landing has the frozen exits, then the guarded `unfold`, then the rows | 2 functions | `postcondition` L28 |
Their Viper (kept walks and freezes in one file; unfolds behind frozen exits) is lint-clean. Also probed (`edg-backend-e/ins/`): a `const` local initialized from a node's member (an inserted `unfold` beside the declaration) verifies at l4 and merged, both modes (the scalar ones at the base too).

Not run: `run_tests.py`, the doc build, `check.sh`, `test_run_tests.py`.
