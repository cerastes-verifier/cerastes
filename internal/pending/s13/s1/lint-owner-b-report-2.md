# lint-owner-b report 2 (S13 session 1): R2-6, the whole value of a ghost snapshot (for Commit 3)

## Outcome
`ref_read_ok` now judges the WHOLE value, in ordinary methods and lemmas alike. [R] = run or read this session.

Patch: `lint-owner-b/lint-r26.patch`, against the `scripts/` of `refs/tmp/s13-s1-c2` (`lint_viper.py` and `test_lint_viper.py` only; `patch --dry-run` on those two files: OK). Files: `lint-owner-b/v3c/scripts/`.

**The finding's weight is smaller than it read:** the lint that `check.sh` runs already refused every one of the forms. Its token-level check (record 0067 item 17) reports "2 statements ... start on this line" (two reads with nothing between: a parser error). I ran the CLI lint of c2 on ten forms: all exit 1 [R]. The probes and this test suite run the rules without that check, which is where the forms passed. So the change is the rules' own second line.

## What changed
- `ref_read_ok`: `null`; one read, the whole text `<name | name() | (..)>` followed by `.v_ptr_<T>` once or more; or `c ? a : b` of those with `c` one term. Bracket contents are not read (no statement of Viper stands inside a bracket); unbalanced brackets are refused.
- `lint_ghost_refs`: the value is the rest of the line, trailing closing braces aside (it was cut at the first `;` or `}`). The lemma's snapshot already took the rest of the line.
- Tests (`LemmaEntrySnapshotTests`, 5 to 8): nine second-statement values, the store among them, in the lemma and in the same text as an ordinary function; a table of accepted and refused values.

## Left, for `m4.8.md`
The `t__<k>` targets of a lemma keep their name-only rule: their values are any expression (`perm(..)` among them), which this match does not describe. A line: "L3 judges no value of a lemma's `t__<k>`; a second statement on such a line is refused by the token-level check alone."

## Checks
| Check | Result |
|---|---|
| `GhostRefTests`, `LeafPlaceTests`, `NestedLeafPlaceTests`, `LoopCarrierGhostTests`, `EmittedNullRootLeakRowTests`, the four `Lemma*` classes | 133 OK (`r26-classes.log`); `LemmaEntrySnapshotTests` again after one added value: 8 OK |
| final lint over `v3/vpr` (on the final file) | 15743 files clean (`r26-v3-lint.txt`) |
| final lint over `v3/st/*.vpr` | 5235 files clean (`r26-v3-lint-st.txt`) |
| the two whole suites on these files | not run (your word: the full check runs them) |

Not rerun after this change: `test_lint_mutate.py`, `test_viper_tokens.py`.
