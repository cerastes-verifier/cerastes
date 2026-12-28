# Audit B (Fable): Part F1b of M4.5e3, members of the indexed element under a quantifier in loop invariants and `check`s

Snapshot `fc6b3a5aa2ba` (worktree `S/b1-wt`, frozen binaries `S/frozen/b1`, SHA256SUMS checked: all three OK) against base `f7956220ce`
(`S/frozen/base1`). W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3, S = W/build/m4.5e3/s3, A = S/auditor-b.
2026-12-27, 20:30Z to 21:35Z. Read: the diff of `src` (encode.cpp, check.cpp, lower.cpp; the self-test cases by name and by their emitted files),
record 0082 items 1 to 5, "Tables", "As built", survey-lowering sections 2 and 5, loop-table.md, phase2-rulings.md, il-analyst-l-report-2,
il-analyst-l2-report-1, mutator-ts-report-1, the 24 new tests.

## Verdict: PASSED. No wrong program verified. Nothing blocking. Two should-fix, four notes.

150 programs of my own (A/p/, C and C++; 149 runs on the snapshot, 4 on the base), every prover run through `S/tools/memrun`, two at a time.
Four verified, each a correct program (`t0.c`, `s7_arrow_inv.c`, `g1_main_global_ok.c`, `sr1_scalar_reach.c`). One had no verdict
(`o1_two_args_unframed.c`, 280 s; its smaller form `o5` fails as it must). Every other one was rejected or failed; all at the row planned but `am1_array_member_ok.c` (my own postcondition was false: its invariant and
its `check` pass), `m4` and `g2` to `g4` (notes 2 and 3).
No `inhale` or `assume` in any emitted file (96 of my probes, the 23 tests' files, the 51 self-test files); the diff adds none, and no axiom.

## Why the loop side holds (by reading, then by attack)

A leaf read under a binder in an invariant is always the read's OWN cell, `chain_ref(slot, leaf)`: the places only decide the conditions it is
read under. Viper checks the permission of that read in the invariant itself, so a place that is named wrongly (another leaf, another type,
another loop's, an element atom's root) can only fail closed. What Viper does not check is the dummy of an unframed read and the flag; for both
the framing `any` and the value chain come from one function called with the same arguments (`inv_leaf_hits`, lower.cpp 8058 and 8088 in the
snapshot), the flag chain's tests are the value's or narrower (`kd`), and a named array's value stands under the bound that its own row asks.
The asserts and lines go through the machinery scalars use (entry, each back edge, `prior` of earlier conjuncts only).

## Why a `check` holds

The fact reads the cells directly (lower.cpp 18013), so permission is Silicon's own; the rows that only cerastes asks are null, liveness, bound
and flag, and each is there (`nl1` to `nl3`, `c4`, `y5`). Their reach is `range && plain_guard`. `reach_parts` (18076) adds a part only where the whole
guard implies it: a conjunct, `!!a`, `!(a || b)` as `!a` and `!b`, C's `(x ? 1 : 0) != 0` as `x`; anything else that reads memory is left out
whole, which widens the row. The dedup of null and liveness compares base and whole reach, and both rows' consequents do not name the leaf.

## Should fix

1. **An unheld named array of structures in a loop invariant ends as a tool failure (exit 3), fail closed.** `A/p/z5_global_arr_noatom.c`
   (a global array of structures, a function with no `owns(g)`/`reads(g)`, `forall(x_small, ga, 2)` in an invariant) and
   `A/p/z8_global_arr_noatom_guard.c`: the right `permission` row is printed, and before it "Silicon reported invariant.not.established ... for
   the reason insufficient.permission, not a failed assertion" and "not.wellformed ... which the position map does not explain". The scalar
   twins (`z5s`, `z8s`) give `permission` alone, exit 1, on both sides. **Cause, determined:** a named array's flag line and value are guarded
   by the bound alone (`fq_loop_read`, lower.cpp 18034 to 18055: `obl(.., and_(guard, in), .., cell_flag(cell, t))`, `ite(in, cell_value, dummy)`),
   so where the function holds nothing the Viper invariant is not well-formed. A scalar array over `[0, n)` is saved by an accident: the failed
   framing assert, assumed by Silicon, has the trigger `loc(block_of(ga), q0)`, which matches the existing term `ga := loc(GB(), 0)` and makes
   the path infeasible. With the range from 1 the scalar fails the same way ON THE BASE (`A/p/z5t_global_scalar_from1.c`, exit 3 on base1 and
   b1). A leaf's trigger `loc(member(loc(..), q0), k), 0)` matches no existing term, so for arrays of structures this is every such program.
   Ordinary code meets it (a forgotten atom on a global table). Should: the `permission` row alone, exit 1 (the flag line guarded by the
   framing as `frame_flag_line` does for a pointer root, or a map entry for the two reasons). Raw Silicon output: `A/sil/struct.vpr.out`,
   `A/sil/scalar.vpr.out`. A `check` over the same array is clean (`z7`).
2. **The array place of `main`'s global array of structures has no test** (lower.cpp 33462, `ap.elem_st` on `ap.global`). Record item 4 says
   "each shown by a test: ... the array place of a local array of structures and of `main`'s global one". No file of the diff under `tests/` or
   `doc/` has a `main`, and the self-test's `fqm_loop_global`/`fqm_check_global` are a function with `owns(g)` in its `requires` (the range
   place, `f_f__0` in the emitted file). Invariant 2. It works: `A/p/g1_main_global_ok.c` verifies (the row is the array place's,
   `0 <= offset < 2`), `A/p/g2_main_global_wrong.c` and `A/p/z6_main_global_call.c` fail at the invariant. A pair of that kind would do.

## Notes

1. Slow rows, all fail closed: `o1` no verdict in 280 s (three quantified conjuncts, one over
   two pointer arguments), `o5`/`o6` 94 and 96 s (two pointer arguments), `e4_other_outer.c` 99 s (two structure types), `am2` 97 s (a local array of a structure with
   array members); the self-test's `fqm_loop_other_place` and
   `fqm_loop_other_type` 116 s each (one prover, loaded machine). Over the plan's 30 s; mutator-ts report 1 section 2 has the same.
2. `m4_must_init_fill_ok.c`: a `must_init` range filled member by member with an invariant over one member fails the postcondition for the
   other member (the pinned false alarm of the survey, section 5); the member the invariant reads is carried by the flag line.
3. `g3`/`g4`: `main` does not know the initial zeros of a global array, scalar or structure, with or without a quantifier (not this diff's).
4. `e1_elem_atom.c`: an element atom `owns(q[1])` beside a range gives `permission` for the invariant's read of the slot it does not hold;
   I did not try the positive (the invariant reading `q[1].x` through `p`): if a user writes it, it is at most a false alarm.

## Reproduced

- Self-test, frozen b1: 5918 lowering cases, 1849 rejections, 0 problems. Base1: 5867 and 1841. The base's 11,734 files are byte for byte in the
  snapshot's output (0 differ, none missing); 102 files are new (the 51 `fqm_loop_*`/`fqm_check_*` cases).
- Those 51 files through the pinned Silicon (A/st/sil/): 19 verify, 32 fail at exactly the lines of their headers.
- The 24 tests `forall_struct_loop_*`, `forall_struct_check_*`, `forall_struct_const_local*`: in c23 and in c++20 every `expect:` line met and
  no other error (48 runs; A/t/compare.log, A/t2/compare.log). `native-ok` not run.
- The reach repair: `!R || a[k] == 5 || a[k] >= 0` over a written scalar array is `out-of-bounds` on the base and verifies on the snapshot
  (`sr1`); its twins one past and unwritten fail (`sr2`, `sr3`, `q1` to `q4`, `k3`, `k4`).
- Ruling 9 (the cell place beside a range) through its test pair.

## Not reproduced, not covered

- The regeneration proof over the tests' Viper (1434 files): only two scalar probes compared (equal).
- The lint (`scripts/`), the pages, `tests/long`, the `native-ok` runs, A2 (not in the snapshot).
- Hand-built VIR: none written; no source-unreachable path looked like more than an internal error or a false alarm (an `owns_block` cell, the
  entry function's global structure, a pointer leaf in a `check`).
- Structures of more than two leaves read in one clause beyond `y4`/`y5` (six leaf types, a `check` only); C++ beyond eight programs.

## What was attacked (briefing's points; file prefixes in A/p/)

1. Writes: root, `&p[i]`, `&p[i].x` (`j4`), a callee that owns (`touch_wrong`), keeps (`b5`, `z9`) or scrambles a sub-range (`j5`, `j6`), element
   copy (`j3`), whole global structure copy over a cell place (`m5`), the cell's other name (`b4`, `e3`), a loop in the loop (`b1`), an array part
   of a held structure (`m6`), `memset`/`memcpy` (refused), a loaded pointer and a second argument (`o4`).
2. Places: sibling leaf and member atom (`e2`, `f1`, `f2`), another outer type (`e4`), offset range (`t1`, `t2`, `u4`), moved parameter
   (`b2`, `h4`, `s7`), unheld global (`z5`, `z8`), element atom (`e1`).
3. Rows: bound (`t3`, `u5`, `o2`, `c4`, `h3`), flag (`b3`, `b6`, `t4`, `w2`, `x3`, `m1`, `m3`, `c2`, `l3`, `tw2`), framing at a `continue` (`a2`, `k1`),
   in a `for` (`e5`), obligations of member arithmetic (`l4`, `l5`).
4. Two classes and two arguments (`w1` to `w4`, `o2` to `o6`, `k6`); with a memory guard or arithmetic refused (`u1` to `u3`, `u6`, `l1`).
5. The literal `false`: `f1` to `f4`, `b3`, `k2`.
6. `check`: `y4`, `y5` (six leaf types), `m2`, `z7`, `tw1`, `c1`, `c4`, `q1` to `q4`, null and liveness (`nl1` to `nl3`), facts after a write (`y4`, `j6`).
7. `break`, `continue`, `goto`, `return`, `do` (`a1` to `a4`, `h5`, `h6`), `must_init` (`m3`, `m4`).
8. Refused as the record says: `r1` to `r12`, `rc1` to `rc5`, `s1` to `s6`, `n1` to `n4`, `z1` to `z4`, `tw3`, `tw4`, `y1` to `y3`, `fl1`, `vo1`, `bf1`,
   `un1` to `un3`, `h1`, `h2`.
9. Reach: by reading `reach_parts`, and `q1` to `q4`, `k3`, `k4`, `sr1` to `sr3`, `y5`.
10. `const` local arrays: `c1` to `c4`, `c6` (unwritten, cast away and written, one past, handed to a writing callee).
