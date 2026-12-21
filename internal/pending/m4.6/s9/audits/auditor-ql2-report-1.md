# auditor-ql2 report 1 (M4.6 session 9): re-read of the fix to `lint_held_lends` after Audit QL

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, S = W/build/m4.6/s9, Q = /tmp/claude-1000/s/477356763462/scratchpad/ql2 (my scratch; nothing written under W).
[R] = read in code or in output I produced in this audit; [I] = inferred. Every lint with `CERASTES_JOBS=1`. No Silicon run (share). The `advisor` tool was not called. 14:36Z to 14:56Z.
Audited text: `S/audit-ql2.diff`; its body equals `diff -u` of `S/lint-owner-668b/audited/a` against `audited/b`, and `audited/b` is byte for byte the four files of W now [R].

## Verdict
**The fix does what Audit QL asked, on Audit QL's texts, and its two new checks refuse nothing in the real output I ran. Nothing unsound found. Both new rules can be dodged by spelling (D1, D2), and one finding outside the fix's diff needs your ruling (N1): the rule refuses text that question 668's emitter writes for a shape no test has.**

Blocking list (my rating): **empty for the fix.** Two items are yours to rule:
- **N1** (should fix; not caused by this fix): two lends in one call beside a read-only global group. The emitter's rows are refused by the rule's context check.
- **D1** (should fix; blocking only by the letter Audit QL used for B1): `rc_v4` with one space added lints clean, the token stage included.

## Question 1: are B1 and should-fix 1 closed? Yes, for the audit's texts
[R, `Q/q1.py`: the rule alone and the whole Python-level lint with the origin's map]
| Text | Rule | Whole Python lint |
|---|---|---|
| `rc_v3` | refused at 117, "without its terms" (v and d cells) | 4 problems |
| `rc_v4` | refused at 117, "without its terms" (liveness) | 3 problems |
| `ro_pd` | refused at 110, 111, 112, 114, "next to a `/`" | 5 problems |
| `p1` | refused at 112, "next to a `/`" | 3 problems |
| `rc_orig`, `ro_orig`, `orig` | accepted, rewritten (1, 4, 1 lines) | 0 |
| `rc_v8`, `ro_rows_plain`, `ro_arg_plain`, `plain` | accepted (as the owner's report says: should-fix 3 and note 4) | 0 |

Should-fix 1 ("a chain that is not a subexpression") is closed as a class, not only for the texts [I from R]: the context alphabet is `( ) < > ? : /` (scripts/lint_viper.py:21285), `/` is the only one that binds tighter than the chain's `-`, and a bare `CHAIN` directly before or after `/` is refused (21304). Two-group chains too [R, `Q/q4.out`, fixture `lend_cell_two_lit` line 170]: `write / C2`, `C2 / 2`, `write / (C2)` refused; `(C2) / 2` accepted.
Also reproduced [R]: `HeldLendTests` 19 tests OK (16 s); `LendClassTests` 5 tests OK (7 s); the three new classes over the 20 fixtures: 145 / 9 / 12 mutants, all refused at their line by the rule; with the class's check ablated 145 and 9 are clean in the whole Python lint, 7 of the 12 `lend-div-appended` are clean and the rule is silent on all 12. These are the owner's numbers.

## Question 2: can the new rules be dodged? Yes, both
All texts are in `Q/d/` with their maps. **The lint's command line, token stage included (`TOKEN_CHECK = True`, 22161), reports 3 problems in 15 files, all three on the control `c_rc_v4`; the 12 `d_*` files are clean** [R].

**D1. A bare `perm` of the same place in another spelling passes B1** (scripts/lint_viper.py:21315, `x not in chained` is equality of the place's text; 21205-21210, what is a head at all). On `rc_orig` line 117 [R, `Q/q2.py`]:
- the 2 liveness chains replaced by a plain `perm` (the 8 cell chains kept), accepted and rewritten, whole lint 0 problems: `perm(lvloc(block_of((v_p__0))).lv)`, `perm( lvloc(block_of(v_p__0)).lv)`, `perm(lvloc(block_of(v_p__0)).lv )`, `perm(lvloc(block_of(v_p__0 )).lv)`, `perm(lvloc((block_of(v_p__0))).lv)`, `perm((lvloc(block_of(v_p__0))).lv)`, `perm(lvloc(block_of(loc(block_of(v_p__0), offset_of(v_p__0)))).lv)`;
- the 8 cell chains replaced (the liveness chains kept), accepted, 0 problems: `perm((v_p__0).v_schar)`, `perm(v_p__0 .v_schar)`, `perm( v_p__0.v_schar)`, `perm(loc(block_of(v_p__0), offset_of(v_p__0)).v_schar)`, the same with `+ 0`; one respelled `v` cell alone is enough;
- refused as they should be: the same spelling, `(perm(..))`, `perm(..) / 1`.
`d_live_space` and `d_cells_space` differ from `rc_v4` and `rc_v3` by whitespace only, so they are the programs Audit QL saw Silicon verify [I; not re-run]. Not unsound, for Audit QL's reason (an amount is exhaled and given back; Silicon proves the caller holds it). The printer cannot write the spaced or doubly parenthesized forms [I], and a lowering that forgets the terms prints the canonical head, which is now refused: that is why I rate it should fix. The owner's report names only the `loc(block_of(A), offset_of(A))` case as residual.
Fix measured on real output: on a line with an accepted chain, every `perm(` must be a head that `_lend_heads` recognizes (0 others on all accepted chain lines of every corpus below [R, `Q/q3.py`: `nonhead_perm` 0]), and places are compared after whitespace and redundant parentheses are removed. **Not** "a bare head of any place": `Q/probe/three.vpr` line 156 is emitter output with a chain of `v_p__0` and the plain `perm` of a local `v_x__2` in one call, and the rule rightly accepts it [R].

**D2. A chain as the divisor passes the operand check** (scripts/lint_viper.py:21304, `/\s*\(*\s*CHAIN` wants the parentheses contiguous and the chain first in the divisor). Accepted, whole lint clean [R]:
- `f_set__0(v_p__0, write / ( (C)))` (one space), also for a two-group chain, and in `assert none < (write / ( (C)))`;
- `write / ((none < (C)) ? (C) : write)`, `write / (write < (C) ? write : (C))`, `write / (none > (C) ? write : none)`, `write / (amt_0 < (C) ? amt_0 : (C))`, in the argument and in the row.
The message and the docstring say "never the divisor". Base level in the rows and the argument (no other rule reads them), not unsound. Fix that refuses nothing real: on the marked text every `/` is followed by a number (0 of the 301 divisions on the rewritten text of 646 accepted real chain lines are anything else [R]).
The briefing's "chain inside a `?:` next to `/`" is handled correctly [R]: `((none < (C)) ? C : write) / 2` and `(C < write / 2 ? C : write / 2)` are accepted and the chain is a whole operand there; `(none < (C)) ? write : C / 2` and `C/2` are refused.

Notes: `write` in place of the liveness amount, or of the cell amounts, is accepted by the whole lint (`d_live_write`, `d_cells_write`) [R]: no rule reads the amount's structure, before or after 668; not B1's. No mutant class changes the divisor side (only the unit test's direct asserts, scripts/test_lint_viper.py `test_a_chain_next_to_a_slash_is_a_parenthesized_dividend_and_nothing_else`) and none respells a head.

## Question 3: does the fix refuse anything the emitter writes? The two new checks: no. The rule: yes, one shape
[R, `Q/q3.py`: the rule in process on every file with a chain-shaped line; the whole Python lint where a map stands beside]
| Corpus | Files | Rule problems | Lines rewritten | Whole Python lint |
|---|---|---|---|---|
| `il-analyst-668b/lend` | 196 | 0 | 270 | 174 files, 0 problems |
| `il-analyst-668b/st`, `st2` | 4793 each | 0 | 56 each | not run |
| `il-analyst-668b/q`, `p` | 54, 16 | 0 | 61, 7 | 39 files (q), 0 problems |
| `il-analyst-668b/regen` | 12474 | 0 | 0 | not run |
| `proof-q/vpr` | 12580 | 0 | 274 | 681 files, 0 problems |
| `proof-q/st` | 4748 | 0 | 56 | not run |
| `base/vpr`, `base/st` | 12380, 4701 | 0 | 0 | not run |
| fixtures | 20 | 0 | 37 | 20 files, 0 problems |
Command line, token stage included [R]: the 200 new `heldgroup_lend` files of `proof-q/vpr`: **200 files clean**; the 47 `mc_lend_*` of `proof-q/st` (byte-identical to `il-analyst-668b/st`'s): **47 files clean**. `proof-q/st-lint.log` ("79 problems in 4748 files") is the BASE lint's (q-wt's lint equals base-wt's [R]); it is not this lint's verdict.
On the base corpora no line has an accepted chain, and the new code runs only under `if spans:` (21383-21385), so the fix cannot change a base verdict [I from R]. The 30-minute command-line runs on the base corpora I did not repeat (the owner's `cli-base-vpr.out`, `cli-base-st.out`: read).

**N1. The rule refuses real output for two lends in one call beside a read-only global group** (scripts/lint_viper.py:21285-21286, the frame `assert P >= A` with an alphabet that has no `+` or `==`). Probe `Q/probe/three.c`: `static const int K[2]`, `set2(int *p, int *q)` owning both, called as `set2(p, &x)` and as `set2(p, r)` from holders of `K`. `frozen/q/cerastes` (no Silicon: the `silicon_timeout` hook) writes the rows
`assert perm(lvloc(block_of(v_p__0)).lv) >= (((perm(..) - T) / 3) + ((lvloc(block_of(v_p__0)) == lvloc(block_of(v_x__2))) ? (perm(lvloc(block_of(v_x__2)).lv) / 3) : none))`
at 153, 154 (parameter and local) and 233, 234 (two parameters); the whole Python lint reports exactly these 4 lines, "a lend amount stands only as ..." [R, `Q/q5.py`]. The other lines of the two calls are accepted (149, 150, 156, 229 to 232, 237).
- Not this fix's: the diff changes only the docstring of `_held_lend_context_ok`, and the check is False on the row with `CHAIN` as with `(CHAIN)` [R].
- No test has the shape: none of the 200 new files has a term and an aliasing sum on one line [R]; `heldgroup_lend_two_cells_lit` has a literal holder, whose amounts go through `t__N`, so its sum rows carry no chain [R: its c23 rows 154 and 155 in `proof-q/vpr` are about `t__0` and `t__1`]. So 668's amount inside the pair row of a holder with no cap has no must-verify and no must-fail test, and the lint cannot read it.
- Fail closed in the lint; `cerastes verify` does not lint, so a user's program of this shape goes to Silicon unread. **Not determined: whether `three.c` verifies.** What settles it: `S/frozen/q/cerastes verify Q/probe/three.c --std=c23` and `--std=c++20` under Silicon, then either a frame for the pair row with its twin and tests, or a pin.

## Not checked
- Silicon on any text; the c++20 mode of the two probes.
- The audited lint on `three.vpr` in process (the snapshot under `audited/a` does not load on its own; what I got from it is unusable and I do not rely on it).
- The whole `test_lint_viper.py`: the owner's run (pid 220766) had not ended at 14:53:57Z (`S/lint-owner-668b/test_lint_viper.out`: dots only). `test_lint_mutate.py`: "Ran 103 tests ... OK" read from the owner's output, not re-run.
- The 16 older mutant classes (Audit QL ran them on the audited text).

## Processes and files
Nothing written under W (`python3 -B`; `--keep-vpr` into Q; `git status --short` shows no entry of mine). Nothing of mine is running. Scratch: `Q/h.py`, `q1.py` to `q6.py`, `mk.py`, `q4.out`, `d/` (15 texts with maps), `probe/` (`two.c`, `three.c`, their `.vpr`, `.map`, `.out`).
