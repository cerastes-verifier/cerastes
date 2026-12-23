# Audit A (S16 session 1, lane A, question 727): the block clause of a covered output atom

Snapshot `11a1032e` against `700f710c`, binaries `S/frozen/a1` (SHA256SUMS checked) and `S/frozen/base`. `S` = `build/s16/s1`,
`L` = `src/vir/lower.cpp` at the snapshot's lines. [R] = read in code or in output I produced; [I] = inferred. 18:52Z to 19:45Z.
Probes `S/audit-a/p/*.c` (61 programs), logs `S/audit-a/out/`, batch lines `S/audit-a/batch*.log`: 86 verifier runs (section 4),
one at a time under `lane-a.slot`.

## 0. Verdict: BLOCKING (one finding: a wrong program verifies on this build and is refused on the base)

**Blocking list:** finding 1 only. `S/audit-a/p/z1_two_params_route.c` is **verified by `frozen/a1` in c23 and in c++20 (exit 0)**
and refused by `frozen/base` (exit 1). It frees a pointer the contract never gave and drops the block the contract did give.
The cause is a reader of `cov_of` that T-A left unchanged by reading only (the routed read, `L` 15517-15528), which the narrower
rule now feeds into a stated clause. The briefing's "known: two `owning` parameters that can each cover one result: exit 3,
before and after" does not hold for this pair of parameters: it is not exit 3 on either binary.

Everything else held: in the other 60 programs no wrong program verified and no block was received twice or by nobody under a
verdict `verified`, on either side of a cover, in C and C++ [R]. Question 727's own program is fixed: `q727_p1.c` base `verified`
(c23), a1 `leak` at L12 (both modes); `p2` (the program the plan's first form verified) base `invalid-free`, a1 `leak` [R].

## 1. Findings

**1. BLOCKING, unsound. Where a cell covers beside a two-leaf structure, the clause of `*r` names the structure's last leaf.**
`L` 15517-15528 routes the read of `*res` under the WHOLE cover (`read = low::ite(cov_of(fa, s, env), routed, read)`), but
`leaf_cover_read` (`L` 12620-12673) builds `routed` from the structure atoms only (12630-12631 skip an implicit atom whose
pointee is not a structure). So where the result is a covering CELL (an `owning int **p`, a `static int *g`), the pointer of
the block clause is the LAST LEAF of the structure, not `*res`. Unchanged code; on the base the routed value stood only in the
guard of `==> true`. Under the narrower rule C is empty here, the clause is stated, and its pointer is the wrong one.

*The wrong program* (`z1_two_params_route.c`, no body, so the text is trusted):
```c
struct cell { int *m; int *k; };
int **make(CERASTES_OWNING int **p, CERASTES_OWNING struct cell *s)
    CERASTES_REQUIRES(s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));
void use(void) {
  int *c = NULL;  struct cell v = {NULL, NULL};
  int **q = make(&c, &v);
  if (q == &c) { if (v.k != NULL) { free(v.k); } } else { free(*q); }
}
```
- Expected (record 0055 item 3 as amended: neither parameter carries a block, C is empty, the clause stands as written): where
  `q == &c` the block of `*q` is the caller's and is dropped (`leak`), and `free(v.k)` frees a plain member's pointer that no
  clause gave (`invalid-free`). A `make` that does `*p = malloc(..); s->k = &some_int; return p;` meets the contract as written.
- **Actual, a1: `verified`, exit 0, in c23 and in c++20** [R `out/z1_two_params_route.a1.c23.log`, `.a1.c++20.log`].
  **Base: exit 1**: `lifetime` L20, `invalid-free` L21 (`free(v.k)`), `invalid-free` L24 [R].
- The text [R `out/z1_two_params_route.a1.c23.vpr` line 60]: `ensures (!((cov ? ((res == &s->m) ? s->m : s->k) : res.v_ptr_int)
  == null)) ==> ...` with `cov = (p != null && p == res) || (s != null && (res == &s->m || res == &s->k))`: where `res == p`
  the caller is handed the token of `s->k`'s block and nothing for `*res`.
- Unsound, not fail closed: a regression of verdict (base refuses the program, for its own false alarms).

*The same reader with a body* (fail closed there, because Silicon's own check of the postcondition stops the body):
- `r1_route_fresh.c` (`owning int **p` beside `static struct cell s`; `*p = malloc(..); return p;`, a correct program): a1
  **exit 3**, `internal check: Silicon's own check of the postcondition of make (... Assertion offset_of((res == SM || res == SK
  || !(P == null) && P == res ? (res == SM ? SM.v_ptr_int : SK.v_ptr_int) : res.v_ptr_int)) == 0 might not hold` and
  `insufficient permission to access loc(block_of(<the same>), -1).tok`, plus `leak` L24. Base: `leak` L24 only, exit 1.
  [R] `out/r1_route_fresh.a1.c23.vpr` line 53 (the clause), 203 (the leak row: the guard is the routed null test, the pointer
  the direct `res.v_ptr_int`), 111 and 187 (the return rows: direct). So the briefing's "one condition everywhere" does not
  hold under such a cover.
- `r3_route_statics.c` (no parameter: `static int *g` beside the same `static struct`, returns `&g` with a fresh block): a1
  exit 3 with the same two messages; base `leak` L24, exit 1 [R]. An outcome outside the tables (common rule 14).
- `r2_route_other.c` (r1 with `s.k = *p;` before the return): `make` verifies on a1, since the last leaf then holds the very
  block; its callers are refused (`free(*q)`: `invalid-free` L38; the drop: `leak` L32) [R].

*Reach* [I]: without a body, two `owning` parameters, one a cell of the result's pointee type and one a structure with two or
more leaves of that type (the leaf cover puts the atom's facts under `!cov`, which is why the contract's own check passes
where two `int **` parameters end in exit 3). With a body, any cell atom beside such a structure (parameter or `static`):
exit 3. On M4.7 also a handed-out `static` structure on a method without a body.
*Fix, either:* (a) route under the leaf atoms' own condition only: per structure atom `ite(<its guard> && (res == leaf_0 ||
...), <its leaves>, read)`, the cell term reading `res` directly; or (b) refuse with a diagnostic (invariant 3) an output atom
that a cell atom and a leaf-cover atom can both cover. With `z1` as the must-fail test (one error for one cause needs the
caller split in two), its control `z2_two_params_free.c` (correct, refused on a1 today: section 4) and `r1`/`r3` as must-verify (a) or must-reject (b).
Not determined: whether other readers of the routed value (the leak row's guard) need the same change; a re-audit of the fix
should rerun `z1`, `z2`, `r1`, `r2`, `r3`, `m1` to `m7`, `l1`, `t1` to `t4`.

**2. SHOULD FIX. `S/tools/classify_va.py` accepts the plan's first, unsound form as kind `carried`.** `cover_ok` (lines 153-160)
asks only that each clause of C be a clause of the method's cover (plus any `!(x == null)` atoms); it cannot tell a term that
carries from one that does not, and under `--new-tests` `guard_ok`/`clause_of` accept either kind at any site.
- [R] `classify_va.py --new-tests il-analyst-a/hand/p2.base.vpr il-analyst-a/hand/p2.A.vpr` (the hand-edited `!cov ==> clause`
  that Silicon verified for the wrong `p2`): `ok ... 1 lines {'carried': 1}`, exit 0. `b1.base.vpr` against `b1.ii.vpr` (rows
  under `g && !cov` for a cover that carries nothing): `ok ... 12 lines {'carried': 12}`, with and without `--new-tests`.
- What it does refuse [R, mutations of the regenerated `owning_field_cover.c.c23.vpr` through `compare()`]: the `!` of the cover
  dropped (13 problems), the cover replaced by `true` (13), one row left under `false` (1). `clause_of` checks the consequent by
  two substrings only (the token and `lvloc(block_of(Q))`): a wrong amount would pass.
- So V-A's result shows "only return rows changed, each under `G && !(clauses of the cover)`", not "C holds the carrying terms
  only". For the five listed programs that is still right: each has one `static` structure with one `owning` member and no
  other implicit atom (one read whole, the others by grep: one `CERASTES_OWNING` each, on a member, and one `static` local), so C is the whole cover. The proof of the rule's key property is elsewhere:
  `owning_param_nobody_arg_leak.c`, `owning_cover_mixed_nobody_leak.c`, the self-test text checks.
- Fix: an expected kind per listed program (and per new test), a mismatch failing; or the limit written beside V-A's result.

**3. SHOULD FIX (tests; invariant 2 is met for each rule, these are missing pins).** No C test has a CALLER of a bodied function
under an uncarried cover (`owning_cover_body_param.c`, `_fresh_block.c`, `_static_written.c` are bodies alone; the self-test
`s16a_body_uncarried_held` has none either, `selftest_cases77.inc` 167-217), although "a body under such a cover hands the block
to its caller" is the rule's new behaviour. Candidates that gave the right outcome on a1 [R]: `b4_body_callers.c` (free: clean;
the `p2` form: `leak` L30; `free(*q); free(c);`: `invalid-free` L37; a false check under `q == &c`: `check` L45; same in
c++20), `s3_static_plain_callers.c`; for the bodied mixed contract `m2_mixed_leak_cov.c` (`leak` L32, both modes),
`m1_mixed_dfree.c` (`invalid-free` L29), `m3_mixed_leak_ncov.c` (`leak` L33), control `m4_mixed_ok.c` (verified).

**4. NOTE (fail closed; older than this change; not in the briefing's known list). A two-level closure under a cover is exit 3.**
`c1_chain_same.c`, `c2_chain_other.c`, `c3_chain_same_only.c` (`struct A { struct B *b OWNING; }`, `struct B { int *x OWNING; }`,
an `owning struct A *p` and `ensures(r, owns(*r))`): `internal check: well-formedness of the contract ... insufficient permission
to access loc(member(loc(member(res, 0), 0).v_ptr_struct_0_B, 0), 0).v_ptr_int`, **on base and a1 alike**; `c4_chain_nocover.c`
(no owning parameter) verifies. Cause [R, `out/c1_chain_same.a1.c23.vpr` line 49]: the dropped conjunct of `r->b` was the only
giver of the cells of `*r->b`, which the next site's guard reads. So the attack "a chain" stops at the contract's own check; the
chain order of `closure_shape` (`L` 24445-24480) is read only. A line for `m8.md`.

**5. NOTE (fail closed). A user's clause in the closure's shape on an `owning int **` is not taken for a carrier from C.**
`u1_user_carrier.c` (`ensures(r, p == NULL || *p == NULL || owns_block(*p))` beside the clause of `*r`, body returns `p`):
`permission` L14 "returns `*p` and `*r` as owned allocations, but they may be the same object" (both modes): both sites stand,
as the record's "another shape" bullet says. Without a body (`u2`): refused, `unsupported_annotation` (no `requires` partner).
`u3_other_shape.c` (an extra guard): the same pair, `permission` L14. The implementer's "a user-written clause of the exact
shape counts" was not shown by any C program of mine. Not determined: which node of the two guard trees differs
(`same_site_tree`); a dump of `j.guards[0].cond` and the user's would settle it. No soundness content either way.

**6. NOTE (time, no soundness content).** `test-mutator-a2/once.tsv`: `owning_cover_mixed_body.c` 68.1 s (c23) / 58.1 s,
`owning_cover_mixed_nobody.c` 61.4 / 63.8 s, against §4's 60 s; measured while my probes shared the slot (load 13 to 18). The
rule is not shown met until both run on a quiet machine.

**7. NOTE for M4.7's Merge M (read only: `git show m4.7:src/vir/lower.cpp` 12536-12640, 24545).** (a) There `cov_of` goes through
`may_cover` and `implicit_cover`; the two pushes belong after that filter, the `leaf_eqs.emplace_back` in the `Cover::Leaf`
branch. (b) On this base a MISSED carrier is fail closed only because a pairwise row follows: `__wf` of a bodiless contract
(`L` 36266-36298) and `block_returns`' separation row (u1 above). Record 0076 item 8 draws no pairwise row for a block site
rooted at a `static` local on a method without a body, so there a missed carrier states the block twice in a trusted
postcondition: two full tokens, `false` for every caller where the cover holds. Merge M needs a self-test whose text shows
`!C ==> <clause>` for a handed-out `static` with an owning member on a bodiless method, and an internal error, not "uncarried",
where the type has an unmarked owning leaf at the matching place and no site in the closure's shape is found. "Never drop
without a body" must not be written there (the same reason). (c) Finding 1 reaches further there: a handed-out `static` structure on a method without a body.

**8. NOTE (my own run).** One batch (`batch4.log`) was started with a bare `&`, against common rule 3's wording; it ran one
verifier at a time under the slot and ended by itself. No process of mine is left (`pgrep -af audit-a/run.sh`: empty). The s16
worktree shows `scripts/lint_*.py` modified and `scripts/testdata/s16/`: not mine, not touched.

## 2. The attack list, item by item

1. **The carrier's identification** [R code, R runs]. `carries_block` (`L` 24482-24499) accepts a site only if it is another
   `ensures` block site at exactly (j's root; j's path, the leaf's, b's steps after o's path) whose guards are j's own, node for
   node, then one `E == NULL` (false) per loaded pointer, root first. Such a site is a stated conjunct of its own (it cannot be
   dropped itself: a written atom on an `owning` parameter's root is refused, `x1`, exit 2 [R]), and under the term's condition
   its pointer is b's cell: it hands over at least what b would. Anything else is "uncarried": both clauses stand and a
   pairwise row reports the pair. Runs: several leaves (`t1` verified; `t2`, `t3`, `t4` refused), nested leaf (`m7`), mixed
   (`m1` to `m6`), array pointee through `adda` (`a1_arr_dangling` `permission` L17; `a1_arr_ok` verified), another shape (`u3`),
   the closure's shape by hand (`u1`, `u2`), output atom on a member path (`g2`: `leak` / clean), guarded output atom (`g1`:
   `leak` L15 / clean). Marked sites: a `ref_to_uninit` owning member (`k1`: `permission` L14; `k2` without a body: `leak` L22, `invalid-free` L28, the free clean), a `must_init` owning parameter (`k3`: body and free clean, `leak` L32, errors L38, L39), a `ref_to_uninit` owning parameter (`k4`: `leak` L24, `invalid-free` L31). Not run: a counted block, vlibc's allocator, a refused closure (section 5).
2. **A function without a body** [R]. One `int **`: double free (`n1`, both modes), use after free (`n3`: `lifetime` L12), freed
   only where the result is the argument's cell (`n4`: `leak`, both modes), `p2`; a structure with plain members (`n5`: `leak` /
   verified); carried and tied (`n7_carried_tied.c`, both modes: the free verifies, the drop is `leak` L25, the second free
   `invalid-free` L32); carried with `ensures(p->q == NULL)` alone (`n6`): the contract fails its own tie row, fail closed. Two `owning`
   parameters: a cell beside a two-leaf structure is finding 1 (`z1`: verified, wrong); two `int **` (the known exit 3) were not rerun. Received twice: for a contract that passes `__wf`'s pairwise row the
   two sites' guards exclude each other where the cover holds, so `!C ==>` changes nothing there [I]; `d4` (the implementer's):
   `permission` at the contract.
3. **Pairs of files** [I, from the three readers; st2 rerun]. For a cover a declaration can see, body and declaration compute one
   C from one contract. All terms carry: a verified body has C or a null pointer at each return (rows under `g && !C`, no
   exemption: `t4` `leak`, `owning_cover_body_carried_leak.c`), and the declaration assumes `!C ==> clause`. C empty or mixed:
   the body's own postcondition is the declaration's. `q727_st2.c`: `permission` L17 on a1 [R]. Not run as pairs.
4. **The body's side** [R]. Several returns (`b1_paths`: `permission` L20), `goto` to a return (`b2_goto`: `permission` L21),
   the cell returned untouched (`b3_unchanged`: `permission` L9), an alias of the owning member returned through the plain one
   (`m6`: "returns `s->a` and `*r` ... may be the same object"), a void function with an output atom on a parameter (`v2`: the
   drop is `leak` L26, the free verifies, both modes; base: `leak` in the function itself, `invalid-free` at the correct free, nothing for the drop), `main` (`s4_main_leak`: `leak` L29, both modes), a
   `static` whose plain member keeps a handed-out block (`s1`: three errors), the static owner's block freed by a caller (`s2`:
   `permission` L28). Not run: `break` to a return.
5. **The unchanged readers of `cov_of`**: finding 1 (15517-15528). 13097, 13253, 23063: read, nothing found.
6. **`classify_va.py`**: finding 2. Its results reproduced: section 3.
7. **C++**: 12 runs, each equal to its c23 run (`z1` verified in both, `n1`, `n2_vac_cov`, `n4`, `n7`, `b4`, `m2`, `t2`, `u1`, `q727_p1`, `s4`, `v2`).
   **Vacuity**: a false check after the call is reported on both sides of the cover: `n2_vac_cov` / `n2_vac_ncov` (no body),
   `m5_mixed_vac_cov` / `_ncov` (bodied mixed), `n7` L40 and L50, `b4` L45, `n6_carried_post_null_vac`.
8. **M4.7**: finding 7.

## 3. Claims reproduced, and not

Reproduced [R]: SHA256SUMS of `frozen/a1`; `lane-a`'s `src` equals the snapshot's (`git diff 11a1032e -- src`: empty); the
self-test on the frozen binary (`audit-a/st`): 4850 lowering cases, 1418 rejections, 0 problems; against `S/base/st` exactly the
three cases of `va-selftest.txt` differ (13 / 13 / 26 lines, `carried`), 12 new; `classify_va.py --list va-list.txt --dirs
S/base/vpr il-analyst-a2/vpr`: 10 files, 0 failing, 52 only new, 182 lines `carried`, 5 changed / 5 listed / 0 outside; the
frozen binary's Viper for `owning_field_cover.c` (c23) is byte-equal to the regeneration's file, and the test verifies; `p1`,
`p2`, `st2`, `b1` on a1 as reported; `p1` verified on base. No `inhale`, `assume`, axiom or domain in the diff of `src`; none
in the Viper of my probes or of the new tests; no existing test modified (26 files added, none changed).
Read from others' logs, not run by me: the 26 new tests in both modes on `frozen/a1` (`test-mutator-a2/once.tsv`: 52 `ok`);
Silicon on the 12 self-test cases (`il-analyst-a2/sil.log`: 12 PASS; each failing twin carries an `expect: error` line [R]);
`p2b`, `p4`, `p5`, `b1o`, `b2`, `b3`, `st1`, `d4` (`il-analyst-a2/out/*.log`, as reported).
Not reproduced: the regeneration of the 12882 files itself; the five V-A programs' 22 outcomes (one of ten runs redone);
`format.sh --check`; every timing.

## 4. Runs

86 runs: 61 on a1 in c23 (each program once), 12 on a1 in c++20, 13 on base in c23. Every expected error was reported and every control verified,
except finding 1 (`z1` verified, wrong; its correct control `z2_two_params_free.c`, `free(*q)` on every path, is REFUSED on a1: `invalid-free` L19, `leak` L20; base: `invalid-free` L19; `r1`, `r3` exit 3), finding 4 (exit 3 on both binaries) and the refusals named in findings 5 and section 2 (`v1`:
`unsupported_annotation`, an output atom on a parameter of a bodiless contract). My runner prints the first five messages of a
log; the two logs with more (`l1_leaf_body` a1, `b4_body_callers` base) were read whole (`l1`: the drop is `leak` L45).

## 5. Not checked

A `ref_to_uninit` RESULT with a clause written by hand, and a `must_init` parameter without a body (the marked forms I ran are in
section 2 item 1; `encode.cpp` 9523-9553 read); a counted block and vlibc's allocator (no C program of mine reaches them); a covering atom whose
closure is refused (list holders: read only); two files as a pair; a `static` with an owning field seen from another file
(question 726); `break` to a return; references and other C++-only forms; the two-`static` exit 3 of the briefing (not rerun);
the mutation run on the new must-fail tests (not yet run by the lane); the lint; the full suite; times on a quiet machine.
