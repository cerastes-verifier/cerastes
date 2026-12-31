# test-mutator report 4 (S20 session 2): the last pairs and the mutation run
All [R] unless marked. W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20. No counsel calls. Uncommitted, for Commit 3L (all under tests/memory/):
- loop_below_global_main.c and negative/loop_below_global_main_wrong.c (check L24). rt2: `12 passed, 0 failed, 0 skipped, native-ok runs: clang 2, GCC 2, time scale 1`.
- loop_below_nest_moved.c and negative/loop_below_nest_moved_wrong.c (check L35): NEW, to close a survivor. Same last line.
Headers: 16679 of 16679 ok.

## Mutation run (viper_mutate.py, frozen/e2 texts, private vpr dir, lane cerastes-s20, 4 jobs, 15:26Z to 16:05Z)
17 must-fail tests (every negative/loop_below_*.c): 287 mutants, 42 killed, 245 survive, 0 invalid (the two late twins were run again: their first .map had absolute paths, my error). Main run done 15:55Z; nothing left unrun.
(assert-dropped 17/53, bound-widened 21/24, exhale-dropped 0/168, guard-true 4/0, killed/survived.)
The tool mutates no `li_` line (0 mutants), and no survivor sits on a line the frozen base lacks (base texts of the same files, frozen/base, c23): none is owed by this part.

## Hand mutants (c23, direct Silicon, one at a time under memrun; 63 of them: test-mutator/mut/hand-all.tsv, plus nest_moved drop-all)
| mutant | positives | outcome |
|---|---|---|
| value row(s) dropped, all and one at a time (28) | before_start, from_zero, index, nest, range, range_four_members, size_t, three_members, unsigned, whole, global_main, nest_moved | every one fails |
| `k < li` to `k <= li` | each of those but nest_moved | every one fails |
| ghost read as the current index (what old[lh](i) would read) | each of those but nest_moved | every one fails |
| ghost assignment moved behind its label | index, nest | VERIFIES: equivalent (straight-line code, the index does not change in between) |
| the nested `li <= i` dropped | nest (each and all), range, range_four_members | VERIFIES: redundant there; the inner loop has its own pair, whose `li1 <= i` with li1 >= li0 before the loop gives it |
| the same | nest_moved (the inner loops have no pair) | each of the 3 and all together fail |
So loop_below_nest.c does NOT fail on the nested line, against the briefing's expectation; nest_moved is the test that does.
The row under a guard: the guarded rows of range_four_members dropped, it fails.
No process of ours is left on the lane (0 viper_mutate, 0 silicon) or here; the container stays.
