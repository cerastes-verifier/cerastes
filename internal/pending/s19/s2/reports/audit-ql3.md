# Audit QL3, report: the lint of Commit 3L (snapshot `refs/tmp/s19-s2-l3` against l2 and HEAD's lint), Opus

A3 = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/audit-ql3. Line numbers are those of the snapshot's `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/scripts/lint_viper.py` (the worktree's file is identical to it). Edited texts are in `A3/p`, programs in `A3/q`.

## Verdict
- **Hold the lint's commit for one change in one function** (`_rows_run_before`, 26118). The predecessor's findings are closed as reported, but blocking 2 and 3 have one more way in: a guard that an earlier `check` stated and that no longer holds at the claim.
- I tried the change on a copy: `A3/trial-fix.diff`, 8 added lines. It refuses all five texts below, with no new refusal where I ran it.
- **The new rule `lint_bound_arguments` can go in as it is.** Its gaps are gaps of HEAD's lint too.
- **The tool:** no wrong program verified through `frozen/d1`. The five programs below are reported `uninitialized`; three wrong sibling-call programs are reported `unsequenced`. So there is no "does the base verify it too" to answer. The accepted texts are hand edits of emitted Viper.

## Blocking for the lint's commit
**1. A stale guard counts as stated.** `guarded_claim_problems` (26146) lets a claim's rows stand under any condition that an earlier `check` of the run states. `_rows_run_before` (26118) walks back over assignments of locals and over labels, so it also takes a condition from before its variable was assigned, or from before a jump target that another path enters. Rows under the wrong arm are then accepted. They check nothing.

| Program (member `s[i].x` of an array without a value) | Edited text | HEAD | l2, l3 | Silicon |
|---|---|---|---|---|
| `w1.c`: `CHECK(x > 0); x = -1; CHECK(x > 0 ? true : forall(..))` | `w1_swapped.vpr` | refuses | accept | verifies |
| `w3.c`: the same with a `bool g` and `g \|\| forall(..)` | `w3_swapped.vpr` | refuses | accept | verifies |
| `w4.c`: `CHECK(x > 0); x = -1; CHECK(forall(..))`, rows put under `x > 0` | `w4_guarded.vpr` | refuses | accept | verifies |
| `l3.c`: `if (!g) goto done; CHECK(g); done: CHECK(g \|\| forall(..))` | `l3_swapped.vpr` | refuses | accept | verifies |
| `s1.c`: the same through a `switch` that falls through | `s1_swapped.vpr` | refuses | accept | verifies |

- `w4` is an old position: HEAD accepts its text as emitted and refuses the edited one. For the other four HEAD refuses the emitted text too, by position, which is the measure of the last two audits.
- l1 accepts the three `w` texts as well; I did not run l1 on the last two.
- Without the earlier `CHECK(x > 0)`, l3 refuses `w1`'s edit, so the stale guard is the cause.
- **Tried:** walking back, (a) stop at a label that a `goto` of the method names; (b) skip a row, or an `if (S)` block's rows, that reads a local assigned further down.

## Should fix
1. **An assignment inside a one-line `if` passes the new rule.** `change()` in `lint_bound_arguments` (4371 on) looks at the lines after the assignment, not at the rest of its own line. `two_oneline_if.vpr` (`if (c != 0) { b__0 := .. }`) is accepted; the same on three lines is refused. An operand assigned behind the binding on the same line is also accepted. HEAD accepts both, and the lowering does not write them.

## Your three questions
**1. The predecessor's findings: closed as reported.**
- I linted all of `A2/p` again. The texts named in blocking 1 to 3 and in should-fix 1 are refused, and `n6r` is accepted. Should-fix 3 rests on the author's unit test, which I ran.
- Three "swapped" files there (`g1b`, `g1bx`, `g6`) are identical to their originals, so their "accepted" says nothing.
- My neighbours of **blocking 1**, both refused: two clauses with the same guard and the second one's rows gone (`x5`), and the same with a clause between them (`x3`).
- Of **blocking 2**, all refused: two nested guards, each stated by an earlier clause of a loop, with the rows swapped on either guard, only the flag rows swapped, and all rows gone (`y1`).
- Of **blocking 3**, both refused: bound and flag rows, and flag rows alone, put under `x > 0` in a `check` with a bare member claim (`y5`). HEAD accepts these two.
- The neighbours that pass are blocking 1 above.

**2. The binding rule.**
- **Refused, as they should be:** a second assignment, a read above the binding, an operand changed between the binding and the call, the same conditional written out, and the other local's conditional written out.
- **The rows can still speak of another value than the one passed.** These are accepted by l3, l2 and HEAD alike, so they are notes 1 to 3 below.
- **The fallback:** a call is written out only where something between changes the value. Where a sibling call can really change it (`bump(h) + gw(&a[h->v != 0 ? 1 : 0], 1)`, both orders), the tool reports `unsequenced`.
- **What the rule leaves to others:** in 20,161 emitted texts, the `Ref`, `Int` and `Bool` locals that hold a conditional and reach a call are only `t__`, `b__` and program variables, so the name pattern is wide enough. A `t__` or `b__` without a conditional is held by no rule: assigned a second time before the call, it is accepted by all three lints (`two_plain_twice.vpr`, `two_split_twice.vpr`).

**3. Accepted now, refused by l2 or HEAD?** Against l2: only `n6`, `n6b` and `n6r` as emitted, which is right (the `if (S)` block). Against HEAD: texts in new positions as the tool prints them, and the five of blocking 1.

## Notes for `internal/notes/s9.md` (HEAD's lint has the same gap)
1. **A call's arguments are not compared with its rows:** the two locals swapped, one passed twice, the plain base passed, or a conditional that no local holds (`two_third_cond.vpr`, `param_*_flip.vpr`, `leaf_flip.vpr`, `count_flip.vpr`). Viper still checks the callee's `requires` on what is passed, but the postcondition then speaks of the wrong element. No Silicon run on these.
2. **The rows above the binding read the written-out expression.** An operand changed between them and the binding, or a binding with other arms, is accepted (`param_*_opbefore.vpr`, `*_bindflip.vpr`).
3. **Extending the binding rule to locals without a conditional:** its part (1) looks cheap. Over the 3,597 texts whose call takes a temporary, the whole rule refuses 40. The 12 I looked at are all part (2), where the local rightly keeps an older value (`q++`). Part (1) alone was not run.
4. **Plain elements in a `check`:** `w2` (rows under the other arm), and `v1` and `v4` (the second check's rows gone after `p = b`, the first check's stand for them) are accepted by all three. The trial fix also closes `w2` and `v1`, not `v4`.
5. **One of a clause's two framing rows dropped** (`e7`, `x3`, `x5`) is accepted by all three.
6. **A lint refusal of the tool's own text:** `ENSURES(r, r ? forall(..) : forall(..))` on a pure function (`x2.c`) is refused by all three (guard grouping, record 0061 item 11). It fails closed, but a test of this form would turn the lint red.

## What ran and what did not
- **Suites:** `BoundArgumentTests`, `QuantifierAuditTests`, `QuantifierPositionTests` (45 tests) and `BoundClassTests` (2) pass on the snapshot.
- **Silicon:** the five texts verify, one run at a time. My first forms of the jump case (`l1`, `l2`) do not verify, so they are not findings.
- **The trial fix as filed:** no new refusal on 94 fixtures and probe texts, nor on 445 emitted texts with a guarded quantifier (random samples of 1,389).
- **Its earlier forms:** (b) alone: 541 of those texts and 171 tests of 14 classes, clean. (b) with `goto` labels only: 401 texts, clean.
- **Not run:** the full lint suites and the 26,528-file corpus, with or without the trial fix; the test classes on the fix as filed; C++20 for my programs; `lint_mutate.py` beyond its new test class. I read the lint and mutation code of the diff, not its fixture texts line by line.
- **Discarded:** my first lint pass over `A2/p` refused everything because the copies did not see `internal/decisions`. The results above are from the pass after I fixed that.
- **Repeat:** `A3/emit.sh <name>` (text only; `ST= A3/emit.sh <name>` for the full tool), `A3/sil.sh <file>`, and `A3/w5.py`, `lb.py`, `s7.py`, `b2.py`, `y.py`, `c1.py`. Nothing of mine is left running; I wrote only under A3.
