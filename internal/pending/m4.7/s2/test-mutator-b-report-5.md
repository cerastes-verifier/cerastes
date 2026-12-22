# test-mutator-b report 5 (M4.7 s2): the late items before Commit 1

1. [R] `Pins:` now says `"Not built" (until Part X)` in `fnptr_static_owning_{member,pointer,reached}.c` (comment only).
2. [R] `fnptr_site_invariant.c:24` (`bound-widened`) needs no reason of its own: its row has the same folded shape as
   the one in `fnptr_invariant_designator_ne_broken.c`, whose two such mutants are now killed, so the group is closed
   (the two in `fnptr_site_invariant.c` itself still survive inside a killed group). `fnptr_site_check.c:22` stays as an
   equivalent mutant: `check(f == pos || f != pos)` is true whatever `f` holds, so dropping its row cannot change any
   verdict.
3. [R] `fnptr_invariant_designator_ne_broken.c` and `_broken.c`, W's versions, by `c1-wt`'s `run_tests.py` on
   `frozen/c1/cerastes`: 4 passed, 0 failed (`c1/run-late.log`). `c1-wt`'s own copies are older (`ne_broken` absent,
   `_broken` without the new body line); I changed nothing there.

No process of mine is left.
