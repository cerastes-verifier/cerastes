# test-mutator-M instance 5: report (M4.8 session 2)

## Verdict
Items 1 to 3 are done as far as said below. No wrong program verified on the unmutated tool. Six programs are owed as must-fail twins (test-mutator-V).
Item 3: the open count is the same under both keys (1,065 covering units; 1,179 in all). Item 2's runner is written and dry-run, not started. No tracked file changed.
(Paths are under W/build/m4.8/s2/.)

## Item 1: the three named entries (hand mutants on the base's Viper; runner lane-m/named/hand.py)
Recorded kills, all repeated (recorded.out, chain.out): offset_of extra disjunct (both tests verify); 439 (b) guard -> true (route and leaf verify);
read chain: about_zero's chain -> 0 verifies; on the probe range_bad.c, RANGE arm lost and chain -> 0 both verify.

### Programs for test-mutator-V (under lane-m/named/probe/; each: unmutated gives exactly the one error on the frozen base in c23 and c++20; the named mutant verifies, run in c23 only)
| program | expected | mutant that only it (of what was tried) notices | writer |
|---|---|---|---|
| range_bad.c | invariant-entry at `*r == 0` | RANGE arm of the read chain lost, clause line (copies.out / chain.out) | read chain, range arm |
| prior_range.c | overflow at the `n + 2147483600 > 0` clause | RANGE arm lost in the next clause's prior | copy: prior |
| prior_token.c | overflow at the same clause | token-free arm lost in the prior | copy: prior |
| pred_unfold_null.c | null-dereference at `v = n->value` | predicate body's `p != null ==>` -> true | lower.cpp 11375 |
| pred_two_null.c | division-by-zero at `1 / d` | `(p != null) ==> acc(lv)` of two instances -> true ==> | instance_unit, lower.cpp 11129 |
| handback_guard.c | leak at the closing brace | the user's guard dropped from the return leak row's term (handback.out) | leak_exemption, site guard |
They need `// twin:` passing partners and the usual headers; the line numbers move with the header. Only c23 is in their `// mode:` today.

### Null tests in assumed clauses (lane-m/named/guards.py, guardrun.py; guardrun.jsonl)
Method: every null test in a requires/ensures/invariant/predicate body of the base's Viper, 84 shapes (clause, method kind, form, guarded side); one test at a time, all sites of the shape
in it replaced (guard -> true, `x == null ||` -> false). `requires` of a bodyless function is a CHECK, not assumed: leave those shapes out.
- Noticed by some test: the writers wf_expr, the user's clause guard (site_guard), payload-leaf guard, alloc methods, loop invariant rows.
- No test noticed (6 tests a shape; 30 for the shapes that could matter): the predicate body guard and instance_unit (both now have programs above).
- The other unnoticed shapes are facts about `len`/`member`/`offset_of`/`block_of` of null, apartness, or `acc` of one derived location. That they cannot hide an error is my READING, not shown.
  Not claimed: that no test in the corpus notices them.

### Copies of an invariant
The prior-line mutants are unnoticed by about_zero and range_bad themselves (chain.out); the two programs above notice them. A user clause has no separate entry or back-edge line in the
Viper looked at (Silicon checks the `invariant` itself). Copies in other loop shapes (continue paths, written atoms) were not mutated.

### Exemption terms (exempt.py, guardrun.py --table exempt; exemptrun.jsonl)
- The entry's own mutant (an extra offset_of disjunct) is noticed (above). Every term writer of leak_exemption and loop_token_exemption stands in a leak row that some must-fail test watches.
- A second mutant, the writer's GUARD dropped: 29 shapes; noticed 1 (global owner, `held_`), 27 unnoticed with up to 8 tests each, 2 not measured. Among them `kt > none`, the separation
  conjuncts, `exm_`, `offset_of == 0`. NOT DETERMINED whether those are equivalent (guard always true where a token is held) or missing twins. handback_guard.c closes the user-guard case only.
- NOT mutated: predicate_leak_rows (`forperm x [P(x)]`), keeps_leak_row and kept_end_rows (walk rows).

## Item 2: tests/long (lane-m/longrun.py, long_groups.py, long-targets.tsv). NOT STARTED
- Targets now follow item 20's unit (origin with jump, class, category, message): 154 units without a kill, 432 mutants (at most 3 a unit; a unit stops at its first kill), 30 tests.
  (From the results at 5,883 of 6,249 tests of phase 1.) Dry run with the lane's frozen viper_mutate.py: all 432 mutants found.
- At phase 1's end: fetch out/*.jsonl -> all.jsonl; rerun S/origin/origins.py; `python3 lane-m/long_groups.py --results all.jsonl --origins origin/origins.tsv`.
- Start (after run.py ended: run.py takes up to 64 jobs itself):
  scp lane-m/longrun.py lane-m/long-targets.tsv matt@clang4.cpp.al:cerastes-lanes/m4.8-mut/
  ssh matt@clang4.cpp.al 'docker update --memory 160g --memory-swap 160g cerastes-m4.8-mut && docker exec -d cerastes-m4.8-mut bash -c "python3 /lane/longrun.py >> /lane/longrun.log 2>&1"'
  (the container is at 120 GB today). Progress: long-progress.txt. At most 24 runs, 1800 s; resumable.

## Item 3: the table by message (lane-m/bymessage.py, `--self-check` OK). Results: 65,555 mutants (5,883 of 6,249 tests of phase 1)
| key | units (covering) | open covering | open strengthening | origins without a mutant | open in all |
|---|---|---|---|---|---|
| (i) origin | 1,721 (1,539) | 1,065 | 85 | 29 | 1,179 |
| (ii) origin + first caller for the five helpers | 1,723 (1,541) | 1,065 | 85 | 29 | 1,179 |
- Where they differ: two units, both killed under either key, split in two, each half with its own kills: lower.cpp:6786 (freeze-exit-write; callers 7219 and 7337) and lower.cpp:5150
  (assert-dropped leak; callers 6048 and 6374). So (ii) costs nothing today and is the stricter key; I would take it.
- Of the open units, 908 carry a message that some must-fail test expects, 242 one that none does (these two count the 85 strengthening too). 11 survive only with a new error.
- A choice of mine to confirm: item 20 names "a dropped row"; I hold `bound-widened` (a weakened row) to the same rule. Accepting `new` for it: 1,062 instead of 1,065.
- 75 results have no origin (walk/freeze/chain lines of tests run after origins.py): 6 open units among them; gone when origins.py is rerun.
- Files: lane-m/bymessage-origin/ and bymessage-caller/ (units.tsv, open.txt with one example each and whether a must-fail test expects the message, forms.tsv, summary.txt).
  Forms: 163 of 474 units with a kill have a form without one.
- The decreases rows: the unreached list holds TWO measure origins, not three (loop 36708, pure function 42971; the third measure origin, 41040, has mutants). The tests exist: by hand, dropping the
  loop's `decreases` loses for_decl_jump_termination.c's termination error, and dropping the function's makes pure_tri_same_argument.c verify (copies.out). What is missing is a mutant class
  (measure-dropped for loops and pure functions, in viper_mutate.py): not built; say if it should be.
- The other 27 unreached origins are exhales before one jump, call_atoms and owner rows: listed in open.txt as `(no mutant)`; no tests proposed here.

## Not done
No twin file written (test-mutator-V's). No change to viper_mutate.py or its self-tests. The whole reading of the open units. counsel calls: none.
Processes of mine: none left. Verifier runs: at most 2 at once from me.
