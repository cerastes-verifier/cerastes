# il-analyst-Q, hand-back 1: design of Part B (no source code written)

**Outcome: the six pins can be lifted as the plan says, with no edit in `loop()`'s structure beyond splitting the lowered
invariant line, and none in `call_atoms`. Four things need your decision (end).** Probes and hand-written Viper:
`S/q-probes/` (S = build/s19/s1). Base binary: `S/frozen/base`. `S/q-wt` is made and built (`S/frozen/q`).

## Base refusal sites
- or_right_{check,invariant}, arm_{check,invariant}: encode.cpp `mark_forall_positions` 37954 (`!cx_.contract && (lor || question)`)
  -> `forall_site_read` 39068; checker `mark_forall_positions` 8630ff (loop_site gates `||` and `?:`) -> `forall_node` 9521.
- left_of_or: encode 37960 -> 39073; check.cpp 8649 to 8655.
- do_while_invariant: encode 39047 (`!cx_.invariant_atoms_ok`, from `atoms_ok = !once`, 60815); checker: `in_invariant_ = !once`
  (10486), so `forall_node`'s loop_site is false, 9507.

## Edits
| Where | Edit |
|---|---|
| lower `binary` (about 22431) | `lazy_or && has_forall(e.a)`: right side under `guard` alone (no `!a`), deps as now |
| lower `binary` (22505 to 22515) | the two `has_forall` rewrites under `annotation()`, not `cmode_ != None` |
| lower `Stmt::Check` (28147) | a part with a quantifier: `split_conjuncts(v.e)`, one assert each (`c ==> forall`) |
| lower invariant lines (36543 to 36590) | the same split of `v.e` into several `LInvariant`; `split_invariant` unchanged |
| lower `do_once` (39929) | **emit `o.stmts`** (under `if (prior)`) for invariants and measures: today they are dropped (finding 1) |
| `fq_check_rows`, `forall_expr` | no edit: they take `guard`; arms are lowered under `guard && c` / `!c` (21703), right of `\|\|` under `!left` |
| lower `fq_base_formals` (17795) | E7: an `Apply` of a `pure` callee: the callee's own base formals (recursion, visited set), mapped to the roots of the application's arguments |
| E7's call binding | **no edit**: the block at 24797 to 24835 binds whatever the set holds; it is outside 22803 to 24573 |
| encode (edg-backend) | `mark_forall_positions`: drop the loop/check branch; `\|\|` with a quantifier on the left: admitted only if the right side has no quantifier, atom or instance and every left quantifier is in a positive position, else today's left message. 39047 removed |
| check.cpp (edg-backend) | the same rule; `?:` gate gone; `forall_node` loop_site includes `in_once_invariant_`; mark also when `once` (10491); message text loses "`\|\|` or `?:`" but keeps "not a top-level conjunct" prefix (self-test negq_rej_check) |
| E22 encode (21590) and check.cpp (16316) | in a `check`, any pointer argument (local array, parameter, global) for a parameter a quantified clause of the callee's `requires` reads at no bound index: refused (only the unindexed test, not offset/deref). In a loop invariant the form verifies today (`e22inv.cpp`) and stays |

## Viper intended, run through Silicon once (`hand/*.vpr`, made by `mk.py`/`mk2.py` from the base's output; `sil.sh`)
| Pin | Shape (G = the guard) | Right | Wrong twin |
|---|---|---|---|
| or_right_check | every row and the fact: `assert (!(c>0)) ==> (forall q0 ...)` | verified | `a[3] = -4`: fails at the check (and at the unguarded invariant of the same program) |
| arm_check | the same with `c>0` | verified | same |
| or_right_invariant | framing and flag rows `(prior && G) ==> forall`; line `invariant G ==> (forall ...)`; G also inside later priors | verified | `a[1] = -2`: 1 error, the invariant line |
| arm_invariant | the same with `c>0` | verified | same |
| left_of_or | `requires !(n==0) ==> (forall ...)`: text of the base's accepted `n == 0 \|\| forall` | verified (`base_top.c`) | `leftor_twin.c` (caller passes -1): precondition |
| do_while | rows `(n>=0) ==> forall`; fact `assert (n>=0) && (forall ...)` | `once_pos` (with the forall in `requires`) verified | `once_neg` = the pin's own program: 1 error at the fact |

E7: `e7.c` (`g(a + 1)`) exits 3 on the base; with the quantifier also written in `requires` (`e7w.c`, the intended binding) verified,
`e7wt.c` precondition fails. E22: `chk0.cpp`, `h_first_ptr.c`, `n_first_global.c` exit 3 on the base.

## Soundness points (Audit Q)
Reads: rows of `fq_check_rows` / invariant framing carry `guard` (`quantify_reads` sets `r.guard = guard`), so path and `||`/`?:` guard.
Right of `||` with a quantifier on the left: stricter (no `!forall` in its guard). Triggers: `trigger_of`, unchanged.
Negative positions: `!`, `?:` condition, `==`, arithmetic stay unmarked; `forall || forall` and `forall || atom` refused (the latter would be
`!forall ==> acc`).

## Needs your decision
1. **Base defect in `do_once` (in my path).** It emits only `o.cond`, so the liveness and marked rows of a `pure` application in a
   `do ... while (0)` invariant are never written. `once_app.c` (dangling pointer): exit 3 `insufficient.permission`, where the same
   line as a `check` says `lifetime` (`once_app_check.c`); `once_app.vpr` has `assert true` in their place. Silicon still caught the
   permission; I found no wrong program reported "verified", but the liveness row has no second check. I would fix it in Part B
   (needed for quantifiers there anyway) with its own must-fail test. No test I grepped changes Viper (those with `pure` read nothing: not proved).
2. **Self-tests that pin the old refusals flip, outside the plan's six:** `fql_rej_check_under_or`, `fql_rej_check_in_cond_arm`,
   `fql_rej_invariant_under_or` (selftest_cases32.inc 1143 to 1170), `fqa_rej_do_once_invariant` (selftest_cases113.inc 1595).
   The files are not mine. I would remove the four and hold the positive forms in cases120.
3. **The do_while pin does not verify** (its `requires` has no forall: `invariant-entry`). By the plan's rule it is deleted; Part B's tests hold the form.
4. Outside scope, for a note: `n == 0 || cerastes_forall(...)` in a `pure` function's `requires` exits 3 on the base (`pure_or.c`).

Commands: `S/tools/memrun S/frozen/base/cerastes verify <probe> --keep-vpr`; `S/q-probes/sil.sh S/q-probes/{hand,twin}/*.vpr`.
Not run: the lint on the hand-written Viper; any table. No counsel calls.
