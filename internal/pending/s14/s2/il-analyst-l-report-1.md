# il-analyst-l, report 1: table T-O (the gate) — PASSED

Both planning K2 programs, brought to record 0077's form, verify in the pinned Silicon in under 15 s (three runs each), and each must-fail variant of b1 and b2 fails at its own row. No counsel call. No tree file changed.

## Measured [R]
Command: `il-analyst-l/run.sh` (Silicon as `src/driver/silicon.cpp` runs it: --exhaleMode=2, one verifier, through memrun; at most 4 at a time).

| Target (`il-analyst-l/target/`) | Result | Seconds |
|---|---|---|
| b1_count.kw.vpr | verified, 3 runs | 4.4, 4.5, 4.4 (first batch 4.4) |
| b2_push_all.kw.vpr | verified, 3 runs | 5.9, 5.8, 5.7 |

Must-fail variants (first error of each; full text `target/results.txt`):
- b1 no_giveback: `perm(P_nodes(s->head)) >= write` (the planning's row), and now also record item 6's `w_r ==> perm(W) == none`.
- b1 no_step: `forperm t [t.tok] :: false` (planning's row).
- b1 no_when: `Folding P_nodes__1(w_p_0)`, value clause `< 2147483647` (planning's row).
- b1 script_no_fold: `Folding PW_nodes__1(w_p_0)` insufficient permission, then the token row (planning's rows).
- b1 then_wrong: `Packaging wand` at the entry package, on TWO conjuncts of one line: the new range conjunct first, then the equality (the planning's row); also the overflow row of the ghost `i + 1` at the step, and the postcondition. Both package errors are one place and one category (invariant-entry).
- b1 when_weak: `Applying wand might fail` in the script (planning's row).
- b2 no_giveback: the hand-over rows (planning's two), then postcondition and the w_r row.
- b2x_post: the postcondition alone. b2y_nobound: the written fold's value clause and the give-back's WHEN row (planning's two).
- vacuity (`assert false` at the end; after the back-edge rows), b1 and b2: each fails at that assertion (no vacuous state).

One extra form I generated, not a planning variant: `b1_count.fail_no_link_row` (the step without the link row) VERIFIES, as it must: b1 is a correct program; the row only rejects wrong ones. It is not a must-fail test.

## What the targets hold beyond the planning's `vpr/b*.kw.vpr` [R: `target/mk.py`]
link row before the step's package; `w_r_0` and the resets of every ghost at the method's start; `if (some w_n != w_g)` around the `else` package; item 11's range conjunct on the `then` side, written `!((e < MIN) || (MAX < e))` as an invariant's obligation is; comparisons as an invariant writes them (`((c) ? 1 : 0) != 0`, inside the wand too: Silicon accepts it); ghosts' own overflow rows before each assignment; give-back guard `w_r && perm(W) > none && perm(P(w_c)) >= write`; item 6's rows (`w_r ==> perm == none`, the two backstops at the end; own-shape `forperm` and the wrapper row at the back edge).

## For lint-owner and edg-backend (provisional text; the binding one is `part-f-rows.md` from Step 2) [I]
- Names: `PW_nodes__1`, `pgw_nodes_count__0`, `w_h_0 w_p_0 w_c_0 w_r_0`, `w_g<k>_0 w_n<k>_0`.
- `PW_` and `pgw_` stand behind the last predicate, before the first function; declarations and resets behind the method's last local; K2's end rows: `w_r ==> ...`, `forperm a, b, e.. [W] :: false`, `forperm x [PW] :: false`.
- The targets have no `.map` file. The must-fail b1/b2 texts are beside them (`*.fail_*.vpr`); `mk.py` regenerates all from `il-analyst-l/base/*.base.vpr` (byte-identical to the planning's `base/`, checked with diff).

## Item 14 / question 1416 for K2 [I, from record 0070 item 1 and `walks_user_predicate`, encode.cpp:41690]
A K2 predicate is `p == NULL || (owns_block(p) && P(p->m) && value clauses)`: the one nested instance is unconditional for a non-null `p`, so with the link row the step script's `fold P(w_p)` must consume the cursor's unit; the entry wand has no script; the `else` wand's `apply` needs `PW(v)`. No K2 shape found where nothing forces the left side.

Next: Step 2 (the lowering), waiting to be resumed; `il-analyst-v-ready.md` did not exist at 14:12Z.
