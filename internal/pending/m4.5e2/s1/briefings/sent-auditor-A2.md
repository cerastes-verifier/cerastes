You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

This is a SHORT READ, round A2, of M4.5e2 Part A's final tree, after a full round A by another instance (its report:
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1/build/m4.5e2/auditor-report-A.md; its probe
sources: .../build/m4.5e2/audit-A/ (audit-A to audit-A7)). Round A read the composed snapshot refs/tmp/e2-a01; it
found nothing blocking and four should-fix items, and two of its probes could not be run because its box lane was
deleted mid-round (an owner's cleanup, not the code).

The snapshot is refs/tmp/e2-j2 (7480628821) in the worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (detached; checked out at it) and in the box
lane ~/cerastes-e1e2/audit (built from the same commit). Drive the lane with
`cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1 && . build/m4.5e2/box.env &&
scripts/box_lane.sh run audit sh -c '<command>'` (you may read the session worktree m4.5e2-s1 but never write it; the
lane's job count is 4 [or 32 inside 21:00-05:00 UTC: check `scripts/box_lane.sh quota`]: never pass a larger -j, one
run at a time; stop a probe that passes ten minutes and report it as a timeout). In the lane, `build/cerastes verify
<file> --keep-vpr` runs one program; `python3 scripts/run_tests.py -j 4 <files>` runs tests.

The round's subject is the diff from round A's snapshot to this one, in src/: `git diff refs/tmp/e2-a01 refs/tmp/e2-j2 --
src/` (the lowering's gaps sub-step and freeze sub-step, refs/tmp/e2-il07 -> e2-il11 -> e2-il14; the encoder's
e2-edg04 -> e2-edg09: the widening to address constants, its narrowing, all row-pointer arithmetic rejected, the
copy rejection), plus the tests added since (tests/memory/ptr_arith_*, the Flips A changes). Read first: record 0065
items 1 to 5 as amended (internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md in the session worktree;
questions 468 to 480 are its settled questions), round A's report, and the agents' reports in the session worktree's
build/m4.5e2/: il-analyst-3-report-1.md (the gaps and freeze sub-steps), edg-backend-report-7.md, -8.md and the next
(the widening, narrowing, rows, copy rejection), edg-backend-report-9.md (Part A's first joined proof) and the
joined proof of this tree (build/m4.5e2/edg-backend-report-11.md, when it lands), lint-owner-report-3.md.

This round, A2:
1. The widening, which nobody has audited: an address constant the front end folds (`int *q = ga + 2;`, `set(ga +
   2)`, `int *e = gm[1] + 3;`, C++'s `int *e = &g + 1;`) is now read from its original expression (record 0065 item
   2, question 474 as narrowed by 478). Check that it is read as the element address with item 2's rows, never from
   the constant's byte offset. **A must-fail probe for an offset that crosses rows by bytes: `int gm[2][3];` then
   `int *q = gm[0] + 4;` (and `set(gm[0] + 4)`), read through: it must be `out-of-bounds` (4 is past one past the end
   of row 0, whatever the bytes say). If it verifies, that is blocking.** Also `int *q = ga + 4;` (one past, formed,
   not read) and `ga + 5` (reported; EDG warns #170-D there).
2. The narrowing: `pdiff` and the orderings stay closed inside any folded constant (`const_depth == 0`); an address
   constant whose original expression holds a difference or an ordering keeps today's rejection.
3. Row pointers: all pointer arithmetic on a row pointer (`m + i`, `m - i`, `m++`, `m1 - m2`, an ordering) is rejected
   at its C line by the encoder, with a check.cpp backstop (question 479); `m[i] + j` (an `int *` into a row) is still
   built and still bound to its row.
4. The copy rejection (question 480): a structure copy whose source is `*(q - k)` and whose structure has an array
   leaf is rejected at the C line and by check.cpp; a copy from such an element with no array leaf, an `Add`-form
   source and `q[-k]` stay built and correct (round A's t_copy_sub_* and t_arrmember_copy_sub_* probes).
5. The gaps sub-step: sequencing over a `Sub` element (round A found it holds; re-check on this tree with two of its
   probes), and the cases for copy_relation, lb_chain and a form as a call argument and a returned value.
6. Round A's finding 1, fixed for the new forms only: a call's permission message no longer spells `*p + 2` for
   `set(p + 2)`; no existing program's message changed.
7. **Round A's two unrun probes, now:** audit-A7's `d_ret_dangling_caller.c` (`int *g(void) { int a[3] = {1, 2, 3};
   int *e = a + 3; return e - 1; } int f(void) { int *r = g(); return *r; }`) and `d_ret_dangling_subscript.c` (the
   same through `int *q = &a[1]; return q;`), both modes: each must fail (`lifetime` or `permission`) at the caller's
   `return *r;`. **If either verifies, that is blocking.**
8. The must-fail map: run `python3 scripts/run_tests.py -j 4 tests/memory/negative/ptr_arith_*` in the lane and
   read the PASS lines (round A inferred them from the FAIL list).

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind it. Then:
any wrong program that verifies (with the program); any internal error; any rejected form that is accepted; any
`internal` row a wrong program can reach; what you did not read. Mark each finding blocking, should-fix or note. Put
your probe files under build/audit-A2/ in the lane AND copy every probe source you write into the Mac scratchpad
directory you are given by your environment (or into your final message), so a lane loss cannot lose them; you
cannot write into the worktrees. Return the full report as your final message (the orchestrator saves it to
build/m4.5e2/auditor-report-A2.md).
