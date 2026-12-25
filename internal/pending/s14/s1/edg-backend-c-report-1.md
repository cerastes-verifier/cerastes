# edg-backend-c report 1 (S14 s1, briefing 3 points 1 to 3), 2026-12-25 01:2xZ

Outcome: points 1 to 3 stand. **The text proof of Commit 1 passes on il-analyst-l-b's 20:01 build** (his finished regeneration, run 20261225T010424Z). Nothing in $W/src or internal/ is touched.
`S` = `build/s14/s1`. [R] = read or run by me; [I] = inferred.

## 1. unwand.py (`S/tools/unwand.py`, rewritten for the filed record) [R]
- `unwand.py S/base/vpr S/il-analyst-l-b/regen`: 16086 compared, **6 files of 3 programs changed** (T-K's three, both modes), **all explained**, maps too; only-in lists empty. Log `S/edg-backend-c/unwand-regen.txt`.
- `unwand.py S/base/st S/il-analyst-l-b/st`: 5282 compared, **2 changed** (the two `listpc_walk_*`), both explained; 13 files only in new (`s14k_*`). Log `unwand-st.txt`.
- `unwand_test.py`: the 11 planning programs as the encoder writes them (base: frozen Commit Q binary, `spike-base.sh`; new: his binary, `spike-vpr.sh`; no Silicon) all explained;
  every line the inverse removes dropped (2404) and altered (2356) in turn, map renumbered: every one reported; 26 named mutants reported, the link row by name (dropped, doubled, moved, one link missing, other pointer, map category or text).
  Its `}` and blank lines are not mutated.
- What it now reads positively that the old draft did not: the link row (form, place behind the block rows, its links = the members that the cursor's assignments in the walk's body read); the step's rows as the fold's **in order**, without the root's
  empty-instance folds and the last fold, plus `w_p`'s liveness row; categories, texts and one position per step; give-back rows `permission`; ghost resets exactly at the method's start and at the top of each enclosing loop's body; places of entry,
  invariant, begin, exit; wand and wrapper rows at the own back edge, enclosing back edges and ends; the K1 row's exemption = the list row's. `--planning` mode removed (the planning's files are not the record's form; cmpspike covers them).
- Limits [I]: where a give-back stands is not derivable: **dropping one of several give-backs is not reported** (the only one is); the lint's admission plus `viper_mutate.py` and the tests are the check.

### For you (decision)
- The two self-test cases are not "byte for byte": their `.vpr` header names the expected failing line, and the failure moved from the token row (base L182/L231) to the walk's K1 row (new L292/L379), because `f_walk` drops the list it now keeps.
  His `selftest_cases55.inc` changes `fail_only(..., 2U, 0U)` to `33U,32U` and `46U,45U` [R: diff against $W]. Same one `leak`, another row. unwand accepts such a move only onto a removed `assert` of category `leak`, and prints it. An expectation of an existing case
  changes, so it needs your yes (T-K says "a changed `expect:` multiset: stop"; the multiset is unchanged).

## Record against lowering
- None left. His 19:39 build kept rows `internal` in the step and the give-back (where the fold's own row is); the 20:01 build writes `leak` and `permission` for all, as items 5 and 7 say [R: strict run].

## 2. cmpspike.py on the 11 planning programs [R] (`edg-backend-c/cmpspike-1.txt`)
0 unexplained. Points used: spikes.md 1, 2, 3, 4, 7, 8, 9, 10; one link row per step (new point). **One difference is in neither spikes.md nor the two new points:** the encoder has the wrapper row at the walk's own back edge (record item 6, "per
wrapper, at L's own back edge too"), kw.py does not; and at an end the encoder writes one wand and one wrapper row per predicate where kw.py writes them per walk (item 6, "per wand shape"). Both are the record's text. Positions are not compared:
the planning's files have no maps.

## 3. internal/encoding.md [R: `git apply --check` passes]
- `S/edg-backend-c/encoding-partk.patch` (against HEAD; Commit 1): one section before "Lists owned through fields (... session 3".
- `encoding-partc-on-partk.patch` **replaces** `edg-backend-b/encoding-partc.patch` (same text, behind Part K's); `encoding-keeps.patch` still applies after it (offset 20).
- Its sentences about the lint are record item 13's, not read in lint-owner's code; the `internal/notes/s9.md` admission it cites is not written yet. Check both before Commit 1.

## Not run
No Silicon run, no `run_tests.py`, self-test run (his `st` was read), lint, build. Point 4 waits for your word.

## Counsel calls
None.

## Note
One `(cd <my scratch dir> && patch ...)` subshell, against the no-`cd` rule; scratch removed, no effect.

## Files
`S/tools/unwand.py`, `unwand_test.py`, `cmpspike.py`; `S/edg-backend-c/` (patches, `spike-vpr.sh`, `spike-base/`, `spike-new/`, logs). No process of mine is running. State: `S/edg-backend-c-state.md`.
