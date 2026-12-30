il-analyst-Q3, S19 session 1, Part B on Part A's text. Paths under S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1.

OUTCOME: Part B is on `refs/tmp/s19-s1-a1` in S/b1-wt (uncommitted; 7 files, +827/-169), with the four open things built. Self-test 0 problems (2022 rejection cases); format.sh conforms.
Final binaries: S/frozen/b1 (refrozen; S/b1-wt/build/env.sh names them).

PROOF OF NO CHANGE (item 5)
- Regeneration with the final binaries against S/c4-regen: 39786 vs 39786 files, differ 0, none only on one side (S/q3/regen.log: 19893 written, missing 0; regen-cmp.log).
- Self-test Viper against Part A's own binary (S/q3/st-a1 vs st7): 0 of 12460 files differ; 60 new, all `fqp_*`; none gone (the five removed cases are rejections).
- S/q3/rej.py: 181 files, 336 runs, 12 not matching = the six flips in two modes, nothing else (S/q3/rej.log; they now reach the solver, timeout 0).

BUILT
- Q2229 (lower.cpp, `binary` lazy_and; CMode::Inv and `check`/do-once only): the quantified conjuncts of the left operand are left out of the right operand's guard; plain ones stay. A conjunct holding a quantifier goes whole
  (`(c ? forall : p != NULL) && x` loses the `p != NULL` too: stricter). Against q-wt's text on one mixed program (S/q3/inh): 77 lines differ, each an `assert`/`invariant` with parts deleted; no `inhale`/`assume` in either file.
- Right and wrong (S/q3/p, runs/r2): chk_right, arm_right, inv_right, once_right verify. chk_wrong, inv_wrong, once_wrong fail with TWO errors each (the claim, and `out-of-bounds` on `b[k]`); the old draft gave the claim alone.
  A draft test that expects one error line must list both.
- "The quantifier frames x's row": I COULD NOT build the false alarm. frm_chk, frm_inv, frm_inv_split verify: the row is asked where the quantifier is claimed, and what proves the claim proves the row. It can only arise if Silicon needs the
  quantifier as a hypothesis. Way out: `x` as a clause of its own after the quantifier's (`g || forall(..)`, then `g || x`).
- Item 3: both messages now read "in a `check`, a ghost value or the invariant of a `do ... while (0)`". A quantifier itself in a ghost value stays refused in every position, as on the base (S/q3/g, 5 probes).
- Self-tests in selftest_cases120.inc: 11 rejections (`forall || atom`, `forall || instance`, three `pure` `requires`, six for item 7's mirror: check, ghost, do-once, each with `*a` and `a[n-1]`) and the pair
  `fqp_call_through_pure`/`_wrong` (both PASS in Silicon). Each fails with its rule switched off; the pair then fails in lowering ("the pointer a quantified read subscripts is not a variable").

FOR YOU TO KNOW
1. ADDED, not in the briefing: check.cpp had no refusal for a quantifier under `||` or an arm in a `pure` `requires` (only encode.cpp), so no checker-level self-test could exist. I repeated the rule in `clause()`, beside Part B's call of
   `mark_forall_positions` (fail closed; no source program reaches it, the encoder refuses first). That line is outside the plan's listed `check.cpp` ranges, though in no other row's.
2. Item 6 "through nested applications" and the recursion guard have NO program and no self-test. From C++ a `pure` `requires` cannot apply a `pure` function that reads memory (encoder), and check_program refuses a function that applies
   itself there (record 0062 item 10). A two-level chain built as VIR lowers, but Silicon then fails it in `f_g__2__wf` ("insufficient permission to access loc(block_of(p_a__0), q0).v_int": a ghost snapshot only for the directly quantified parameter; I have overwritten that run's files): fail closed. The code stays
   as it is; the record's "through nested applications" promises more than any program can use. Your call whether to trim it.
3. LINT (lint-owner): S/part-b-shapes.md has each new form and what must stay refused. Beyond Q2's a) to d), e) is new work for the lint: a loop invariant prints `(G) ==> ((forall ..) && x)` as ONE line, and a later obligation names it in its prior
   (refused today: runs/r2/inv_right.vpr:92, 93). On the lint as it stood in W: 34 problems in 39 probe files (S/q3/lint.log).

One slip, redone: a first regeneration and rej.py ran on a build that still had the last mutation in it (two checker rules off). Rebuilt, re-frozen and repeated; the figures above are the repeat.

NOT RUN: check.sh, run_tests.py as a whole, run_selftests.py, the test drafts, the six flipped programs in Silicon. No counsel calls.
