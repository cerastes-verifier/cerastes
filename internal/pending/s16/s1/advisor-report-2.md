# Advisor report 2 (S16 session 1): lane C, Q4 and Q5

**Verdict: proceed after the changes.** Settled: 2 (Q4, Q5). The owner's: 0. Neither (a) nor (b) is built as briefed:
(a) does not keep n1, n6, n7, n8, and a second class of correct programs breaks that the brief does not have. An exact
condition (d) exists; both halves are built under it, one round, with parking as the fallback. Paths: W = the s16
worktree, S = W/build/s16/s1, L = S/lane-c/src/vir/lower.cpp.

## Questions

**Q4. What is built of C1 and C2.**
- Soundness first: no soundness content (the choice is between two sound texts). As built it fails closed, on correct programs.
- Ruling: **settled: (d), in place of (a), for C1 and C2 alike.** To log: "790 (advisor): a lend keeps the text of before
  question 668 only where, besides the promise and C1's or C2's own test, (T) no call and no loop can run between the
  lending call and the function's return, and (H) the callee holds no group; every other lend keeps the own amount. One
  round: if the re-proof or Audit C shows a correct program that this sends to an error, lane C's code is not landed (C2
  parked by T-C2 row 2, C1's rows at the own amount by T-C1 rows 2 and 3) and the owner is asked at the close."
  - **(T)**, decided before the body is lowered (as `assigned_vars` and `local_init` are), by a walk of the function's
    statements from the end: the set of call expressions after which, on every path to a `return` or the closing brace,
    there is no call (written, ghost, lemma or implicit) and no loop entry or back edge. The lending call is not inside
    another call's argument. A `return` ends a path, so a call followed by `return` inside a loop qualifies; the end of a
    loop body does not. A function with a label, a `goto` or a `switch` has an empty set. Any doubt: the own amount.
  - **(H)** `held_groups(*callee).empty()` (L 13634), at the call.
- Why:
  1. (a) rests on a wrong fact. vlibc's `abort`, `exit` and `_Exit` are `CERASTES_ENSURES(false)`, not `noreturn`
     (`third_party/vlibc/include/vlibc/stdlib.h` 26-37), and the encoder clears the flag for them
     (`src/backend/encode.cpp` 10199-10201; decision 0046 item 5). n1, n6, n7, n8 call that `abort`: they are the
     `ensures(false)` route, measured, and a test on `Function::noreturn` leaves all four at exit 3. Widened to "the
     `ensures` is the constant `false`", an assert-style callee (`ensures(c != 0)`) still ends a path unseen.
  2. A second class, by arithmetic, not run: **the callee holds a group itself.** The older lend is `min(t, S)/(n+1)`
     (`il-analyst-c2/vpr/a_then_keep.c23.vpr` 102-109; `literal_lend_cap`, L 13416): S/2 in the model where the place is
     the group's. A holder's precondition takes S on the same cell (n1's failing row), so the call needs S + S/2 of
     `amt + S`: n1's inequality inside one call. `f` returns `get(p)`, `get` gives back and reads a literal or `K`: an
     ordinary correct program. No probe has a lending callee that names a group (the 45 T-C1 probes, `tc2`, `forms`,
     `adv`, `keepok`: searched). Nothing in (a) or (b) excludes it.
  3. Why (T) is exact. The texts differ only in that model, where the older one takes up to S/2 of the group's share. A
     callee that gives back leaves the state as it was. After one that keeps, only a holder's call, a loop's snapshot, an
     own-amount lend and the return read the missing share (n1, n8). Under (T) the return comes next on every path, and
     the promise makes both texts fail there. With no call after the lend, no path ends before the return, so how a
     path ends no longer matters.
  4. Inside the tables: T-C1 row 3 and 787/788's condition; T-C2 row 1 holds by reading (`p3`, `w8k`, the 18 tests: the
     lend is the last call, `keepr` and `get` hold nothing). The record is amended before the code (Q5).
- The alternative: (c) now: nothing of answer 780 built while an exact test is at hand; it is the fallback above. (a)
  or (b) with a listed residue: a known correct program at exit 3, which T-C2 row 2 and T-C1 row 2 exclude; accepting
  it would be the owner's.
- Agrees with the caller's recommendation: no. Missed: 0046 item 5, and the holder callee.

**Q5. The record amended to what is built.**
- Soundness first: no soundness content.
- Ruling: **settled: amend after Q4, documents only, before the code** (a Commit R-D). To log: "791 (advisor): record
  0075 item 9, 'Amended in S16', as built: (i) the promise as `gives_back_reads` states it; (ii) the bare parameter or its
  bare local copy and a pointee that is not a structure, for C1 and C2; (iii) no loop rule of its own: (T) decides."
  (i) yes as worded. (ii) yes, and for C2 too: see finding 3. (iii) not as worded: the continuing loop takes the own
  amount (exit 3 with either text, nothing lost); the call followed by `return` inside a loop keeps the older text.
- The amendment also: replaces "Then a callee that keeps the cell is wrong" (record line 314) by "... on every path that
  returns"; states (T) and (H) with their reasons and probes; says why `noreturn` was not the test; lists under "What
  stays listed (fail closed, M8)": a keeping callee whose lend is followed by a call or a loop, or that holds a group.
- The alternative: the record left at R-C's text: it would describe a rule that is not the code (invariant 6).
- Agrees with the caller's recommendation: (i) and (ii) yes; (iii) no.

## Findings beyond the questions
1. (blocking for (a)) `encode.cpp` 10201: `f->noreturn = x->does_not_return != 0 && lib == nullptr`. Q4, why 1.
2. (blocking for the build as frozen in `frozen/c1`) the holder callee. Q4, why 2; Needs 1.
3. (should fix) L 19170-19174: C2 returns before the `is_struct()` test, so `if (s == K) gets(s)` over a read-only
   array of structures takes the older text with no probe (788: "a wider form is added only with its correct probe").
   Move the test above the C2 line, or run the pair first.
4. (should fix; invariant 2) n1, n8 and the two holder probes become `expect: verified` tests with their twins: they
   pin (T) and (H) (a build that drops either fails them). Self-test cases for (T) and (H), with and without. T-L's
   battery: (T) dropped, (H) dropped.
5. (note) No run on `frozen/c1` but Needs 1; the sweep waits for the second freeze (the owner's rule, no test runs
   while a fix is queued). The 76 passes of 18:32Z are superseded.
6. (note) Audit C's list: the premise that the promise makes a keeper fail at every return (two parameters that may be
   one cell, the promise on one); implicit calls in C++ mode and calls the statement tree does not show; a lend inside
   `h(get(p), 1)`, `?:`, `&&`; `do`/`while`, `switch`; a callee that holds a group only through its own callees;
   recursion. For Merge M: one more per-function set beside `equated` (L 2706).

## Checked
Read: the brief; the plan (Context, §1, §2 C, T-C1, T-C2, §3 lane C, §7); `internal/questions.md` (the standing rule,
780 to 785); handoff §4, §8; record 0075 item 9 with R-C's paragraph; report 1; the state log; `il-analyst-c2-report-1.md`,
`test-mutator-c-report-2.md`; lane C's diff of `lower.cpp`; n1, n2, n3, n7, n8 with both outputs; `p3` and `w8k`; four
of the 18 tests; the T-C1 matrix; `a_then_keep.c23.vpr`; vlibc's `stdlib.h`; `encode.cpp` 10074-10201; decision 0046 item 5.
Not verified, taken from the reports: every Silicon outcome, the regeneration's byte identity, the 76 passes. By
argument only: finding 2, and that (T) with (H) breaks no correct program.

## Needs
1. Before the code: two holder probes, c23, on `frozen/base` and `frozen/c1` (4 runs, lane C's share). C1: a predicate
   unit, `get` requires and gives back `reads(*p)` and reads a literal or `K[i]`, `f` promises and returns `get(p)`.
   C2: `if (p == K) return getk(p);`. Expected: verified on the base, an error at the call on c1. If c1 verifies them,
   come back before building (H): my model of the lend is then wrong and (T)'s argument needs a second look.
2. On the second freeze: n1, n6, n7, n8 and the two holder probes verify, with `f`'s Viper equal to the base's; the 18
   tests as pre-registered; `x_twice_ok`; the regeneration 0 of 25660; then the sweep.
3. Finding 3's pair, if the form is kept.
