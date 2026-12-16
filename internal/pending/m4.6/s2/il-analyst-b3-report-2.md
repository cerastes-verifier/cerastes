# il-analyst-b3 report 2 (the performance finding: should-fix 3 / note 7)

**Outcome: no narrowing found in the 60-minute box; nothing changed in src/ (lower.cpp, prelude.cpp untouched), no build.** What is established: the cost is in the application of `str_fz_*` (a heap-dependent function with a quantified-permission precondition) on a heap that earlier calls have fragmented. It is not in NEW-T/NEW-N, the `wildcard`, the `exists`, the function's postcondition trigger, nor the callee's value rows. By the plan's stop rule this goes to the owner. All measurements [R], Silicon at the pins, scratch under `build/m4.6/s2/il-analyst-b3/perf/` (variants, `sil.sh`, `mk.py`, `abl.py`, `*.out`); no process left running; at most 3 Silicon runs at once.

## Where the time goes
Source: `str_compare_two.c`'s Viper at b1, `build/m4.6/s2/b1/vpr/tests/memory/str_compare_two.c.c23.vpr` (copy `perf/ct.vpr`); methods verified alone with bodies of the others removed (`perf/only.py`).
- `f_my_strlen__0` 12 s, `f_eq__1` 19 s, **`f_use_eq__2` alone: rc 124 at 300 s** (`perf/ct_f_use_eq__2.out`). So the callers are the cliff, not the callees.
- Calls cut from `use_eq` (`perf/mk.py`, line ranges of the three call blocks): no call 7 s (`c0`); only `my_strlen(x)` 19 s (`v_c3`); only `eq(x,y)` 36 s (`v_c1`); `eq(x,y)` then `eq(x,x)` rc 124 at 100 s (`v_c12`); all three rc 124 at 300 s.
- A single string call on one array is cheap and linear: C callers with 1, 2, 3 calls of `my_strlen(x)` verify in 11, 18, 22 s (`perf/s1.c s2.c s3.c`, `build/cerastes verify`). The same shape with two pointer arguments and the existing (non-string) range atoms, 1/2/3 calls of `eq(x,y)`, `eq(x,x)`, `eq(y,y)`: 17, 28, 36 s (`perf/r1.c r2.c r3.c`; r3 ends in a postcondition error, which the run reaches after all rows). So the two-argument call with the shares is already the baseline's heavy shape; Part B's rows make the second call on a heap an earlier call returned shares to cross a cliff.
- Z3 quantifier-instance counts (`perf/silw.sh`, wrapper `z3w.sh` with `smt.qi.profile=true`; maximum per name): in `v_c12` after 70 s, 116000 instances of the anonymous quantifier `k!960`, then `$Set[Ref]_prog.Set_equal_def` 65000, `k!38` 64000, many `qp.psmValDef<N>` 24000 to 34000 each (`perf/q12.z3log`). `k!38`/`k!960` are not Silicon's named axioms; the only unnamed inner quantifier in the function's axiom is the `forall k` of `str_fz`'s postcondition (`perf/smt/q1-01.smt2:960-996`, trigger `loc(B,k)`), but see the next section: removing or re-triggering it did not help, so I do not claim that identification.

## Ablations (what each change does to the timing; each is a scratch copy, meaning changed, only the time matters)
| Variant (file in `perf/`) | Based on | Result |
|---|---|---|
| drop the caller-side NEW-T/NEW-N asserts (`c1_nt`) / the share-bound asserts (`c1_perm`) / the wildcard asserts (`c1_wild`) | `v_c1` (36 s) | 32 s / 29 s / 38 s: none moves it |
| the same three (`ab_nt`, `ab_perm`, `ab_wild`) | full `use_eq` | all rc 124 at 200 s |
| `str_fz` without requires/ensures except the bound (`f_nofn`); body replaced by a trivial one and no QP/exists/forall (`f_nopre`) | `v_c12` | 23 s (2 errors); 13 s (1 error) |
| keep the QP precondition only, function abstract, bound ensures (`G2`) | `v_c12` | 85 s with 2 errors: the QP precondition's application alone costs |
| drop the ensures forall (`F1`), drop the `exists` (`F2`) | `v_c12` | rc 124 at 100 s each |
| drop the QP precondition (`F3`, body still reads) | `v_c12` | 47 s, 8 errors |
| QP precondition + bound ensures + body (`G1`); full contract, no body (`G3`) | `v_c12` | rc 124 at 100 s each |
| the postcondition's trigger `{ loc(B,k).v_schar }` instead of `{ loc(B,k) }` (`H1`); also the `exists` trigger (`H2`); H1 on the full `use_eq` (`H3`) | `v_c12` / full | rc 124 at 280 s each |
| drop the callee's zero and nothing-below `requires` rows (`K1`); only the nothing-below row (`K2`) | `v_c12` | rc 124 at 200 s each |
| `wildcard` replaced by `1/1000` in the function's precondition (`W1`) | `v_c12` | rc 124 at 118 s |
Reading [I]: every variant that keeps the quantified-permission precondition and an application after an earlier call's `ensures` has been inhaled stays above 100 s; the variants that finish are the ones with the quantified-permission precondition gone (13 to 47 s). The wildcard, the `exists`, the postcondition, the trigger and the callee's value rows are not the cause.

## What I would try next (not done; needs the owner's or orchestrator's call because each changes record 0075 item 6/7's form)
1. Replace the heap-dependent `str_fz` function by a **method** `str_fz`-style call with the same precondition rows, or by a function over an explicit read-permission parameter `p` (the share the call already computes), so Silicon builds no snapshot map per application. Unproven: untried here; either changes item 7's fixed prelude text and the lint's B-rules, and a method cannot return a `wildcard`.
2. Keep the ghost but compute it **before** any call can fragment the heap: not sound in general (an alias write between), so no.
3. A per-program note: callers with two or three calls on the same arrays should be split (what the test-mutator did: 212 s before, now smaller callers); document as a limit with a performance cap rather than a refusal.
Files changed: none under src/. Scratch only: `build/m4.6/s2/il-analyst-b3/perf/`. Processes left: none.
