# il-analyst-d report 2 (M4.7 s2, before Commit 2)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s2. [R] = read in code or output produced this session; [I] = inferred.

## Outcome
[R] The three items are built (06:12Z to 06:37Z); `format.sh --check` conforms; VIR self-test 0 problems (4856 lowering cases, 1474 rejections); against `$S/base/st` only `fnptr_*` files are new.
[R] The lint refuses the new lend form until lint-owner-c takes it (16 problems in the 3 `fnptr_decl_consumed_*.vpr`; emitted text in `$S/interface-notes.md`). The two-statics cover case now lints clean.
Not run: `run_tests.py`, `vprdiff`, corpus regeneration.

## 1. The lend for a kept atom (lower.cpp `less_kept_statics`)
As you proposed: `(perm(lv(p)) - [lv(p) == lvloc(GB_s) ? amt_s : none] - ...) / (n+1)`, one term per local both carry. Only on a callee without a body, for a cell or range atom with no `ensures` partner; never a `live`
atom (a kept `requires(live(&st))` would lend zero) and never a `static` local's own atom. Your arithmetic holds for several kept atoms in one call: what remains is P - k(P - S)/(n+1) >= S for k <= n.
[R] Verified: r6e, r6a, r6c, r1_e03, two statics, two consumed parameters, a call in a loop body, `owns_range`, a consumed `reads`. [R] Still fail: `use` promising what it gave away (permission), `check(0)` (check), a use after
the call (permission). r6f (consumed block through an `owning` parameter): `leak`, the same on base, c1 and x2 (audit's outputs).
[R] Part A's Viper: the dispatcher's calls of `fnptr_ext_<k>` have no kept atom of the program on a plain type, so the condition never holds there; the self-test shows no change outside this session's `fnptr_decl_*` files.

### What is left (both for you)
a. **A wrapper WITH a body still fails** [R]: `void destroy(struct obj* p) requires(owns(*p)) { obj_delete(p); }` and `void use(p) requires(owns(*p)) { destroy(p); }` beside `static int n` in an exported function:
   `permission: returns without owning the static local n` at `use` (`il-analyst-d/l/wrap.c`). `destroy` calls a declared-only function, so it carries `n`'s atom and keeps `p`. The fix is the same line with
   `callee.body != nullptr` dropped [I]; I did not build it: you limited the change to callees without a body, and a callee with a body that already carried atoms (record 0041) may stand in `$S/base/vpr` (vprdiff decides).
b. **An older bug, on the BASE binary** [R]: `struct obj* r = obj_new(); struct obj* t = obj_new(); obj_delete(r); obj_delete(t);`, both declared only, no `static`, no function pointer: `cerastes bug: Silicon's own check of
   the precondition of obj_delete` (exit 3) beside a `permission` error (`il-analyst-d/l/t0new.c`, `frozen/base/cerastes`). So any "two created, two destroyed" probe fails for that reason: `t1s2new.c`, `t2s2new.c` (exit 3, x2 too
   on the first), and `two.c` (two created, two joined, two statics) did not finish in 300 s. For the owner / a later row; not this part's.

## 2. An element or array of a `static` local (lower.cpp `static_passed`)
[R] The same message as `init_state(&st)`'s, at the cell pair row and the range rows; d14, d15, d16, r1_e10 show it. Category and position unchanged.

## 3. No pairwise row beside a `static` local on a function without a body
[R] Done as said (nothing stated in its place). `static_local_ext_loaded_not_handed_out{,_checked}.c` and `..._other_type{,_checked}.c` give their `expect:` lines. Two written atoms and a file-scope variable still draw it (self-test).
[R] One earlier case of this part changes its Viper by it: `fnptr_decl_loaded_beside_static` (one assert fewer, still verifies; its description updated).

## Self-test (selftest_cases75.inc; Silicon run on each new or changed one, all as their headers say)
`fnptr_decl_consumed_{beside_static,beside_two_statics,promised}`, `fnptr_decl_static_element_passed`, `fnptr_decl_loaded_{static_apart,written_pair,global_pair}`.

## Note
I rebuilt `$W/build` several times while test-mutator-d's `run_tests.py` was running earlier; a result of that run may come from either binary.
