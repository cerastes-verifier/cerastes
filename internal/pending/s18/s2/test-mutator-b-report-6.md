# test-mutator-b report 6: part C, the condition mutants (Commit 3 = 6c152508db, `frozen/u2`)

**No gap. 154 mutants, 0 invalid, every base as expected; every condition head of the 13 moved-tail and unfold-only positives is killed by at least one class; the 6 positive survivors are equivalents [R: `test-mutator-b/mutate-u.log`, `mutants-u.jsonl`].**
`S` = build/s18/s2. C23; 24 must-fail and 13 must-verify tests; 2 jobs, 23:31Z to 00:25Z (I had estimated 00:10Z).

| Class | Mutants | Killed | Survived |
|---|---|---|---|
| chain-cond-false | 50 | 42 | 8 |
| chain-cond-dropped | 50 | 40 | 10 |
| chain-cond-negated | 50 | 45 | 5 |
| chain-cond-side | 4 | 2 (`own_via_cond_twice.c`, both sides) | 2 |

## Survivors in must-verify tests (6 of 104), all equivalent [reason inferred from the guard and the source]
- `dropped`, the two `return`s of `case.c::read_return_in_a_case` and `statements.c::in_return`: no written step can follow a `return` on its path, so an unconditional step changes nothing there. `false` and `negated` are killed at these heads.
- `dropped`, the deeper step of `two_links.c` (`n->next->next`): where `have` is false the first step did not fire, so the deeper guard's `perm(..) > none` is false. `false` and `negated` are killed.
- `false`, both steps of `unfold_only.c`: the link is `NULL` wherever `have` is true, so the step never fires there. `dropped` and `negated` are killed (the test's purpose: a written `unfold` alone gives the condition).
## Survivors in must-fail tests (19 of 50), all equivalent for their `expect:` lines
- `negated`, `negated_null`, `ghost_negated`, `twice_negated` (side mutants too), `case_negated` (17): the read is wrong whatever the step does (link unset or null under the negated flag).
- `not_owned`, `false` (1): the node was given away, so the step cannot fire. `two_links_null`, `dropped`, deeper step (1): as in `two_links.c`.
## Worth knowing
- The listed limits `limit_address_passed`/`_stored`, `limit_call`, `limit_compare`, `limit_written_fold` all VERIFY with the condition dropped: each limit is the condition's doing.
- Not mutated (not asked): the other positives (`address_mended`, `later_use_mended`, `fold_mended`, `fold_above`, `root_null`, the flip).
