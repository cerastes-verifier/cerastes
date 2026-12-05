# test-mutator-5 report

Nothing in src/ or scripts/; no `expect:` line of an existing test touched; no git state change. No process of mine is left running. The `uptime` load figures come from the run's own log (build/m4.5e2/s5/tm5/time.log, harness.log).

## Task 1: the leak twin cut down (tests/memory/negative/merge_sort_array_leak.c)
Replaced by `merge` alone with `merge_rec` and `copy_rec` declared with their contracts and no bodies (build/m4.5e2/s5/tm4/probe/leak_small.c under the usual five header lines). Kept: the name, `// expect: error leak`, `// mode: c23, c++20`, the `twin:` line (now `tests/long/memory/merge_sort_array.c`, see Task 2). The `Pins:` line is the old one with the reduction stated (it no longer says "the helpers and `mergesort` are untouched").
**Expect line corrected once (new test): `leak @ L71` -> `leak @ L52`** (the closing brace of `merge` moved because the file is shorter). No other correction. The old file is kept in build/m4.5e2/s5/tm4/merge_sort_array_leak.c.orig5.

A finding that matters for timings: the time of this file depends on its layout, not only on its content. The same program with the text laid out one way took 89 s (the probe leak_small.c, c23) and 110 s (probe plus the five header lines, brace at L53), and laid out my first way (no blank line before `}`, none after, brace at L52) **422 s and 431 s (c23, twice, load 2.5 to 5)**: same program, whitespace only. I tried one more layout (the 110 s file with the blank line before `merge_rec`'s declaration removed, so the brace is at L52), c23 **81 s**, and kept that one. The layout of the kept file is the probe's (a blank line before and after the final `}`), so do not "tidy" those blank lines or the line count: the c23 time changes by a factor of 4 to 5 (Z3 sensitivity to positions; this is a fact for the page on timings, and a second reason not to read one run as the file's time).

## Task 2: times, each file alone, one at a time under the lock (`build/cerastes verify --std=<mode>`, wall seconds; load average (1 min) at the start)
| file | c23 | c++20 |
|---|---|---|
| tests/memory/merge_sort_array.c (now tests/long/memory/) verified | 78 s (load 1.75) | 40 s (load 3.2) |
| merge_sort_array_wrong.c (postcondition of `copy_rec`) | 72 s (load 4.7) | 33 s (load 5.1) |
| merge_sort_array_flip.c (two preconditions of `merge_rec`) | 71 s (load 5.4) | 86 s (load 4.2; 34 s in report 4 at similar load: the one outlier, not repeated) |
| merge_sort_array_leak.c (the cut-down form, L52) | 81 s (load 2.4) | 25 s (load 2.5) |
(The first leak version, 431 s c23 / 45 s c++20, is above. The 81 s and 25 s are from `build/cerastes verify` on the final file.)
Harness: `CERASTES_JOBS=1 python3 scripts/run_tests.py --long -v` over the long positive file and the three twins: **16 passed, 0 failed** (both modes of each, native-ok clang 2 and GCC 2), real 6m33s, load 2.4 to 3.3. `python3 scripts/run_tests.py --check-headers`: 7336 of 7336 headers ok.

**What moved.** merge_sort_array.c took 78 s alone in c23 (over the briefing's 60 s line, and 120 s under a loaded full check is likely: the insertion sort's lesson). It MOVED to tests/long/memory/merge_sort_array.c with `// timeout: 900` as its fifth header line (the same place as insertion_sort_array.c; the file is otherwise unchanged). The original tests/memory/merge_sort_array.c is deleted from the working tree with `rm` (it is untracked/new, so nothing to stage; if git shows it, drop it). The three twins stay in tests/memory/negative/ and their `twin:` lines now read `tests/long/memory/merge_sort_array.c` (the only edit to them). No other file refers to the old path (grepped the tree, the other worktree .claude/worktrees/m4.5e2-s5-audit has a copy: not mine).
**Twins over 60 s, for the orchestrator to decide:** wrong (72 s c23), flip (71 s c23, 86 s c++20 once), leak (81 s c23). All under 120 s alone; wrong/flip have no short form yet (a reduction like the leak's, `merge_rec`/`copy_rec` alone with bodies, would be needed; not attempted). Under the full check's load the c23 times may pass 120 s, as the insertion sort's did.

## Task 3: tests/memory/negative/heap_array_consume_then_free.c (`expect: error invalid-free @ L22`)
`python3 scripts/run_tests.py -v`: both modes PASS. The driver's line, identical in c23 and c++20 (`build/cerastes verify --std=c23` and `--std=c++20`, one line each, no note lines):
`tests/memory/negative/heap_array_consume_then_free.c:22: error: invalid-free: frees `p` while a pointer to it may still be in use elsewhere`

## Files I hold and changed
tests/memory/negative/merge_sort_array_leak.c (rewritten), tests/memory/negative/merge_sort_array_wrong.c and _flip.c (`twin:` line), tests/long/memory/merge_sort_array.c (new, moved), tests/memory/merge_sort_array.c (removed). State: build/m4.5e2/s5/test-mutator-5-state.md. Scratch: build/m4.5e2/s5/tm5/ (time.log, harness.log, consume.log, leak variants).
