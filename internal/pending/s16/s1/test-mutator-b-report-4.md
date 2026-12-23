# test-mutator-b2, report 4 (S16 session 1, lane B after Commit 2), written 2026-12-22T21:57:45Z

## Outcome
- Step 1 done: one new pair for 19a's cell place as the asking place; passes on b1 in both modes, base is a false alarm. Files for Commit 2m.
- Step 2 done: 342 mutants on Commit 2's changed rows, 0 invalid, **no mutant makes any of the 10 twins verify**. No further twin needed
  (my judgement, reasons below; the equivalence reasons are partly [I]). Commit 2m is the pair only.
- One decision for you: whether the family reasons below are accepted as "a stated reason" (record 0067 item 10) for the 100 new unkilled groups.

## Files for Commit 2m (untracked, the only files of mine under tests/) [R: git status --short tests]
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/tests/memory/heap_loop_null_root_receiver_cell_place.c : verified, native-ok
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/tests/memory/negative/heap_loop_null_root_receiver_cell_place_wrong.c : error check @ L38, // twin: the positive

## Step 1 [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b2/pair_b1.log, pair_base.log, prereg.md]
- Pre-registered in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b2/prereg.md before any run; no expect line changed.
- b1: 12 of 12 harness items (verify c23 and c++20; native-ok clang and GCC on the positive); about 98 s wall for the pair.
- base: exit 3 (not.wellformed, unmapped) plus a false permission at L32 (`*r = i`), both files, both modes; the twin also shows check@L38.
- --check-headers: 11021 of 11021 ok, 1 skipped.
- The positive is v4 of report 3; r's place is the cell place (`!tk_h3`) with the null-tested receiver conjunct (b1 Viper V143 of the twin).

## Step 2, the lane [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b2/rcv.jsonl, gen.jsonl, owed.md, lane.py, lane.log]
Tests: Commit 2's nine new must-fail tests and the new twin, c23, rows of frozen/b1's Viper.
**Scope.** viper_mutate counts 43 mutants on the expected line's rows and 918 with --rows all. I took the rows Commit 2 changes (b1 line != base
line: invariants, the body's back-edge `assert`s and write `if`s; 5 to 15 per test). lane.py (scratch) reuses viper_mutate's generator, runner and judge with
those lines as targets; one lane-b.slot flock per Silicon run, one job, 34 s longest run.
**Left out:** every unchanged row (918 minus the changed-row mutants: older text); c++20; exhales (none changed); generic classes on the `if` lines.
lane.py asserted on every changed line that removing the new null tests gives the base line back exactly, in the same place (V-B).

| set | mutants | killed | survivors |
|---|---|---|---|
| generic classes on changed rows | 234 | 85 | 149 |
| the new conjunct: dropped per line (78), dropped everywhere (10), `==` for `!=` in the null test (10), Commit 2 undone (10) | 108 | 19 | 89 |

**Commit 2's own change is exercised.** Undone: 8 of 10 tests fail (new permission). Test reversed: 9 of 10. The two that do not notice the
undoing are alias_freed (p is non-null there, by design) and null_write (its error is the write through p, the same on base).
**The older S11 conjunct** (dropping the whole `O != null ==> recv != recv_O`): noticed only by alias_freed, on the loop's `acc` invariant (V117).
There the mutant fails on loop entry, "insufficient permission to access v_x.v_int" [R: probe_alias.py]: fail closed.

## The survivors (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b2/owed.md: 150 (class, row shape) groups, 100 unkilled; --new-vs the base regeneration calls all 100 new)
"New" only because the row now carries the test: each surviving row is its base row plus the null test(s).
| family | new groups | verdict |
|---|---|---|
| conjunct dropped, per line or everywhere | 40 | equivalent on these programs: the places are distinct by permission or by allocation, so the guard without the conjunct holds in the same states. Where they alias, dropping asks at loop entry for more than is held (above): fail closed |
| guard replaced by `true` | 23 | stronger rows (checked, or demanded, in more states): cannot make a wrong program verify [I] |
| amount raised to `write` | 6 | stronger; every cell here is held whole |
| `assert` dropped | 11 | back-edge rows whose condition is also in the loop's `invariant` list, which Silicon checks itself (S11 report 1, G2, G5 to G8) [I] |
| conjunct dropped, bound widened, clause dropped | 20 | range and flag rows cannot fail (a held cell changes only by a checked store or a call that carries the fact; S11 G5, G6) [I]; value rows are vacuous (full permission, `none < k < write` false); the few `acc` survivors (alias_freed V117, its guard false there) are vacuous [R: detail.py] |

So: equivalent or stronger, none needs a twin, and the row bodies are older text (S11 and before); Commit 2 added only the guard's null test.

## Not run / deviations
- Not the whole-row lane (--rows all on unchanged rows), not c++20 mutants: left out as above.
- Local machine only (the box was not used). No process of mine is left; my work/ and tmp/ directories are removed. The java/z3 seen running after
  my lane ended were test-mutator-a2's (their .vpr path), not touched.
