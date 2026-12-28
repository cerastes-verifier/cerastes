# T-S for F1b and A2, session 3 (mutator-ts; base 4bec32d516's rows; pinned Silicon and Z3, S/tools/memrun, at most 2 runs)

**No wrong program verified without a planted fault. No stop.** One finding for the orchestrator: a failing quantified row over an array of
structures with 4 or more members is over the plan's 30 s (table 2). Hand-built Viper, not emitted, not linted, no inhale or assume.

Generator `S/mutator-ts/gen_s3.py` (59 fixtures, `fx/`), `gen_scale.py` (`scale/`), checker `check.py` (`table-fx.txt`), probes `vac/`, `vacz/`,
controls `var/`, the 16-prover series `p16/`. Prelude from the base's Viper of `range_struct_loop.c`. Expected outcomes were written into each
header before the run. Times are with 1 prover unless said, on a machine shared with other sessions (4 to 5 java at once).

## 1. The built forms (two leaves): all as the record says
| group | fixtures (verified / must fail at own row) | s verified | s failing |
|---|---|---|---|
| loop over a parameter's range: fill x, keeps y | r1_fill / _wrong (preserved), _skip (preserved), _entry, _post | 6 | 4 to 9 |
| past the range (count v_n+1) | r2_past_fail (errors 2: framing entry, back) | | 6 |
| framing: the sibling leaf's place; another structure type | r3_sibling_right, r4_type_right (errors 2 each, `permission` rows) | | 5, 6 |
| two leaves, guard reading memory `!used or v >= 0` | g_used_v, g_unused_v / g_used_v_fail (preserved) | 7 | 7 |
| two slot classes `p[i].x <= p[i+1].x` | s_sorted / s_sorted_fail | 9 | 12 |
| local array of structures | l_fill / _wrong, _unwritten (errors 2: flag + preserved, 0061 item 9), _entry (1), _past_fail (4: frame x2, bound x2), l_flag_right (flag) | 6 | 6 to 16 |
| global array of structures | gl_fill / gl_fill_wrong, gl_entry | 5 | 4 to 6 |
| `check`, local array, two leaves | c_local / _value_fail (check), _unwritten_fail (flag), c_past_fail (bound), c_flag_right | 8 | 10 to 12 |
| `check`, guard limit of item 1 | c_guard_limit (v unwritten where unused: 1 error, the flag row: the pinned false alarm); c_guard_written / _fail; c_guard_narrowed verifies | 8 | 10, 14 |
| `check`, parameter's range (null, liveness once per root) | cr_range / cr_range_nofact, cr_range_past | 9 | 6 to 10 |
| A2: `p[k].y == old(p[k].y)`, loop writes .x (same field, so only the old clause carries y) | o_keep / o_keep_fail (loop writes .y too: preserved) | 11 | 18 |
| A2: requires holds x only | o_sib_right: 4 `permission` errors (framing: current and entry read, at entry and back edge) | | 6 |

With 16 provers (the driver's count) the same pairs take 6 to 12 s. 22 verifying fixtures of `fx/` have a probe copy with `assert false`
before each method end and each loop end: every probe reported, nothing else.

## 2. SLOW: failing rows with more members (the plan's table, T-S: slow -> counsel)
| fixture (all verdicts as expected where there is one) | 1 prover | 16 provers |
|---|---|---|
| check, 4 members bounded: passes / value wrong / member unwritten | 11 / 84 / 97 s | 8 / 70 s / not run |
| check, 8 members: passes / wrong / unwritten | 50 s / no verdict in 280 s / no verdict in 280 s | passes 54 s |
| loop, 4 members: passes / writes -1 | 18 / 54 s | 11 / 34 s |
| loop, 8 members: passes / writes -1 | 39 s / no verdict in 280 s (its vacuity probe too: not checked) | not run |
| control v4: 4-member struct, clause reads ONE member (4 conjuncts, one set), fails | | 56 s |
| control v5: the same clause and writes over `int v[3]`, fails | | 4.6 s |
| control v6: v4's writes, a failing check WITHOUT a quantifier | | 5.5 s |
| v1: one trigger set for 4 leaves; v2: clause as plain `&&` (not the lowering's int encoding); v3: no marked rows | 76; 27; 62 s | not run |

So: not the number of trigger sets (as session 2 found), not the number of members read; a failing quantified assert over a LOCAL ARRAY OF
STRUCTURES with several members, made worse by the lowering's nested `? 1 : 0` of `&&`. Every fail came out as the right error where it came
out. Two members (the built tests' size) stay under 20 s. For test writers: must-fail twins of F1b with 2 members and 3 elements.
Ranges over a parameter with a failing `check` and more than 2 members: not measured. What I would ask counsel: whether to build as planned
and pin the size in the doc / m8 notes (fail-closed: a timeout is no verdict, never a pass), which is what I would do.

## 3. Planted faults for the lint's battery (item 5)
**Turns a wrong program green (needs a carrier or a lint rule):**
- a loop's framing rows dropped, range place: r2_past_noframe verifies (p[n] reads the dummy);
- a loop's framing row wider than the read's `?:` chain: r2_past_rowwide verifies;
- named array: framing rows AND bound lines both dropped: l_past_neither verifies (either one alone still rejects: l_past_nobound, _noframe);
- the flag line / row dropped: l_flag_dropped (loop), c_flag_dropped (check) verify;
- the flag line / row over the SIBLING leaf: l_flag_sibling, c_flag_sibling verify;
- the flag line narrowed by one element: l_flag_narrow_last verifies (exact row: l_flag_narrow_right fails);
- a disjunct from a range of ANOTHER structure type: r4_type_planted verifies, but only with `p == r` required, which C cannot state.
A clause true for any value (`x == x`) is what shows a flag fault; a value clause hides it.
**Does not:**
- framing row and chain widened together: Silicon's own permission error at the invariant (r2_past_allwide);
- the sibling leaf's site used for a leaf's row: the slot test is the same text, so no effect where held; where not held Silicon rejects the
  invariant itself (r3_sibling_planted, o_sib_planted);
- A2's entry-read framing rows dropped over a parameter's range: no effect (o_keep_noold; `requires` holds every leaf of a range);
- in a `check`: bound row, marked rows or both dropped: the next row's read or the fact rejects (c_past_nobound, _noboundmarked,
  _noboundmarkedflag): a `check` reads the heap directly, a loop invariant through the `?:` chain.

## 4. A parameter the function assigns (A2 keeps refusing it)
With `v_p := p + 1`, the old chain over the body copy v_p verifies `p[k].y == old(p[k].y)` (entry value at the CURRENT address); over the formal
p_p (the `ensures` meaning) it is rejected (o_assigned_current verified 8 s; o_assigned_formal errors 1, 186 s, a form nothing emits). So the
refusal of an assigned parameter is load-bearing for the meaning.

## What I got wrong before the run (fixtures corrected, then re-run; predictions otherwise unchanged)
- s_sorted: a fill cannot preserve sortedness without `p[k].x == k`: added that invariant with its rows (first run: errors 1, rightly).
- r1_fill_entry: n could be 0 and the scalar invariant failed too: added `1 <= n`.
- loops that write nothing had a body bound assert that the lowering would not write (o_assigned_*): removed.
- Count predictions, headers left as predicted: o_sib_right 4 (said 3); r2_past_allwide, r3_sibling_planted, o_sib_planted 2 (said 1:
  Silicon reports the well-formedness and the failure of the same line).

## Not run
No tool run (no code yet), no lint over the fixtures, no framing-row-END-of-body drop alone (the notes' older gap: a test idea for mutator-f1b:
first iteration framed, a later one not), no A2 over a global or local array (A2's roots follow `old(a[k])`: parameters).
Counsel calls: none. Every process of mine has ended (xargs under `timeout` once killed a run; re-run alone).
