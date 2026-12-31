# auditor, report 1 (S21 session 1, Audit I): E21 (565eca293b, g2a) and E4 (part1-e4.patch, g2b)

VERDICT
- **E21: PASS WITH SHOULD-FIX.** No wrong program verifies; no blocking issue. One shape keeps exit 3 (issue 1).
- **E4: PASS WITH SHOULD-FIX.** No wrong program verifies; no blocking issue. The same shape, worse in a heap program (issue 2).

BLOCKING: none.

SHOULD FIX
1. (E21) src/vir/lower.cpp, `held_group_loop_rows`, the two `emit_assert(perm(lvloc(B).lv) >= share)` rows.
   A callee that keeps the liveness share ALONE (`requires(live(x))`, nothing in `ensures`) still ends in exit 3 when the
   function holds a string literal and one more group (a second literal, equal or not, or a `const` array). The
   `permission` line is printed, and "cerastes bug" beside it.
   Program (auditor-I/p/e52_ne_watch.c, C23):
       void watchc(const char *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }
       main: const char *a = "abc"; const char *b = "xbc"; watchc(a); int i = 0; loop (i < 4) { t = b[0]; i++; }
   Expected: `permission` at the `while`, exit 1. Observed on g2a: that line and "internal check ... Loop invariant
   acc(lvloc(block_of(LIT_1())).lv, write / 3) might not hold on entry", exit 3. Base: exit 3.
   Same on g2a: equal literals (e36, also C++20), a tail (e53), literal kept beside `const char K2[]` (e56), K2 kept beside
   a literal (e57), the keep inside the body (e62). Exit 1 as wanted: two `const` arrays (e59), a `const` structure beside
   a literal (e60), and every keep of a `reads` (e50, e51, e54, e58, e12).
   Likely cause (inferred, not traced in Silicon): after the failed comparison Silicon goes on with it as a fact; with one
   group that is a contradiction and ends the path, with two it only says that the two blocks are one.
   Cure measured by hand on the .vpr: the row as `assert acc(lvloc(B).lv, share)`, the invariant's own text, as a marked row
   (`insufficient.permission`). e36: 1 error, exit 1. Controls with the edit: literal_after_live_keep 1 error,
   const_stat_scalar_loop_live_keep_inside 1 error, literal_after_guarded_lend verifies. The lint, encoding.md ("Map") and
   the self-test's expected reason name the comparison and would follow.
   No test covers it: every live-keep test and self-test case holds ONE group. Add a must-fail with two, before and inside.
2. (E4) The same keep, two groups, and a heap place on the kept literal (p/f01_heap_two_watch.c: a `malloc`, c = "abc",
   d = "xyz", watchc(c), a loop that reads *c and *d). Expected `permission`, exit 1. g2b, C23 and C++20: exit 3, with an
   unmapped "Fraction kl_h1__0 might be negative": the snapshot subtracts a whole share from one that lost a part.
   Base: exit 3. The cure of issue 1 is NOT enough here: with it the negative fraction stays (3 errors); with the snapshot
   also cut at `none`, one unmapped invariant error stays (LIT_2). No cure found. The `reads` keep in the same program
   is right, before and inside the loop (f02, f03: exit 1).

NOTES (none is a wrong `verified`)
3. h61 / h57: a function with `reads(*p)` whose local is `p` or a pointer into K, written through in the loop: g2b prints the
   right `permission` and also an internal value clause of `*p`, exit 3. Base: exit 3. So "a write into the `const` array
   gives `permission`" (T-G) does not hold for this shape. Without the group (h62) the base gives exit 1. The read-only
   twin (h60) goes from exit 3 to verified.
4. A right program whose invariant reads `*c` (c into a literal or K) is refused in a heap program with "which this loop does
   not hold" (h20k on g2b). Base: exit 3 for the literal. The base says the same without a heap (h20n): an older limit.
5. A place through a loaded pointer of a parameter stays exit 3 (t02, t03; base the same): the record's stated limit.
6. The base has issue 1's defect at a `return` too (e55: exit 3 with the `permission` line). Outside this diff.
7. The .c must-fail tests with a `reads` keep would not notice the loss of the value row or of the flag row alone (the
   other fails at the same line; from the code, no mutant run). The self-test's counts of 3 do. Of a literal, no
   self-test case has the keep inside the body; two .c tests do.
8. memory.adoc says "at its `while`"; for a `do` and a `for` it is that keyword's line (e11, e02).

WHY I HOLD E21 AND E4 SOUND
- E21 only adds `assert`s, each a permission the unchanged invariant asks for right after. The lower.cpp diff has no
  `inhale`, `assume` or axiom.
- E4 changes only the amounts of the snapshots `kl`, `kv`, `kd`. `kt`, the leak row's exemption and the group's invariant are
  untouched, and each amount is asked at the entry before the body uses it.
- No vacuity: a false `check` inside and after the loop is reported in six E4 programs (v_*).

REPRODUCED, on the lane (table: auditor-I/table.txt; programs auditor-I/p, outputs auditor-I/out)
- Wrong programs on g2b, all refused: writes into K through a pointer into a `const` structure, a member, an element, a row, an
  array member (h07, h22w, h23w, h24w, h36w), and with a pointer that moves between K and a heap cell (h50, h51); use after
  free (h09, h30, h31), leaks (h08, h32), free of a pointer that may be K's (h33), uninitialized (h52), stale value (h53).
- Keeps on g2a, `permission`, exit 1: in the condition, the step, a `do` condition, a lemma, through a function pointer,
  a string atom, a structure member, after a `goto` out of nested loops, in `main` with argv, a body without braces, a
  share that comes back through the result (e19; base exit 3). `owns` on K fails at the call; a `break` after a keep, outside
  `main`, fails at the `return`; a predicate over a `const` object is refused.
- Right programs verified by the base: h02, h04, h05, h06, t01, t04, t05, t06, h58 verify on g2b too, times within 4 s.
  A literal read put into the loops of 16 corpus files: 7 verify on both builds, 8 are rejected on both (instance loops),
  1 not measured on both (150 s). No right program that the base verifies is refused.
- Right programs that verify on g2b: a pointer that is K's or a heap cell's (h11), two literals (h13), a counted block
  beside or mixed with a literal (h34, h34m), a member, element or row pointer (h22, h23, h24), a lend in the loop (h12).
- Position: the same line in both modes for e01, e02, e11.

NOT REACHED
- The analyst's figures (self-test counts, the regeneration of 19,893 files, 46/46 and 64/64): not re-run.
- The lint: not part of the two diffs, not read. No mutants.
- A place through a global pointer, C++ references and range-for, `CERASTES_KEEPS` walks, vlibc-heap programs, a loop after a
  keep that calls a holder of a literal.
- Most probes ran in C23 only.
