# test-mutator-b report 2: the written-fold pair (S18 session 2)

**Drafts stand, headers 15364/15364 [R].** `drafts-u/tests/memory/own_via_cond_fold_above.c` and `negative/own_via_cond_limit_fold_above.c` (`permission @ L40`).
On w0: the must-verify is `permission @ L41` (the old false alarm), the pin as registered. On u1: both as registered, both modes; compiles with gcc-16 and clang-21 [R].
This corrects report 1's row on the written `fold`: it does fail when the wrongly opened list hangs below the folded node; my probe did not have that shape.
Owed on u2: the `case` pair, this pair, then B and C. `gen.py` generates neither pair.
