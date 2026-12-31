# The planning's probes for S23 (2026-12-31)

Run once each by the planning session, one verifier run at a time, with the binary of the worktree `m4.8`
(`build/cerastes`, built 2026-12-31 03:40 UTC from the joined tree, code `16b59a7724`), `--std` by the extension
(c23), `--timeout=120`. S23's Step 0 runs them again as table T-0, in both modes
(`.claude/plans/s10-security-evaluation.md`, §5.3). `vpr/` holds the Viper of the rows quoted in the plan.

| Program | What it asks | Outcome on the base |
|---|---|---|
| `a1_check_dead_local.c` | `check(p != NULL)`, `p` points to a local whose block ended | `error lifetime @ L10` |
| `a2_inv_dead_local.c` | the same comparison as a loop invariant | **verified** (the gap) |
| `a3_pure_same.c` | `check(same(p, q))`, a `pure` function that compares its two dead arguments | **verified** (the gap) |
| `a4_ensures_freed.c` | `ENSURES(p != NULL)` over a body that frees `p` | **verified** (the gap) |
| `a5_ensures_result_eq_freed.c` | `ENSURES(r, r == p)` with `return NULL` | `error postcondition @ L8`: wrong for another reason, no information |
| `a6_requires_plain_param.c` | first spelling of a6 (`p == p`) | status 2, `cerastes-self_comparison` |
| `a6_plain_param.c` | `check(p != NULL \|\| p == NULL)` on a parameter with no atom; a call with a dead argument | `error lifetime @ L6`, `@ L16` |
| `a7_order_one_null.c` | `check(!(p <= q))`, `check(p <= q)`, `check(q <= p)` with `q` null | `f` verifies; `error check @ L15`, `@ L22` |
| `a8_check_after_free.c` | `check(p != NULL)` after `free(p)` | `error lifetime @ L10` |
| `b1_loop_live.c` | `check` in a loop body on a parameter with no atom (`p`, `q`) and on a local's address (`l`) | `error lifetime @ L13`, `@ L15`; `l` passes |
| `b3_loaded.c` | `check(n->next == NULL \|\| n->next != NULL)` under `cerastes_owns(*n)` | `error lifetime @ L11` |
| `c1_id.c` | `return p;` for a parameter with no atom | `error lifetime @ L6` |
| `c2_is_null.c` | `return p == NULL;` for a parameter with no atom | `error lifetime @ L6` |
| `c3_eq.c` | `return p == q;` for two such parameters | `error lifetime @ L5`, twice |
| `c4_reads_param.c` | `cerastes_reads(*p)` in `requires`, `ensures` and the invariant; `check(p != NULL)` in the body and the loop | verified |
| `q1_elems_live.c` | a quantifier over two pointer elements that are alive | verified |

**The spike of the quantified row** (`vpr/q1.vpr` is the tool's text; `q1b.vpr` has one line inserted by hand before
the `ensures`' quantified `assert`; `q1c.vpr` is its twin with `== write` in the place of `> none`), Silicon run
directly with the pinned jar and Z3, two verifiers:

```
assert forall q9: Int :: { loc(block_of(p_p__0), q9) } ((offset_of(p_p__0) <= q9) && (q9 < (offset_of(p_p__0) + 2))) ==> ((loc(block_of(p_p__0), q9).v_ptr_int != null) ==> (perm(lvloc(block_of(loc(block_of(p_p__0), q9).v_ptr_int)).lv) > none))
```

`q1b.vpr`: "Silicon finished verification successfully in 8.47s". `q1c.vpr`: one error, "Assert might fail", 12.93 s.
So the row is provable and not vacuous.

**Read beside them:** `tests/memory/own_list_is_empty.c` verifies; in its Viper the first node's liveness cell is held
directly beside the list instance (`assert (head != null) ==> perm(lvloc(block_of(head)).lv) == write`), and the
code's row for `s->head == NULL` passes there.

**What they show:** code and a `check` ask `assert (p != null) ==> perm(lvloc(block_of(p)).lv) > none`; a loop
invariant and an `ensures` emit no such row; and a pointer parameter without an atom is not known to be alive in its
function, so programs that verify already hold liveness for whatever their code uses.
