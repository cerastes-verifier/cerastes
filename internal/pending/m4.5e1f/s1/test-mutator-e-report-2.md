# test-mutator-e, M4.5e1f s1: report 2, question 1919's test changes (2026-12-27, 04:35Z to 04:42Z)

S = build/m4.5e1f/s1, M = S/test-mutator-e, T = S/cp-wt/tests/memory. New binary S/frozen/p2 (copied from cp-wt/build; sha b50589eb...), base S/frozen/d2.

## Changes (only my own uncommitted tests; now 18 files)
1. `struct_array_copy_after_keep_pointer.c` -> `negative/..._pointer_pin.c`, `permission @ L27`, twin struct_array_copy_after_keep.c (1919, M8, why).
2. `negative/..._pointer_vacuity.c` removed. New: `..._pointer_local.c` (`*d = *s`, the source the only atom; one function into a local, one into a malloc'd object) and `negative/..._pointer_local_vacuity.c` (`check @ L31`, `L45`).
3. `negative/..._pointer_gone.c` (still `permission @ L36`): now keeps `s->a[0]`, not `s->a[2]`. Under the first slot, keeping a[2] failed the copy by itself, so the take was not the reason. Its `twin:` is the new `..._pointer_first.c` (the same without the take; verified on d2 and p2). The `ensures` line of both is a comment (below).
4. `negative/..._two_ranges_pin.c` KEPT, `Pins:` comment cites 1919: it holds a second READ atom (the unguarded `t = *s`), the new pin a second OWNED one.

The index of cp-wt still has `add -N` entries for the two removed paths (status " D"); I did not unstage them. M/gen.py is stale for the pointer files (gen2.py).

## Finding (older than this session, fail closed; not Part C's)
`void f(int *d, int *s) requires(owns(*d) && owns(*s)) ensures(owns(*d)) { keep_slot(s); }` is refused: `permission`, "returns without owning `*d`". `d` is never lent. Same on S/frozen/base and p2, and with structures (M/probe/cells.c, ranges.c). No copy is involved. Not checked whether it is question 394's family. It made my first `..._pointer_first.c` fail (a wrong prediction); hence no `ensures` there and in the gone twin.

## Results
- --check-headers: 14373 of 14373 ok, 0 orphan goldens.
- The 6 changed or new files, both modes, at their `expect:` lines on p2 (M/run2-p2.log, run3-p2.log). d2: pins, gone, first as expected; local and its vacuity twin report `permission` at both copies.
- Section 5: 12 of 12 inside (M/times2-table.txt; max p2 8.7 s, base 5.6 s).
- By emission (p1 M/vpr, p2 M/vpr2): the 13 other files are byte-identical in both modes. pin, first, gone hold no statement.
- Smoke probes (M/smoke2): local and its vacuity twin, 8 of 8 reported.
