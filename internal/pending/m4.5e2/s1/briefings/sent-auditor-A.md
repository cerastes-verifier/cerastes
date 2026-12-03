You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

The snapshot is refs/tmp/e2-a01 (commit 5c93cc21) in the worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-audit (detached) and in the box lane
~/cerastes-e1e2/audit (built from the same commit; drive it with
`cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1 && . build/m4.5e2/box.env &&
scripts/box_lane.sh run audit sh -c '<command>'` (the box.env and box_lane.sh live in the session worktree m4.5e2-s1, which
you may read but never write; the lane's job count is 4: the box rule of the plan's section 4 binds you too: never
pass a larger -j or CERASTES_JOBS, one run at a time; stop a probe that passes ten minutes and report it as a
timeout). In the lane, `build/cerastes verify <file> --keep-vpr` runs one program; `build/cerastes-vir-selftest
<outdir>` writes the VIR self-test's cases.

It is Part A of M4.5e2 (pointer arithmetic in code: `p + i`, `i + p`, `p - i`, `*(p ± i)`, `p - q`, `<`, `<=`, `>`,
`>=` on pointers), composed from the lowering snapshot refs/tmp/e2-il07 (src/vir, src/viper) and the encoder half
refs/tmp/e2-edg04 (src/backend/encode.cpp) with the Part A gate `kPointerArithmetic` set to true (Part B's
`kPointerUpdates` stays false: `p++` and `p += i` are not built yet). Its diff against b1344a78 (Commit 1 of the
session, the branch tip) is the round's subject:
- src/backend/encode.cpp +543 -95 (the encoder half: the split of subscript_address into element_base and
  element_index, the gate predicate, the pointee test, pointer_offset, pointer_difference, pointer_ordering,
  operation()'s cases, the null-test detectors, returned_local_address, same_pure_expr, the quantifier's and the pure
  application's argument guards, the struct copy's stable() and spell_range_arguments);
- src/vir/lower.cpp +152 -10, src/vir/check.cpp +113, src/vir/vir.cpp +96 -19, src/vir/vir.h +27 -2 (ElemForm
  Subscript/Add/Sub on ElemAddr, the PtrDiff node, their Builders, the checker's type rules, elem_addr with the form,
  binary()'s ordering and PtrDiff rows, the traps made loud);
- src/viper/selftest_cases40.inc +914, selftest.cpp +2 (the cases e2a_*);
- 45 new test files under tests/memory/ (ptr_arith_*, ptr_step_*: Part B's are not reachable yet), written ahead and
  being corrected after the end-to-end probe (build/m4.5e2/edg-backend-report-6.md has the probe's outcomes).
Two later deltas will reach you as a short read after this round, not now: the lowering's "gaps" sub-step
(il-analyst-3, on e2-il07: Sequencer behaviour for a `Sub` element, cases for copy_relation, lb_chain and a form as
a call argument and a returned value) and the encoder's widening to address constants plus row-pointer rejections
(e2-edg05; record 0065 item 2, question 474).

Read first: .claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md sections 5.1 (the facts and the traps) and 7,
and the audit list of Part A in section 8; record 0065 items 1 to 5 and 26 (internal/decisions/
0065-pointer-arithmetic-and-heap-arrays.md, FILED, the rule text; questions 468 to 476 are settled there) and the
records it amends for them: 0028 items 2, 3, 11, 12, 16; 0059 items 4, 9, 10; 0037 items 7, 12; 0039 item 3; the
agents' reports build/m4.5e2/il-analyst-2-report-2.md (section 3 is the table of every ElemAddr consumer in
src/vir and src/viper), build/m4.5e2/edg-backend-report-4.md (the encoder's gate table), build/m4.5e2/
edg-backend-report-3.md (folded forms), build/m4.5e2/edg-backend-report-6.md (the end-to-end probe),
build/m4.5e2/lint-owner-report-2.md (the lint's admissions on Part A's text). There are no earlier audit reports
in this session.

This round, A: (from the plan's section 8) the rows against record 0028 items 2 and 3 position by position; the
`Sub` offset for an unsigned and a negative operand (exact subtraction, never a negation); `a + i` over a named
array, a member array and a row; that nothing new is accepted in an annotation (contract, loop invariant, measure,
check) or in a `pure` body or a quantifier's function; trap 1; the texts in source terms; the C++ branch (both modes
require `p != null`; C++'s `null + 0` is reported, question 468); that `==`'s and `!=`'s rows are untouched; that
`p + i` on a structure pointer reaches no internal error but question 343's (a listed limit until Part X).
And (the advisor's additions): (1) the struct copy's stable() that dropped the form (`struct S t = *(p - 1);` would
have read p[+1]), fixed in the encoder: is every other place that rebuilds or compares an ElemAddr (encoder and
lowering) form-aware, and is il-analyst-2's consumer table complete?; (2) the deref backstop (arith_form_chain at the
top of deref) that il-analyst-2's mutation showed is load-bearing (without it the Raw lowering reads a Sub element
silently): what else relies on it, and can any path reach a Sub/Add element without passing it?; (3) the gates that
are the ONLY stop once A2/A3 accept the nodes: the encoder predicate in annotations and pure bodies, and the flag for
a quantifier's or a pure application's pointer argument whose callee does not read through it (C 2845/2863-2875 only
fire when the body reads through the argument); (4) the pointee test: C23's front end lets `void *` and
function-pointer arithmetic through with warning #1143-D only, so every new case must refuse them (and check.cpp's
backstop): can any form (a cast, a typedef, a qualifier, an ordering, a difference) reach the lowering with such a
pointee?; (5) sequencing over a `Sub` element: the consumer audit says a `Sub` element gets no Sequencer key; is
`*(p - 1)` beside an unsequenced write of the same element (`*(q - 1) + (a[0] = 5)` with `q == a + 1`) still
reported `unsequenced`, or does a wrong program verify? (il-analyst-3 is checking the same in parallel; your
independent read is wanted); (6) the folded forms (record item 2): no fold verifies today, and Part A keeps them
rejected: confirm.

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind it. Then:
any wrong program that verifies (with the program); any internal error; any rejected form that is accepted; any
trusted text that is unsatisfiable, states a pair twice or states a fact not true of C; any `internal` row a wrong
program can reach; what you did not read. Mark each finding blocking, should-fix or note. Put your probe files under
build/audit-A/ in the lane and name them in the report; you cannot write into the worktrees.
