# Audit QL2, report: the lint after Audit QL (snapshot `refs/tmp/s19-s2-l2` against l1 and HEAD's lint), Opus

A2 = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/audit-ql2. Line numbers are those of the snapshot's `scripts/lint_viper.py`. Every edited text named here is in `A2/p`.

## Verdict
- **Hold the lint's commit.** All seven dangerous texts of Audit QL are refused, but neighbours of both B1 and B2 still pass. Each is an edited text (of a wrong program, but for `k5b`) that the new lint accepts, Silicon verifies and HEAD's lint refuses.
- Three small changes close them; I tried them on a copy (below).
- **The tool:** no wrong program verified through `frozen/b5` (33 wrong programs, all reported; two more were rejected as unsupported), so there is no "does the base verify it too" to answer. The texts are hand edits of emitted Viper.

## Blocking for the lint's commit
**1. B1 is open where the earlier clause's predicate reads the array twice.** `lint_pf_quantified_framing`, 25905 and 25912.
Such a clause prints two framing rows and uses one; the spare one then stands for the missing row of the next clause.
- `e7.c`: `ENSURES(r, forall(taut2, a, n))`, then `ENSURES(r, !r || forall(past, a, n))`, where `past` reads `a[n]`. The tool reports `permission`. With both rows of the second clause gone (`e7_drop60_61.vpr`): HEAD refuses, new lint accepts, Silicon verifies.
- `e9.c`: `forall(taut2) || r`, then `r || forall(past)`. The only framing row of the second clause gone (`e9_drop60.vpr`): the same result.
- Tried: when a clause takes a row, mark every row with the same prior and trigger as used. All seven e7, e8 and e9 edits I gave it are then refused.

**2. B2 is open where an earlier clause states the claim's guard.** `guarded_claim_problems`, 26030: `claim.prior - loop_atoms` is empty, so the claim is skipped, although its rows can stand under the other arm.
Programs: `x > 0` as a claim, then `x > 0 ? forall(..) : true`, the array never given a value. The tool reports `uninitialized` on each.

| Edited text | HEAD | New lint | Silicon |
|---|---|---|---|
| `g1x_swapped.vpr` (member, `check`) | refuses | accepts | verifies |
| `g3x_swapped.vpr` (member, loop) | refuses | accepts | verifies |
| `g3_swapped.vpr` (plain, loop) | refuses | accepts | verifies |
| `g3_dropped.vpr` (plain, loop, all 8 rows gone) | refuses | accepts | verifies |

The same programs with `!g` or `!g || ..` are refused, only because the lowering wraps those two texts differently.

**3. A member claim in a `check` that has no guard, with its rows under one.** Same line: a claim without a guard is left to `LeafRows`, which does not compare the guards.
- `n1x_unguarded.vpr` (rows under `g`, claim bare): HEAD refuses, l1 and the new lint accept, Silicon verifies. This is an old position.
- `k5b_unguarded.vpr` (rows under `!readsp(p)`): HEAD **and l1** refuse, the new lint accepts, Silicon verifies. (`k5b.c` itself is right and verifies; the edit takes the guard off its claim, which then reads elements without a value.)
- Tried for 2 and 3 together: `if not claim.prior - {"true"} and not any("member(" in recv for recv, _t in reads):`. All six texts above are refused.

**What the trial changes were checked on:** no new refusal on the fixtures or on any program text of the two audits; 116 tests of nine quantifier and leaf classes pass with change 2+3. The full suites and the full corpus were not run with them.

## Should fix
1. **A read that names no binder keeps no guard** (`b[0]` beside the quantifier, or in its argument, in a loop invariant). The rule at 22784 asks for a flag line, not for its guard, and `_element_reads` leaves such reads out. `k4t_b0swapped.vpr`, `k8l_b0swapped.vpr`: HEAD refuses (by position), l1 and the new lint accept, Silicon verifies. By Audit QL's measure this is B2 again. I put it here because the rule itself is as old as record 0082; take it into the same commit if you can. In a `check` the swapped rows are refused.
2. **The new rule refuses the tool's own text of a right program.** `n6r.c`: `do .. while (0)` with `INVARIANT(0 <= i)` and `INVARIANT(g || forall(any, a, 2))` verifies; HEAD and l1 accept its text, the new lint refuses it. By reading: the later clause's marked rows stand in `if (S) { .. }`, and `_rows_run_before` (25979 on) stops at the brace, so it sees neither the rows nor the earlier clause. It fails closed, but the first test of this form will turn the lint red.
3. **`pf_unguarded_prior` misreads a clause of two wrappers without parentheses** (25709 to 25713). `(X ? 1 : 0) != 0 ==> (Y ? 1 : 0) != 0`, and the same with `||`, is read as `X`. HEAD and l1 refuse such a row, the new lint accepts it. I have not seen the printer write this text. Fix: take the wrapper apart only if `!=` splits it in exactly two and no `||`, `==>` or `?` stands at its top level.

## Your three questions
1. **B1, B2 closed?** Not fully: see 1 to 3 above. Refused, as they should be: rows of another array (`n3`), rows of one arm for the other (`n4`, `n4l`), rows under a stronger guard, swapped rows under `!g` in a `check` and in a loop, dropped rows in a `do .. while (0)` (`g6`), globals and pointer parameters. Rows under a weaker guard are accepted, which is right.
2. **Can a claim hide in a line that is no chain?** One way found: a claim whose prior names an earlier quantified clause, `(S && forall_b && !g) ==> forall ..`, with the line after it made plain (`k2_hidden.vpr`, its rows gone, verifies). HEAD accepts it too, so it is a note. Eight other wrappings (`true &&`, `S &&`, `&& true`, `? 1 : 0`, `!!`, `g ||`, `false ||`, `let`) are refused at the claim's own line.
3. **Accepted now, refused by l1 and HEAD?** Two: `k5b_unguarded.vpr` (from `reach_free_pfs`; closed by change 2+3) and should-fix 3. Otherwise only texts exactly as the tool prints them: Audit QL's `q` probes, `e4_left_only`, `k5`, `k5b`.

## Notes for `internal/notes/s9.md` (HEAD's lint has the same gap)
1. `k2_hidden.vpr`, above.
2. A member claim without a guard in a **loop**, its rows under a guard (`m2_unguarded_g.vpr`), and a plain one in a `check` (`n1_unguarded.vpr`): accepted by all three lints. Change 2+3 also closes the first. No Silicon run on these two.
3. A flag row whose antecedent is made false (`&& (1 == 2)`) is accepted under a guard (`n7l`). HEAD refuses that text only by its position; I did not try an old position.
4. One of two flag rows of the same element dropped (`n3`, row 89) is accepted by all three; your note 2 says so already.

## What ran and what did not
- Reproduced: the seven texts of Audit QL are refused; `e4_left_only` and the `q` probes are clean; `QuantifierPositionTests` passes on the snapshot.
- Silicon: 11 edited texts, one at a time, all verified.
- The full lint suite with change 2+3: stopped by me at 661 tests for the time box, no failure until then.
- All three trial changes on a random sample of `S/w2/vpr` (files up to 400 KB): 177 of the 473 files with a `pure` framing row and 286 of the 1,392 with a guarded quantifier; none refused.
- Not run: the author's 24 shards and 26,991-file corpus, c++20 for the probes, Part C's Viper.
- `n1_two_apps` is still refused by all three lints as emitted; I did not look into it.
- Repeat: `A2/gen.sh <name>` (tool), `A2/sil.sh <file>` (Silicon), `A2/a*.py` (three lints), `A2/l2/scripts/fix2.py` and `fix3.py` (trial changes; fix3 holds both). Nothing of mine is left running; nothing was written outside A2.
