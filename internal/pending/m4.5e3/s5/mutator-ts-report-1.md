# T-S for Part A1 (mutator-ts, M4.5e3 s5; 155d4237e9's frozen binary m3; pinned Silicon and Z3, S/tools/memrun, 2 runs)

**No wrong twin or wrong program verified without a planted fault. No stop.** Every built form tried verifies under 30 s (longest file
26.6 s) and its twin fails at its own row. Final: 54 of 54 fixtures match their header, 23 of 23 vacuity probe files report every planted
`assert false` (`S/mutator-ts/table-fx.txt`, `vac/`).

**What the fixtures are.** Text EMITTED by HEAD's binary (hook `silicon_timeout`) for C programs where the count is a parameter `n` (check:
a local bound from the read), then the count replaced by the read per mode, by `S/mutator-ts/gen_a1.py`: method = the read as that mode
spells that place (held cell plain, else the chain); f__wf = the read's scalar ghost, a framing row, post ghost and the reads() keep fact
where missing; loop = the invariant's own read; check = the emitted local. Matches `il-analyst-l/rows.md` (read after generating; no
change needed). Not the lowering's text, not linted, no inhale or assume. Times are wall, 2 at once on a shared machine.

## 1. Forms
| group | verified | twins, each at its row | s |
|---|---|---|---|
| contract `requires`/`ensures`, `s->top` under owns/reads: push, peek, pop, a caller, f__wf | c1_push_peek_pop_use | POST (value; `1 <= r`), PRE (caller) | 21 to 27 |
| count `*m`, `a[0]` under `1 <= len`, a global scalar, `t->top` of another struct | c2_at_ptr, _elem, _glob, _tstruct | 4 twins (POST: without `0 < count`) | 12 to 23 |
| guard `s == NULL \|\| …`; argument `s->top - 1` | c3_guard, c4_arith | POST (2) | 14 to 23 |
| two classes (`a[i] <= a[i+1]`); two quantifiers over one count | c5, c6 | CHK, POST | 16 to 22 |
| post state: count changed between entry and return; lowered count (`items[3]` outside it) | e1_grow_write, g1_pop2_ok | e1_grow_nowrite POST, g1_pop2 DIV, g2_two_counts DIV | 14 to 19 |
| count past `int[4]` in a contract | | c7: SLOTS x2 (f__wf only; the method reads 0 there) | 10 |
| loop: fill then raise `s->top`; held `*m` under reads(*m) | l1_fill_count, l3_loop_reads_count | INVE, INVP (3), FRAMECNT (unheld count) | 11 to 22 |
| `check` through the local: two checks around a write; in a loop body | k1_two_checks, k2_check_in_loop, k3_in_bound_ok | CHK (2), BOUND (past 4), INIT (uninitialized count) | 7 to 23 |
| unheld count in a contract | | u1 (`*m`): 3 errors; u2 (`t->top`): FRAMECNT + SLOTS; u3 (`0 * t->top`): FRAMECNT only | 7 to 9 |

**Trigger and time (point 6).** Silicon instantiates the clause with the framed read in the antecedent at a call (c1, c1_use_fail_pre) and
at a loop's end (l1, l3); the read is not in the trigger. No timeout, no unproved right program. Times are per file (all its methods), not
per clause; no literal-count baseline was timed.

## 2. Planted faults
| fixture | fault | result | what a check of the text would look for (reasoned, not run) |
|---|---|---|---|
| x_entry_state | (a) `ensures` count read with `old` | WRONG program verifies | no `old(` inside a bound of an `ensures` clause unless the source wrote it |
| x_noframe | (b) the count's f__wf framing row left out (`0 * t->top`, unheld) | WRONG contract verifies | a row for every not-held read; a held one has none, so presence alone cannot be required |
| x_loop_noframe | the same row in a loop | WRONG program verifies | the loop's framing assert of the argument before the class rows |
| x_oneghost_states | (c) one ghost for the count in two states | WRONG contract verifies | the bound of a `_post` clause names a `_post` ghost |
| x_oneghost_counts | (d) one ghost for `s->top` and `t->top` | WRONG contract verifies | two places, two ghosts |
| x_stale_local | (f) local not assigned again after a write of the count | WRONG program verifies | each `check` part assigns the local its rows use, after the read's rows |
| x_noflag | (g) the count's flag row left out | uninitialized read verifies | `perm` and `d_` asserts before the local's assignment |
| x_reach_dropped | (e) `q0 < count` left out of the rows' reach | right program fails (BOUND) | fails closed |
| x_late_local | local assigned after the rows | right program fails (BOUND, CHK) | fails closed |
| x_fresh_ghost | untied ghost for the count in f__wf | right program fails (SLOTS x2) | fails closed |
| x_noframe_free_count | (b) with an unbounded count | still fails, as `bound` not `permission` | the slot rows mask it only by category |
All planted texts are well formed (Silicon typed and verified or failed them). `lint_viper.py` was not run on any.

## 3. For il-analyst-l and the orchestrator
1. **The f__wf framing row is the only guard for an unheld MEMBER count.** The method's own text spells it as the chain that reads 0, so
   the clause is vacuous and everything verifies (x_noframe, x_loop_noframe). The rows must be emitted wherever the read is not trivially
   framed, before the class rows. No twin is possible unless the clamped or bounded form above is used: with a free count the slot rows fail
   too and hide a missing framing row (x_noframe_free_count). A must-fail test with category `permission` sees the difference.
2. **A pointer count `*m` with nothing on `*m`** also fails the method's `requires` itself (Silicon: "Contract might not be well-formed …
   insufficient permission to access p_m__1.v_int", u1; the chain's array branch reaches a `p_m` that may be null). Fail closed; il-analyst-l
   should see what category and line the driver prints beside the f__wf row's (not run: no code yet).
3. **A post-state count must be bounded by an earlier `ensures` conjunct.** `pop` with `owns(*s)` and
   `ensures … forall(nonneg, s->items, s->top)` but nothing on `s->top` fails in f__wf (slot rows: the post count is free). Seen in the first
   run. Right by item 8, but a user will meet it: for Part D's page.

## 4. For mutator-tests
- State the post count before the quantifier: `s->top == cerastes_old(s->top) - 1 && … forall(nonneg, s->items, s->top)`.
- An obligation that divides by an element needs `s->items[3] % 10 + 1` (`items[3] + 1` overflows).
- After a failed assert Silicon assumes it: a twin that also breaks `s->top == n` or `items[1] == 2` reports one error, not two.
- The count-past-the-bound contract gives two errors (one per clause), all at the slot rows.
- A `check` of `s == NULL || cerastes_forall(…)` is refused today (M4.8, question 262): no guarded check fixture that way.

## My own wrong predictions (first run, 45 fixtures; fixtures corrected, then all re-run)
My obligation overflowed (`items[k] + 1`); my `pop` did not bound the post count (item 3); k2 and l1_runs_ahead expected 2 errors, 1 is
right; u1 expected 1 error, 3 is right (item 2); a paren slip in the loop's read; c7 expected 1, 2 is right.

## Not run
No tool run of the new forms (no code); no lint. No fixture for: a guarded `check`'s local (`t__N := (G ? R : 0)`); a `check` or loop with
`a[0]` or a global as the count, a `check` with `*n`; a `bool`, unsigned or narrow count; an arithmetic overflow row of the argument itself; a
structure-element or pointer-element clause; an application with a memory-reading argument; two pointer arguments under one count.
Counsel calls: none. No process of mine is running. Nothing edited outside `S/mutator-ts/`, my state file and this report.
