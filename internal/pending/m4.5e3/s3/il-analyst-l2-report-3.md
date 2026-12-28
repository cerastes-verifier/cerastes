# il-analyst-l2 report 3 (M4.5e3 session 3): Audit B should-fix 1, a named array the loop does not hold

W = the worktree, S = W/build/m4.5e3/s3, D = S/il-analyst-l2. No counsel call.

## The repair (`fq_loop_read`, named arrays, reads of members only)
The flag line and the value take the framing (`inv_framing_any`) after the bound, as `frame_flag_line` does for a pointer root. Value `ite(in && held, cell, dummy)`; unheld, `held` is `false`. Framing assert and bound line unchanged. A held array's value is the same value, but its TEXT gains the framing conjunct (local, `main`'s global, `owns(g)`/`reads(g)` alike). Scalar classes: today's text.
- In W on top of A2; D/c3-fix.patch applies to b1's lower.cpp alone (b1 + patch built in D/c3-wt); D/a2.patch is now A2 on top of b1 + the fix (`git apply -R --check` passes on W).
- The flag line before and after: D/../il-analyst-l2-state.md, NAMED ARRAY FRAMED.

## Seen (all c23, through memrun)
| Program (D/c3/probe/) | b1 | fixed |
|---|---|---|
| z5 (unheld global), z5_cond (`flag <= 0 || reads(ga)`) | exit 3 + permission | `permission` alone, exit 1 |
| z8 (unheld, guard) | (audit: exit 3) | `permission` alone, exit 1 |
| z5_reads, z8_owns, local, main_global2 | local: verified | verified |
| z8_reads_wrong, local_wrong, local_past, local_uninit, main_global2_wrong | not run | the expected category, exit 1 |
| bf (binder-free `p[0].x` over the unheld array) | - | `permission` rows, exit 1 (never affected) |
- b1 + patch: self-test 5918 / 1849, 0 problems; against frozen b1's self-test files 8 differ (`fqm_loop_global{,_wrong}`, `fqm_loop_local{,_entry_unwritten,_other_leaf,_outside,_skip,_write}`), against S/base/st 11734 files 0 differ. Those 8 through Silicon: each at exactly its header's lines.
- W: self-test 5940 / 1860, 0 problems, base 11734 files 0 differ; 602 quantifier files regenerated (785 outputs): against S/base/vpr 1434 files 0 differ.
- Landed tests whose Viper the fix changes (const_local, loop_fill, loop_leaves, their twins, loop_outside): run_tests 30 passed, 0 failed, native-ok with clang and GCC.

## Notes
- **For internal/notes/m8.md (not repaired, V-0):** the older SCALAR form of the same fault stands on the base: `forall(f, gi, 2)` in a loop invariant over an unheld global `int` array whose range starts at 1 ends with `invariant.not.established ... insufficient.permission` and `not.wellformed`, exit 3, beside the right `permission` row (auditor-b/p/z5t_global_scalar_from1.c; seen again with the fixed build).
- **For mutator-main (the `main` test pair):** in `main`, a global array of structures is not known to be zero (a `check` of `gm[0].x == 0` fails on base1 too: `check: this check may not hold`), so the positive must write the elements before the loop (D/c3/probe/main_global2.c verifies; its twin writes `gm[0].x = 1` in the body: invariant-preserved).
- D/c3-wt is a git worktree of mine (detached at fc6b3a5aa2); lint-owner and mutator-main may use its binary; remove it at the session's cleanup.
