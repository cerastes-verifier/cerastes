# T-S and the roots for Parts F3 and F2 (mutator-ts, M4.5e3 s4; abeeeb3ef8 rows; pinned Silicon and Z3, S/tools/memrun, 2 runs)

**No wrong twin verified without a planted fault. No stop.** Every F3 and F2 form tried verifies under 30 s (max 23.6 s) and its twin
fails at its own row. Item 10 (a pure callee's quantified clause at `p->a`): the fixtures show it, so by the record it is built.
Hand-built Viper, not emitted by the tool, not linted, no inhale or assume. Times are wall, 2 runs at once on a machine another
session loaded.

Files (all under `S/mutator-ts/`): `gen_ts4.py` (generator), `final/*.vpr` with `.out`/`.time`, `table-fx.txt` (92 of 92 ok),
`check.py`, `run.sh`, `vac.py` (methods only: the session's `vac.py` also probed a `function` body and gave a parse error), `vac/`,
`vacgs/`, `vacap/`; roots: `roots.md`, `probes/`, `probes2/`, `apps/`, `out/`.

## 1. Roots (roots.md, the whole table)
Every root × mode of item 6 is framed by one single read today except **a heap (`malloc`) structure's `p->a` in a loop invariant**
(`permission`); its `check` is framed. F3 `g[e]` and `gv[e].x` are framed in contracts under `owns` and `reads`. The quantifier and
the applications are refused today with "array member" / "global array in a contract" texts; `first(gs.a, 4)` has two other texts
(the folded address constant). **Existing behaviour:** a call to a function with a quantified `requires` already accepts `p->a`, `s.a`,
`gs.a`, `g` as the actual (right values verify, wrong ones `precondition`).

## 2. T-S, the built forms
| group (fixtures) | verified | twins, each at its row | s |
|---|---|---|---|
| F3 `g` under `owns`, `reads` (d), a body write, `old`, f__wf uses of fact (b), (d), pre/post | g_own_both, g_own_write_ok, g_reads_both, g_wf_pre_use, g_wf_keep_d, g_wf_old, g_old_nochange | POST, DIV (8 twins) | 9 to 17 |
| F3 caller that establishes the clause | g_caller | g_caller_fail (PRE) | 6 to 16 |
| F3 global array of structures, one leaf, `owns` and `reads` | gv_leaf_own, gv_leaf_reads | 3 twins (POST) | 14 to 17 |
| F3 a fact over `g` used through `p == g` | g_formal_method | g_formal_method_fail (POST) | |
| F2 `p->a` `owns(*p)`, `reads(*p)`, a write; f__wf fact (b), (d) | m_own_both, m_own_write_ok, m_reads_both, m_wf_pre_use, m_wf_keep_d | 7 twins (POST, DIV) | 9 to 13 |
| F2 `gs.a` (ghost rooted at the global, root path r0) | gs_own_both, gs_reads_both | 2 twins (POST) | 13 to 16 |
| F2 loop fill of `p->a` and of a local `s.a` (framing, bound, flag, clause) | m_loop_pa_fill, m_loop_sa_fill | 2 twins (USER), m_loop_pa_past (BOUND, FRAME) | 8 to 14 |
| F2 `check` | m_check_pa | m_check_pa_fail (CHK), m_check_pa_past (BOUND) | 9 to 18 |
| F2 application over the array part: contract, f__wf, `check`; no keep fact (iii) | m_app_contract, m_app_wf, m_app_check | POST, DIV, CHK, m_app_wf_post_free (DIV) | 9 to 19 |
| F3 application over `g` in a contract (`reads`), method and f__wf; no keep fact | g_app | g_app_fail (POST) | 13 |
| F2 application in a loop invariant over the member's place (`apply_inv`) | m_app_loop | m_app_loop_fail (USER) | 10 to 22 |
| item 10: pure callee with a quantified clause at `p->a`: contract, f__wf, `check` | m_appq_contract, m_appq_wf, m_appq_check | POST, DIV, PRE | 11 to 24 |

Vacuity: every verifying fixture above (and every planted one) has a copy with `assert false` before each method and loop end;
every probe reported and nothing else.

**One listed limit, fail closed** (`g_formal_wf_limit`): in f__wf there is no fact (c) between a global and a formal, so with
`p == g` a clause over `g` does not serve an obligation over `p[1]` (DIV). Method mode proves it (the heap joins them).

## 3. Planted faults (right = the wrong contract fails; planted = with the fault it verifies)
| pair | the fault | changes what Silicon proves | what the lint would have to check (reasoned, not run) |
|---|---|---|---|
| x_formal | one ghost for `p->a` and a formal | yes | the ghost keys of f__wf are the keys of the method's quantified receivers (root, root path, leaf path): a key missing or shared is refused |
| x_twostruct | one ghost for `p->a` and `q->a` | yes | the same rule |
| x_p1a | `p[1].a[0]` tied as `p->a[0]` | yes | a tie's scalar ghost: read its address from its framing row; only item 5's forms (i), (ii) have a key; the tied ghost is that key |
| x_global | `g[0]` under a formal's ghost | yes | the same rule (address names `GB_g`) |
| x_range_d | (d) for a member root from a range atom (holds nothing at n == 0) | yes | (d) on a member-root ghost only beside the cell atom's array-part rows (`reads(*p)` or the member); never from a range atom |
| x_celld | (d) for `p->a` from `reads(p->n)` | yes | the atom behind (d) must hold the member (its rows over `member(p,0)` at `amt_0`) |
| x_c_mf | fact (c) between a member root and a formal | yes (premise `block_of` equal, modelled) | no (c) where either key has a root path or a global root |
| x_c_mm | fact (c) between `p->a` and `q->a` (`p == &v[0]`, `q == &v[1]`) | yes | the same rule |
| x_noatom | global read without its atom: the framing row is the block test alone | yes in f__wf; the method's own requires gives Viper's "insufficient permission" (fail closed, x_noatom_method_planted) | a `GB_g` disjunct only beside an atom's rows on `g` |
| x_appkeep | keep fact (iii) for a member argument under `owns` | yes | no (iii) where a pointer argument is not a bare variable |
| x_appqrow | the f__wf row of the callee's quantified clause at `p->a` left out | yes: the method takes the guard's default and the wrong contract verifies | the row is emitted: needs a must-fail test (decision 0067) |
| x_wide | (d) over `0 <= s < 8` on `int a[4]` | **no**: the framing row of the slot past N fails first and is assumed | an exact-interval check is text only; no twin can exercise it |

All planted texts are well formed Viper. I did not run `lint_viper.py` on them (it does not admit the new forms yet).

## 4. For the implementers (spellings the fixtures assume; see gen_ts4.py)
Ghost names `hvq_<m>__GB_g__N_<st>`, `..__GB_gv__N_m0_..`, `..__GB_gs__N_r0_..`, `..__p_p__0_r0_..`. Framing disjunct of a global:
`block_of(loc(GB_g(), q0)) == GB_g() && 0 <= offset_of(..) && offset_of(..) < N`; of a member array: today's array-part test with the
binder slot. In a loop over a member the receiver is `member(v_p__0, 0)` / `member(v_s__0, 0)`; no bound local was needed.

## 5. Test-writing notes
- A past-the-bound loop must keep its clause true at entry and after the havoc (the fixture's count is `i < 4 ? i : 5`, with the array
  written before the loop); it gives two errors (bound, framing). A past-the-bound `check` gives one (the bound row, then assumed).
- A failing call with a quantified precondition over a local `s.a` took 84 s today (probe `callw_sa`; passing 18 s): over the 30 s
  wall-time habit for twins. Prefer a parameter or a global in must-fail call tests.

## What I got wrong before the run (fixtures corrected, then re-run)
- `app_g` paren nesting (11 application fixtures gave parse errors).
- m_check_pa_past: predicted bound and value, got bound only (assumed afterwards). x_wide_right: predicted 2, got 1 (same reason).
- m_loop_pa_past: my first two counts claimed slots the loop had havocked (extra USER errors); third form as predicted.
- vac.py inserted probes in a function body.

## Not run
No tool run for the new forms (no code yet); no lint; no fixture for a range place or two places of one member in a loop, for
`p->t.a` (names only differ), for a pointer variable `q->a` in code (same block term as `p->a`), for a loop invariant's application that
writes the array, or for an application over `gv` (a `pure` function takes no structure pointer). Counsel calls: none. No process of mine is running.
