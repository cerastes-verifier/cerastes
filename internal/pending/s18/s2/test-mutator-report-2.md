# test-mutator report 2: Part U's drafts on `frozen/w0` (u1 not yet there)

**Outcome: 34 drafts in `drafts-u/tests/memory{,/negative}` (16 must-verify with the flip, 18 must-fail), registered as item 19 predicts; no STOP.** Every `w0` outcome is in `drafts-u/outputs/w0/` (`results.tsv`; `T` = `test-mutator`, generator `T/gen.py`). Headers: 9688 of 9688 ok with the drafts laid over a copy of the tree (`T/mirror.sh`). The must-verify files compile with clang-21 and gcc-16, C23 and C++20, `-Wall -Wextra -Werror` [R].

## On `w0` (both modes agree) [R]
- **Fail there as they should** (`permission` at the written `CERASTES_UNFOLD`): the flip and `own_via_cond_` `and`, `or`, `select` (2 functions), `if_writes`, `twice`, `two_links`, `split` (4), `statements` (check, argument, passed link, `switch`, second declarator), `flag_types` (4), `flag_values` (3), `ways_out` (the three copy-into-a-local functions).
- **Verify there** (no false alarm to show): `fold_mended`, `address_mended`, `root_null`, `own_via_limit_root_alias_mended`, `in_return` of `statements`, the other functions of `ways_out`.
- **Must-fail as registered on `w0`:** `negated`, `negated_null`, `ghost_negated`, `twice_negated`, `root_null_link`, the four `limit_` pins of a dropped condition (`written`, `comma`, `memory`, `address_taken`), the root pin.
- **Differ on `w0`, expected:** `limit_written_fold`, `limit_address_stored`, `limit_address_passed` verify (they relied on the opening); `not_owned`, `null_link`, `two_links_null`, `wrong_value`, `missing_null_test` add a `permission` at the unfold behind (the false alarm), predicted gone on u1.
- Shape: the list tail moved into the fresh node, so the step must fire where the flag is true (`and`, `or`, `select` and most others): `C := false` is caught.

## Ways out and faces the page names (`drafts-u/probes`, `outputs/probes-w0`) [R]
- Root face (1737): `permission` in both modes, by the variable and through its link; its mend verifies.
- Freed link: confirmed (`freed_link_later_list`: the later list may get the freed address). **Page wording:** "write `n->next = NULL` when the node is made" does not mend this case; an `if` of its own does (verified), and so does `= NULL` after the `free` (verified).
- "Copy the flag into a local" works only with item 19 (`permission` on `w0`): to be shown on u1 (`ways_out`, `global_condition_mended`).
- A global condition meets the face only where the lists are built in the function (a global atom beside a list contract is rejected).

## `scripts/viper_mutate.py`
`chain-cond-false`, `-dropped`, `-negated` added, read with the lint's `chain_blocks` and `chain_condition_split`, for verified cases too. The 104 unit tests without Silicon pass; the Silicon classes: not run. **Decision wanted:** `scripts/test_viper_mutate.py` is not assigned to me; 4 tests for the new classes are ready in `T/test_chain_cond_mutants.py` (pass). May I add them there?

## Left for u1 (briefing 2, part A)
Every draft in both modes; `root_null`'s Viper against `w0`'s byte for byte; the ways-out runs; then the mutants.

## Counsel
None.
