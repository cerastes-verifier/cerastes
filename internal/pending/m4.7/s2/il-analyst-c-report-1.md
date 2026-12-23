# il-analyst-c report 1 (M4.7 s2, Part X, the VIR's half)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s2.  [R] = read in code or output produced this session; [I] = inferred.

## Outcome
[R] X1, X2, X3 are in `src/vir` and the self-test; the tree builds, `format.sh --check` conforms, the VIR self-test has 0 problems.  C1-MARK is done (below).
[R] The lint refuses one X3 shape (lint-owner's file).  [R] A wrong program verifies at the base, unrelated to function pointers: for the owner.
Not run: `run_tests.py`, corpus regeneration, `vprdiff`, any C program of Part X (the encoder's half was not in the tree).

## 1. For the owner: a missed leak at the base (fa759b07)
Program, `$S/il-analyst-c/probes/p2.c`:

    #include <cerastes.h>
    #include <stdlib.h>

    int **make(CERASTES_OWNING int **p)
        CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
        CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

    void use(void)
    {
      int **q = NULL;
      int **p = make(q);
    }

`p2_control.c` is the same with `char **p` / `char **q` (only the pointee type of the `owning` parameter differs).
Commands, from W: `. build/env.sh; build/m4.7/s2/frozen/base/cerastes verify build/m4.7/s2/il-analyst-c/probes/p2.c` (and `p2_control.c`).
Outputs:

    .../p2.c: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
    .../p2_control.c:12: error: leak: `use` may return while it still owns an allocation that its `ensures` does not hand back

[R] Cause: `closure_cover` (lower.cpp, "closure_cover(const FnAtoms&") returns `true` whenever an implicit atom COULD cover the output atom (a type test), and the block-atom lowering then writes
`conj = true` for the clause, a WRITTEN `owns_block` included.  In `p2.vpr` (`--keep-vpr`) the clause reads `ensures (!(res.v_ptr_int == null)) ==> true`.  The implicit atom here is the borrow of the `owning`
parameter.  Record 0055 item 3 calls the drop sound because the function still holds the block at its return: a function without a body has no return.
[I] Fix: for a callee without a body keep the clause under `!cov` (or give it).  It changes the Viper of existing programs of that shape, so I changed nothing.

## 2. Lint (lint-owner's file): a function-pointer result of a declared-only function
[R] `CERASTES_JOBS=1 python3 scripts/lint_viper.py $S/il-analyst-c/st/fnptr_*.vpr`: 39 files, 3 problems, rc 1.  Each is the head line `method f_get__2() returns (res: Int)` of
`fnptr_decl_result{,_untested,_ensures}.vpr` ("`res` holds a function pointer, about which no fact is stated but equality"): `lint_fnptr_values` does not accept a `returns` declaration.
The lowering is as intended: the method has no `ensures` about `res` but the written `res != 0`.  Noted in interface-notes.md.

## 3. Built
- vir.h / vir.cpp: `static_brings_block`, `static_can_cover` (the type test of `cov_of`), `static_covers_output`, `static_can_hide_block`.  The encoder calls them.
- lower.cpp, X2: `rooted_at_static` (the root's `Global::owner`); the tie, the partner's guard and the pairwise assert are skipped for such a site, nothing in their place.
  My reading, for Audit X: the pairwise assert is skipped when EITHER site of the pair is rooted at a `static` (a written fresh result beside the implicit clause would otherwise be unfixably refused).
- lower.cpp, X3: two result-range sites skip `is_fn`.
- check.cpp, `bodiless_statics`, on every function without a body (`fnptr_ext_<k>` too): implicit atoms of storage are whole `static` locals' (`implicit_atom_of`), a set, `requires` == `ensures` node for node
  (a `noreturn` one has `requires` only, by `atoms`); a block site of a `static` stands only in the companion clause; no held atom may hide a block (B) or both bring a block and cover any output atom of the unit (A).
- check.cpp, X3: `declared_only_rule` removed; a function without a body may return a function pointer; its Call and its `cerastes_result` are accepted; bodied results stay refused.
- [I] A block site reached through an element of a `static` array has no place key, so it keeps record 0054's rows (fails closed).
- (B) is not in the record; you accepted it and put it in item 8.  Note item 1: if the closure drop is fixed for bodiless callees, (B) can be reconsidered.

## 4. Self-test (selftest_cases75.inc): expectation changes to existing cases of this session
- `fnptr_ext_owning_static`: failed at the tie row, now verifies (X2).
- `fnptr_rej_declared_only`: removed (X3 accepts it).
- New: `fnptr_decl_*` (13 lowering: static after a declared call and its twin, noreturn, owning static verifies / stale free / leak, a written global clause still needs its tie, a loaded tie beside the implicit atom
  (advisor's note 3), covered output, fn-pointer parameter, result tested / untested / with `ensures`) and 5 `fnptr_rej_decl_*` rejections.

## 5. Proofs
- [R] build: no error or warning line.  `format.sh --check`: 140 files conform.
- [R] `cerastes-vir-selftest`: 4841 lowering cases, 1468 rejections, 0 problems; against `$S/base/st` the only differences are 78 new `fnptr_*` files.
- [R] Silicon (`il-analyst-c/compare.sh`, serial) on the 39 `fnptr_*.vpr`: 38 matched their header lines; `fnptr_decl_owning_static_stale` had the wrong row index in my case, fixed, rebuilt, re-run alone: OK.
  The other 38 were not re-run after that edit (it changes only that case's expectation).
- [R] lint: item 2.

## 6. C1-MARK
[R] `$S/il-analyst-c/c1/lower.cpp` = snap-a3's lower.cpp with the two method comments only (diff: those two statements), formatted by the pinned clang-format on that file alone; the same change is in W.
It was not compiled by itself; W's, with Part X beside it, builds.

## One slip
I ran `scripts/format.sh` (whole tree) once while edg-backend-c might have been editing.  [R] by mtime it rewrote only my files (`encode.cpp`'s mtime was older than that run).  Later runs were on my files alone.

No process of mine is left (a `cerastes-vir-selftest` in the m4.6 worktree is S11's).
