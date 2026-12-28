# Re-read of Commit 3's repair (Opus): the rows of a named array of structures in a loop invariant

Snapshot `e48b92ad14` (refs/tmp/e3-b2; frozen/b2, SHA256SUMS checked) against `fc6b3a5aa2` (refs/tmp/e3-b1; frozen/b1). 2026-12-27, 21:55Z to 22:22Z.
Scope: `src/vir/lower.cpp` 18055 to 18066 and the re-pointed case of `src/viper/selftest_cases110.inc` 1113.

## Verdict: PASSED. No wrong program verified. Nothing blocking, no should-fix, three notes.

## Why it holds (by reading)
- `held` is `inv_framing_any(inv_reads_.back())`, the same function on the same record that `framing_condition` turns into the framing
  assert. The assert's antecedent (earlier clauses, the binder's range, the read's guard) is the flag line's without the bound, so it is never narrower: where
  `held` is false for an element the flag line or the value speaks of, the assert fails.
- Both are evaluated in the same state: the asserts are the last statements before the loop and at the end of the body (after `continue` lands); `held` names only the array's block, constants
  and the contract's guard over the ENTRY value of a parameter (`p_flag__0`), so it does not change in the loop. A loop left by `break` assumes no invariant.
- Where `held` is true, Viper itself still checks the permission of the read.
- Earlier clauses guard later framing asserts through their value. The first unframed read in evaluation order has only framed clauses before it, so its own assert is not weakened by a dummy.
- `obl` pushes unconditionally, so `full.obls.back()` is the flag line and never the bound line; `inv_reads_.back()` is this read's record. The sites that clear `inv_reads_` without asserting
  lower atoms' pointers and guards and the ghosts of `CERASTES_KEEPS`; I read them and did not find a quantifier reaching one, but did not test it.
- No `inhale`, `assume` or axiom added.

## Notes
1. "Unheld gives `permission` alone" holds only where the dummy (0, false) satisfies the clause. `p/q2_struct_five.c` (`p[k].x == 5` over an unheld global array) gives `permission` and also
   `invariant-entry` and `invariant-preserved`, exit 1 (b1: exit 3); the scalar twin `p/q1_scalar_five.c` gives `permission` alone. Same line, fail closed, misleading rows only.
   The planned test `forall_struct_loop_global_unheld.c` has only clauses the dummy satisfies. Say it in the record or the test's Pins line.
2. b2 itself holds no test of the unheld array (none of the 8 changed self-test files, none of the 14 changed test outputs). The pair `forall_struct_loop_global_held.c` / `_unheld.c` is in W, uncommitted;
   it must land with the repair (invariant 2).
3. The self-test case `fqm_rej_loop_old_member` became `_next` (`old(p[j + 1].x)`): on b2 alone no self-test case covers `old(p[j].x)` any more. b2 still refuses it (`p/r1_old_member.c`, exit 2).
   Right once A2 accepts the form; the name and the case should land with A2, not before.

## Reproduced
- Self-test b2: 5918 lowering cases, 1849 rejections, 0 problems; the base's 11,734 files byte for byte equal; against b1 exactly 8 files differ, the ones the report names.
- `strip.py`: over the self-test (24 changed lines) and the 102 regenerated `forall_struct*` outputs (14 differ, 76 lines), every changed line of b2 is b1's line with the framing conjunct
  added beside the bound; nothing else.
- Scalar classes: every fifth of the 195 tests with a quantifier in an invariant (39 tests, 73 outputs) against base/vpr: 0 `.vpr` differ; 16 maps differ only in the checkout path of vlibc.
- z5, z8: `permission` alone, exit 1 on b2; z5 exit 3 on b1. `g1` verifies, `g2` fails.
- Nine landed tests through Silicon in c23 (const_local, loop_fill, loop_leaves, loop_sites, their twins, loop_outside): exactly their expect lines.

## Attacked (38 programs of mine in p/, results in run-b2.log, run-b2-2.log and p/*.b2.out)
Four verified, each correct (`p2b`, `p14`, `p22`, `q4`); six refused (`p1`, `p13`, `p24`, `q3`, `r1`, `r2`); the other 28 failed, each at a row that states a real fault or, in `p12`, a false alarm on a `static` array's zeros.
Guard false or changed (`p2`, `p2c`, `p2d`, `p2e`, `p17`), dummy satisfies the clause (`p3`, `p20`), an earlier clause false of the dummy (`p16`), a callee that writes or keeps the array (`p4`, `p9`),
a second array held or not, one and two arguments (`p5`, `p5b`, `p6`, `q6`), inner loops (`p7`, `p7b`, `q4`), `break` (`p8`, `p8b`), `continue` (`p23`), index past the array (`p10`, `q5`),
another member written (`q7`, `p14b`), a nested member (`p14c`), `main`'s global array (`p4`, `q6`, `q7`), C++ (`p21`).

## Not covered
- The 8 changed self-test files through Silicon (the implementer's claim, not repeated); `native-ok`; c++20 runs of the landed tests; one C++ probe only.
- The lint (its false refusal of the unheld read is open with lint-owner), A2 and W's combined tree.
- For about half a minute two verifier runs of mine overlapped, against the briefing's limit of one.
