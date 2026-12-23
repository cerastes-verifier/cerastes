# test-mutator-a: the Needs runs (advisor report 1), S16 s1

One run at a time under lane-a.slot; frozen/base. "hand" = the emitted c23 .vpr edited by test-mutator-a/hand.py, direct Silicon.

## Need 1: the two-leaf cover in the narrower form: **the contract is well-formed; both outcomes as pre-registered** [R]
Hand edit (`hand.py`, the one conjunct `==> true` -> the clause as written, `*r` read through record 0054 item 7's
routing as the lowering emits it: `cov ? (res == &s->m ? s->m : s->k) : *res`), c23, direct Silicon, whole file
(both contract methods' `__wf` included):
- `owning_param_nobody_leaf`: `verification successfully`, 5 s (`hand/leaf.N.log`).
- `negative/owning_param_nobody_leaf_leak`: exactly one error, `forperm t: Ref [t.tok] :: false` in `use` (its leak
  row), 6 s (`hand/leaf_leak.N.log`). No "Contract might not be well-formed": no routing change or refusal needed.

## Need 2: the mixed cover (`struct pair { int *a CERASTES_OWNING; int *b; }`, C = `s != NULL && r == &s->a` only) [R]
Files: `tests/memory/owning_cover_mixed_{nobody,body}.c`, twins `negative/owning_cover_mixed_nobody_leak.c`,
`negative/owning_cover_mixed_body_interior.c`. Both positives call `make` twice and free each result.

| file | base (c23 = c++20) | narrower rule by hand (c23) | time by hand |
|---|---|---|---|
| mixed_nobody (two calls) | invalid-free L25, L27 (15 s) | **verified** | **41 s** |
| n/mixed_nobody_leak | invalid-free L25, no leak (5 s) | one error: `use`'s leak row (`forperm`) | 6 s |
| mixed_body (make + two calls) | leak L28 (make), invalid-free L35, L37 (24 s) | **verified** (27 rows rewritten, two returns) | **38 s** |
| n/mixed_body_interior (`s->b = &x`) | verified (wrong) (7 s) | one `permission` at the return L26 ("returns without owning the whole allocation `*r` points to") | 7 s |

Both two-call callers are under 60 s by hand edit (one run each, 1-min load 7 to 8); the 170 s of the first build did
not appear. Constraints met on the way:
- Without a body the mixed contract is well-formed only with the carrier ruled out on the carried term: the pairwise
  row asks `s->a` and `*r` distinct, so the contract needs `requires s->a == NULL` and the tie
  `s->a == cerastes_old(s->a)`.
- With a body, a caller must know `v.a` stays null (`ensures s->a == cerastes_old(s->a)`), else it leaks `v.a` (my
  first draft's error, L37 on the base).
- The interior twin needs `requires s->a == NULL` as well: without it two `permission` errors at one return (the hold
  row, and "returns `s->a` and `*r` as owned allocations, but they may be the same object").

## Need 3: "carried, no body" with `requires(p == NULL)`: **a must-verify candidate exists** [R]
`candidates/owning_param_nobody_carried.c` (`use`: `r = make(NULL); free(r->q);`).
- base (both modes): `invalid-free` L15 (the closure is dropped though nothing covers);
- by hand with `!C ==> clause`: **verified**, 6 s.
Twin `candidates/owning_param_nobody_carried_drop.c` (no free): base **verified** (wrong: 727's shape through a carried
closure, not in any list so far); by hand: one error, the leak row in `use`, 4 s.
