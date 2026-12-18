# Audit P (M4.6 session 6): the three VeriFast string ports

Auditor: soundness-auditor (fresh instance). Time box 30 minutes (13:28 to 13:58 New York). Build audited:
`W/build/m4.6/s6/frozen/c2/cerastes` (W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6).
[R] = I ran it or read the cited text myself in this audit. [I] = inferred, or taken from the port writer's files
without a run of my own. Scratch (probes, outputs, kept Viper): /tmp/claude-1000/s/148884288000/scratchpad/{probe,out,vpr,vf}/.

## Verdict: BLOCKING (one item, two files, header text only)

No soundness fault found: nothing wrong verifies, each port proves the contract it states, and the content claim of
each original is kept (`result == length(cs)`, the copied contents, `(result == 0) == (cs1 == cs2)` in both
directions). The one blocking item is a precondition that is stronger than the original's and that the Adaptation
paragraphs do not admit (the criterion's "a precondition stronger than the Adaptation paragraph admits").

## Blocking list

**B1. `vf_memcpy`, `vf_memcpy1` and `vf_memcmp` refuse a zero count with a null pointer, the originals accept it, and
no header says so.**
W/tests/memory/verifast/memcpy.c:6 (Adaptation (3)), :17 and :32 (the two `requires`);
W/tests/memory/verifast/memcmp.c:6 (Adaptation (3)), :26 (the `requires`).
- VeriFast: `chars_(a, 0, _)` and `chars(a, 0, nil)` say nothing of `a` (`count == 0 ? cs == nil : ...`,
  ~/Documents/verifast/bin/prelude.h:351-361) [R]. Scratch copies of the two originals with a caller added
  (`memcpy(0, 0, 0);` and `int r = memcmp(0, 0, 0); assert(r == 0);`) verify: "0 errors found (21 statements
  verified)" and "0 errors found (16 statements verified)" [R: `~/Documents/verifast/bin/verifast -c`, the binary
  dated 2026-10-07, files scratchpad/vf/memcpy_null0.c and memcmp_null0.c].
- cerastes: the range atoms require `p != null` and `offset_of(p) + count <= len(block_of(p))` whatever the count
  (the `requires` rows of `f_vf_memcpy__0` in scratchpad/vpr/memcpy.c23.vpr) [R]. The port plus
  `vf_memcpy((char *)0, (const char *)0, 0);` gives `permission: calls vf_memcpy, which needs to own the range the
  pointer points to, without owning it` at the call; the port plus `vf_memcmp((const char *)0, (const char *)0, 0)`
  gives `permission: calls vf_memcmp, which needs to read the range the pointer points to, without the permission to
  read it` at the call [R: frozen/c2, c23; scratchpad/out/memcpy_null0.c23.txt, memcmp_null0.c23.txt]. A zero count
  with one-past-the-end pointers (`vf_memcpy(b + 1, a + 1, 0)`) is accepted [R, same run].
- The headers present the atoms as the original's chunks ("`requires chars_(dest, count, _) &*& [?f]chars(src,
  count, ?cs)` is `0 <= count && cerastes_owns_range(dest, count) && cerastes_reads_range(src, count)`") and the only
  bound they discuss is `0 <= count`. Neither the Adaptation paragraph nor the "Left out" line admits the stronger
  precondition.
- Fix (text only, no contract change): one sentence in Adaptation (3) of memcpy.c and of memcmp.c, for example "the
  range atoms require a non-null pointer into a block even when `count` is 0, where VeriFast's `chars(p, 0, nil)`
  says nothing of `p`: `memcpy(0, 0, 0)` verifies against the original and is a `permission` error here". A twin that
  pins the sentence is cheap (`memcpy_test_null_zero_count`: `permission` at the call, 27.5 s in my run).
- Weight: this is a header-claim fault, not a soundness fault (the ports are callable on fewer arguments than the
  originals, never on more). It concerns the empty range only. I list it as blocking because the briefing's
  criterion names this case; if the orchestrator reads "the property the port is named for" as excluding the empty
  range, it is the first should-fix item instead. `strlen.c` is not affected (a string has at least its terminator,
  so VeriFast's `string(s, cs)` also makes `s` a valid pointer).

## Each port's claims against the original

### strlen.c
- Original: `requires [?f]string(s, ?cs); ensures [f]string(s, cs) &*& result == length(cs);` (25 lines) [R].
  Port: `requires cerastes_string(s) && cerastes_strlen(s) <= INT_MAX`,
  `ensures cerastes_string(s) && 0 <= r && (size_t)r == cerastes_strlen(s)`.
- Content claim kept [R]: the emitted `ensures` is `res == sl_s` (scratchpad/vpr/strlen.c23.vpr:80), and `sl_s` is
  the length because the `requires` rows pin it: a zero at `s[sl]` (line 66) and no zero below it (line 67).
- The precondition is stronger by `cerastes_strlen(s) <= INT_MAX`, admitted in Adaptation (3) [R]. The bound is the
  exact one: `i++` runs only while `i < strlen`, so a string of `INT_MAX` characters is admitted [I: reasoning].
- "`-disable_overflow_check` hides the bound" [R]: testsuite.mysh:477 is `verifast_both -c -disable_overflow_check
  strlen.c`, lines 475 and 476 verify memcpy.c and memcmp.c without it; VeriFast without the flag on a scratch copy
  reports "strlen.c(6,14-16): error: Potential arithmetic overflow. (Cannot prove (i + 1) <= INT_MAX.)", with it "0
  errors found (8 statements verified)". The twin `strlen_bound_dropped` reports the same fault at the same place
  (`overflow` at the `for` line) [R: c23, 12.1 s].
- `0 <= r` is implied by the original's mathematical equality, and it is load-bearing here: without it the contract
  is refused, `conversion` at the `ensures` line [R: scratchpad/probe/strlen_ensures_no_sign.c, c23, 8.3 s].
- Verifies [R]: c23 12.9 s, c++20 10.0 s ("verified (2 functions ...)").
- "Left out" line: complete for the ghost text (binders, the loop's `ensures`, the `open`). `main`'s `requires
  true;` and `ensures true;` are named in Adaptation (6), as in memcpy.c (7); they carry no claim.
- Line map: checked entry by entry against the original, correct [R].
- ~/Documents/verifast is at 0fb63506 [R].

### memcpy.c (`vf_memcpy`, `vf_memcpy1`, `test`)
- Original: `requires chars_(dest, count, _) &*& [?f]chars(src, count, ?cs); ensures chars(dest, count, cs) &*&
  [f]chars(src, count, cs);`, the same for `memcpy1` in slice syntax, and `test()` [R].
- Content claim kept: `cerastes_forall(vf_same, dest, src, count)` (every `dest[k] == src[k]`, `0 <= k < count`),
  with `src` unchanged because only a read share is lent (said in Adaptation (3)). A caller gets the content:
  `test()`'s `buffer2[5] == '!'` verifies, which needs both the quantifier and `buffer1`'s values after the call
  [R: verified, c23 27.8 s, c++20 34.7 s, "3 functions"]; without the quantifier in the `ensures` the check fails
  (`memcpy_ensures_no_forall`, `check` at L48) [R: c23, 43.2 s].
- `chars_` to `chars` (the destination initialized): `CERASTES_MUST_INIT`; the emitted `ensures` has the `d_schar`
  rows of `dest` and the `requires` does not ask for them [R: read of scratchpad/vpr/memcpy.c23.vpr].
- Precondition: `0 <= count` is admitted as redundant [I: the port writer's probe, not re-run]. The null pointer at
  a zero count is not admitted: B1.
- `vf_memcpy1` is checked on its own: `memcpy1_body_wrong_value` [I: twin-out, not re-run].
- Line map: correct [R]. "42 lines": see S4.

### memcmp.c
- Original: `requires [?f1]p1[0..count] |-> ?cs1 &*& [?f2]p2[0..count] |-> ?cs2; ensures ... &*& (result == 0) ==
  (cs1 == cs2);`, no caller [R].
- Content claim kept in both directions: `(r == 0) == vf_equal(p1, p2, 0, count)`. `vf_equal`'s body is the
  recursive definition of equality on `[i, n)` and its two `ensures` state `r` if and only if
  `cerastes_forall(vf_same, a, b, i, n)` [R: read; the same two `ensures` as `__vlibc_bytes_equal` in
  scripts/test_vlibc_contracts.py:1274-1279]. Verifies [R]: c23 66.3 s, c++20 43.5 s.
- A caller can use both directions [R: scratchpad/probe/memcmp_caller.c, verified, c23 58.6 s, c++20 58.5 s]: `{1,2}` against
  `{1,3}` gives `r != 0`, `{1,2}` against `{1,2}` gives `r == 0`. With the two checks swapped both fail, `check` at
  each [R: memcmp_caller_wrong.c, c23 58.7 s, c++20 55.9 s]. So the contract is not read in one direction only.
- The emitted `ensures` is `(res == 0) == (G ? pf_vf_equal(..) : false)`, `G` being `vf_equal`'s precondition
  without its permissions (scratchpad/vpr/memcmp.c23.vpr:101) [R]. `G` holds wherever the contract applies: it is
  made of facts the `requires` gives about the parameters, none of which a call can change [I: reasoning].
- No sign claim, as the original has none; said in Adaptation (6) [R].
- Precondition: B1 (VeriFast proves `memcmp(0, 0, 0) == 0`).
- Line map: correct [R]. "22 lines": see S4.

## The cast question: `(size_t)i` of a possibly negative `int` in an annotation

**Answer: the cast is checked for its range. It is neither modular nor an unchecked mathematical value, and it cannot
hide a value C would wrap. No soundness issue, and not a spec that reads differently from C.**

- Why the probe verified [R]: in the port writer's kept Viper of that probe
  (W/build/m4.6/s6/test-mutator-p/vpr/strlen_invariant_no_lower.c23.vpr:100) the cast's own obligation is a loop
  invariant, `invariant !((v_i__1 < 0) || (18446744073709551615 < v_i__1))`, emitted before the written clause. It
  is proved on entry (`i == 0`) and after each iteration (`i++` from `i >= 0`). The invariant "without `0 <= i`"
  therefore still proves `0 <= i`: it holds, so nothing was reported.
- It fails when the value can be negative [R: scratchpad/probe/cast_annot.c, frozen/c2, c23 and c++20, the same five
  errors in both modes, each "conversion: the value may not fit in `unsigned long` (a conversion must be exact)"]:
  `CERASTES_CHECK((size_t)x < 10u)` and `> 10u` with `x == -1` (L7, L13; so neither the mathematical nor the wrapped
  reading is taken); `CERASTES_ENSURES(r, (size_t)r == (size_t)a)` over an `int` (L17, in the `__wf` method);
  `CERASTES_INVARIANT((size_t)i <= 20u && ..)` with `i == -1` on entry (L26); `CERASTES_REQUIRES((size_t)a < 10u)`
  (L34). In `CERASTES_DECREASES((size_t)n - (size_t)i)` with `i == -5` it is `conversion` at the clause, and an
  unsigned difference that can go below 0 is `overflow` [R: scratchpad/probe/cast_decreases.c, c23].
- One consequence to know: a call `p4(-1)` of a function whose `requires` is `(size_t)a < 10u` is not reported at
  the call: there the clause is asserted with the value as written (`assert (((-1) < 10) ? 1 : 0) != 0`,
  scratchpad/vpr/cast_annot.c23.vpr, method `f_p5__5`), and the cast's obligation stands only in the callee's
  `__wf`. The error is at the `requires` (L34), so the translation unit never verifies [R: no error at L41].
- Governing text: record 0022 item 1 (a conversion must be exact, `(unsigned)x` included), item 2 ("contracts and
  annotations: the obligations of a clause are checked in its `__wf` method under the earlier clauses", also for a
  function without a body) and item 7 (no wrapping cast). Code: W/src/vir/lower.cpp:17616-17624 (the `Convert` to
  an unsigned type: `range_obligation`, category `conversion`); W/internal/encoding.md:249. Tests that already pin
  it in annotations: W/tests/scalar/negative/char_literal_requires_xff.c:44,
  W/tests/memory/negative/pred_seq_seq_sum_no_guard.c:34 [R: read, not run].
- What follows for the port: S2 (a header sentence names the wrong row) and S3 (an optional twin).

## Twins: does each test the fault it names

All 16 do, by reading each against its port [R: read]; results: the port writer's run (run/run1.out: 53 passed, 1
failed, the failure being `memcmp_invariant_no_result` c23 at the 300 s limit, since moved to tests/long with
`timeout: 900`; run/long1.out: 2 passed) [I: their output files]. Re-run by me on frozen/c2, c23, each with exactly
the registered line and category [R]: `strlen_ensures_off_by_one` (7.4 s), `strlen_bound_dropped` (12.1 s),
`memcpy_ensures_no_forall` (43.2 s), `memcmp_equal_no_compare` (65.3 s). `memcpy_test_short_dest`'s corrected
category (`out-of-bounds` to `permission`, same line) is within standing answer 160 and is recorded in its header.
What the set does not cover is S1.

## Should fix

**S1. memcmp.c: no test pins the direction "`r == 0` only if the contents are equal", and the default tier pins
neither direction of the contract.** The only twin that fails on `(r == 0) == vf_equal(..)` at `vf_memcmp` is
`memcmp_invariant_no_result` (equal contents must give 0), and it is in tests/long. `ensures_not_one` pins that the
exit with 1 is reachable, `equal_no_compare` pins the helper's first `ensures`, `vacuity` pins reachability. The
port has no caller, so nothing in the tree would notice an `ensures` weakened to one direction (memcpy.c has
`test()` and `memcpy_ensures_no_forall` for that). The body-side mutant (`result = -1` replaced by `result = 0`)
is not shown to be refused with an error: on frozen/c2, c23, "Silicon did not finish within 300 seconds", and
again "did not finish within 840 seconds" with `--timeout=840` (rc 3 both times) [R:
scratchpad/out/memcmp_less_branch_zero.c23.txt and memcmp_less_branch_zero.long.c23.txt]; the port writer saw the
same at 300 s on frozen/base, and for `p1[i] <= p2[i]` [I]. A timeout is fail-closed (rc 3, nothing verifies), so
this is a coverage gap and not evidence of unsoundness. **Not determined:** whether Silicon ever reports the
`postcondition` for this mutant; a run with a longer limit on an idle machine, or a profile of where Silicon spends
the time in the mutant's Viper (scratchpad/vpr/memcmp_less_branch_zero.long.vpr), would settle it. A cheap pin exists: the caller pair above
(about 58 s each, both modes, under a load average near 20), as a test and its twin; the
orchestrator decides the form (the original has no caller).

**S2. strlen.c:6, Adaptation (4), names the wrong row.** "of the invariant's two conjuncts either alone verifies
...: the measure's row of non-negativity carries the other" is right for the dropped upper bound (the measure's
unsigned subtraction, `strlen_invariant_no_upper.c23.vpr:102`) and wrong for the dropped `0 <= i`: that one is
carried by the cast `(size_t)i`'s own `conversion` row, an invariant (`strlen_invariant_no_lower.c23.vpr:100`) [R].
Suggested: "... the cast `(size_t)i` carries `0 <= i` as its own `conversion` row (record 0022 items 1 and 2), and
the measure's unsigned subtraction carries `i <= cerastes_strlen(s)`".

**S3. Pin the cast answer in the port's twins (optional).** `strlen_ensures_no_sign`: the `ensures` without
`0 <= r`, `conversion` at the `ensures` line, 8.3 s [R: c23 only].

**S4. Line counts in two headers.** memcpy.c:5 "42 lines, the last without a newline" and memcmp.c:5 "22 lines,
the last without a newline": the originals have 43 and 23 lines (42 and 22 newline characters, which is what
`wc -l` prints), and the line maps themselves end at "52 : 43" and "47 : 23" [R].

**S5. Twin locations in two headers.** memcmp.c:4 "the twins are negative/memcmp_*.c": one of the four is
W/tests/long/memory/negative/memcmp_invariant_no_result.c. memcpy.c:4 "negative/memcpy_*.c" does not match
`memcpy1_body_wrong_value.c` [R].

**S6. The port writer's report is behind the tree.** test-mutator-p-report-1.md says "I did not move anything";
the state file and the tree say `memcmp_invariant_no_result` moved to tests/long. There is no report 2. The
mutation lane is still open: lane1-owed.md lists 22 NEW unkilled groups "closed before the part's commit by a twin
or a stated reason", and lane2 had started [R: files read; not audited].

## Notes

- N1. A model difference that is not the ports' own: a range atom lies in one block of `char` elements, while
  VeriFast's `chars` can be the bytes of any object. I do not ask for a header sentence.
- N2. The VeriFast binary I ran is dated 2026-10-07; its commit is not determined (sum.c's header says the same).
- N3. All times were measured with a load average of 8 to 24 on 16 cores.

## What I did not run

`scripts/run_tests.py`, `--check-headers`, `scripts/check.sh`, viper_mutate, the native compiles; 12 of the 16
twins and every twin in c++20 (I read the port writer's outputs for those); `memcmp_invariant_no_result` (long);
the port writer's probes `strlen_invariant_no_lower`/`no_upper` and the copies without `0 <= count` (I read the
kept Viper of the first two). Whether the claims "Pre-registered ... before any run" in the twins' headers are true
is not determinable from the tree (the files are untracked, there is no history).

## Processes

Every verifier run I started has ended or was stopped by me; at most two ran at once. Nothing was written inside
the repository.
