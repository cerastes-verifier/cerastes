# test-mutator-a3, report 11 (S16 session 2): S16's tests on the merged build; lane A's mutation lane ended

**Outcome: S16's new tests pass on the merged build (328 of 328 runs); no twin verifies; no stop. Both mutation groups ran to
the end. Six new must-fail tests, all pass in both modes. No existing test, golden, Viper or src file changed.**
[R] = read in output of this session, [I] = inferred. W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16.

## 1. S16's tests on the merged build [R]
The 86 files of `git diff --name-only --diff-filter=A 47dbeef2 6073101b -- tests`, `frozen/m` (sha256 checked), -j 4 (two
mutation workers beside it): `328 passed, 0 failed, 0 skipped, native-ok runs: clang 76, GCC 76`. No M4.6 refusal
(/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s2/test-mutator-a3/step1.log).

## 2. The mutation lane
Tool: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s2/test-mutator-a3/mutate_p.py (session 1's cases, roles and judge; six workers; a role has one mutant in flight). Five finished
mutants of session 1 rerun here: 5/5 same kind and detail [R]. The kept Viper and maps (c23) of the 28 tests are identical to
the merged build's (edg-backend-6/vpr), paths normalised: 56 of 56 [R].
- Group 1 [R]: 506 mutants, 430 run (255 of session 1; the rest after a role's first kill not needed): 360 same, 54 new, 11
  lost, 5 invalid. 159 roles: 65 killed, 94 survivor. 28 + 22 base runs "same" (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s2/test-mutator-a3/mut-g1.jsonl, groups.tsv).
- Group 2 (older rows) [R]: 547 of 547: 515 same, 16 verified, 7 lost, 6 new, 3 invalid; 28 bases "same".

## 3. New tests (W/tests/memory/negative/)
| file | expect | twin (tests/memory/) | mutant it kills, measured in c23 and c++20: the mutant VERIFIES |
|---|---|---|---|
| owning_cover_body_param_other_leak.c | leak L22 | owning_cover_body_param.c | leak row dropped; its last conjunct dropped |
| owning_cover_body_route_other_leak.c | leak L32 | owning_cover_body_route.c | the same two |
| owning_cover_mixed_body_other_leak.c | leak L31 | owning_cover_mixed_body.c | leak row dropped |
| owning_cover_body_static_carried_alias.c | permission L29 | owning_cover_body_static_carried.c | the one apartness row (h against r->q under !C) dropped |
| owning_param_nobody_route_null.c | null-dereference L25 | owning_param_nobody_route.c | null test of the assumed routed block clause replaced by true |
| owning_param_nobody_leaf_null.c | null-dereference L22 | owning_param_nobody_leaf.c | the same |

`--check-headers`: 11319 of 11319 ok. The six through `run_tests.py` on frozen/m: 12 passed, 0 failed. Lint on their Viper:
12 files clean [R]. Control for the alias test (the same file with `o->q = NULL;`): verified in both modes [R].
Changes after a first run, for the reviewer (all NEW files; no expect line of an existing test):
- The three leak drafts were run as drafted first (leak at L21/L31/L30, both modes, each verifying without its leak row).
  Then the dropped `malloc` moved under `if (.. != NULL)`: as drafted, the leak also occurred on the path where the handed
  block is null, so a leak row with the last conjunct of its exemption dropped still reported it ("same"). Reason is in each
  header; lines moved (header note line, closing brace).
- The two null tests first read `int y = **q;`: warning #550-D failed c++20 in the harness. Now `**q = 2;`; same expect line.

## 4. The 94 surviving roles of group 1 (rows Commit 1 changed)
**Leak rows, 5 roles** (3 row-dropped, 2 conjunct-dropped): closed by the three leak twins [R].

**Return rows, 70 roles** (51 assert-dropped, 8 bound-widened, 11 guard-true on `assert`):
- Correction of report 10's [I] "co-reporting": each of foreign, param_unheld, route_unheld, static_written_interior fails at
  exactly ONE row (the token row) in the base run [R]. Their other rows are unexercised there, not co-reported.
- Body whose `ensures` carries the clause (uncarried, mixed): a lost return row does not let a wrong program verify, the
  postcondition cross-check still errs (`internal`). Measured on five wrong programs (alias, uninitialized, interior, array,
  cells; body_param form): with the failing rows dropped, the `ensures` still fails [R]. No twin.
- All-carried body (static or owning parameter; the conjunct is `true`, the rows are the only check): carried_freed and
  static_carried_freed each need five rows dropped before they verify [R: co-reported, no twin]. Sole-row cases tried: the
  apartness against another `ensures` site is one (new alias test). Uninitialized and given-away cells are also reported by
  the leak row [R]; interior, array and foreign pointer are refused at the store into the owning field [R]. No twin.
- `X != null` under the guard `!(X == null)`: a tautology [R, row text].
- guard-true on `assert`: a stronger row, fail-closed; no new error in the tests [R].
- validity, value range, `lvloc`, apartness against the carrier's, the static's or the result's block: no wrong program
  found; the first three hold of every value [I]; in the apartness cases the block's token is held and not exempt, so the
  leak row reports [I, by analogy with the two measured leak cases].
- Advisor Q6 condition (2), all site rows under `false` [R]: owning_cover_body_carried_freed and _static_carried_freed
  VERIFY; owning_cover_mixed_body_interior loses permission@L26 (the error moves to the postcondition, Viper line 51). Each
  carrier kind has a test that misses its `expect:` line.

**`ensures` rows, 19 roles:**
- clause-dropped, 2: bodied functions without a caller (only a caller assumes the clause) [I]; lint clean [R].
- guard-true, 3: two closed by the null tests [R]; the third (mixed_nobody_leak V49) is refused by the lint's contract rule [R].
- amount-raised, 5: three (cover_read_*) refused by the lint's routed-read rule [R]; two (carried_drop V41, wf_two_fields V40)
  lint clean: they raise the result's `lv` share (`out_0` to `write`), an element of every `owns(*r)` clause, not Commit 1's
  [I]; no wrong program built [I]. No twin.
- bound-widened, 9: a weaker assumed clause, fail-closed for a caller [I]; lint clean [R].

## 5. Group 2's survivors (515): listed, not twinned
Rows identical in the frozen base's Viper (the diff that defines group 1), so older than Commit 1 (record 0067 item 10, M4.8's
list): 275 assert-dropped, 143 guard-true, 46 bound-widened on return rows; 9 + 2 + 10 on pairwise rows; 11 conjunct-dropped;
15 exhale-dropped; 4 on leak rows (cover_caller_free V230 row and conjunct, cover_fresh_leak V272, carried_leak V157).
Lists: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s2/test-mutator-a3/groups2.tsv, groups2-by-test.tsv.

## For the orchestrator
- No decision needed. Suggested line for internal/notes/m4.8.md (not written; not my file): the lint is clean on an assumed
  ROUTED block clause whose null test is replaced by `true` (leaf_leak, route_leak, route_member_free) [R]; a caller's null
  path is then pruned. Only the two new null tests carry it.
- W/build/vpr now holds my last run's 12 files (run_tests.py rewrites it); `check.sh` regenerates it.
- Processes: none of mine left [R]. Helper files: S2/tools/wrap_run_tests_a3.py, env-rt-a3-m.sh.
