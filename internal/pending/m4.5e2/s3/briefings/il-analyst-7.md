[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box" below and in common.md: the box is down and your runs are local, at most 8 jobs.]

Your role is il-analyst, instance 7. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases43.inc). Never yours: src/backend, tests/, scripts/. You are
the only holder of your files.

You continue from build/m4.5e2/il-analyst-state.md; read it first, then build/m4.5e2/il-analyst-report-6.md.
The state: refs/tmp/e2-il53 is the last PROVED snapshot. refs/tmp/e2-il56 (C3 Step B1: a callee whose contract
holds a range atom at an offset) is a CANDIDATE: it compiles, the self-test writes its 19 new cases with 0
problems, but NO SILICON VERDICT OF ANY NEW CASE HAS BEEN SEEN (the box went down), and its nine mutations
failed only on text needles. Nothing is built on it until it is proved. Next free name: e2-il57.
Read record 0065 item 7 (the bullet "`*(p ± i)` and `cerastes_old(*(p ± i))` in a contract are the element read
p[±i] ... never read as a pointer read from an element", and the plan's section 5.1 trap 3: `p - i` must NOT be
ElemAddr(p, Neg i): Neg draws an overflow row and is wrong for an unsigned i), items 3, 8 and 9, and record
0060 item 5 (element reads in contracts and f__wf). The record's last commit is 3915a8a5.

TASK 1, PROVE B1 (no new code beyond what the verdicts force):
 - Run the 19 e2c3b1_* cases through Silicon locally (`run_tests.py --expect-passed 19` over a directory with
   exactly them, 8 jobs, under the local-run lock). Your predecessor GUESSED several expectations
   (return_guard_not_implied_fail's `permission` at the return; write_past_fail's two errors; the vacuous
   negative k): where a verdict differs from the expectation, decide whether the LOWERING is wrong (fix it) or
   the case's expectation was wrong (correct the case, and say why the new expectation is the right behaviour
   by the record). A positive that does not verify is a finding: report its error text.
 - Rerun each of the nine mutations of build/m4.5e2/il/c3-mutations.md (runner build/m4.5e2/il/b1_mut.py) so
   that the named case FAILS IN SILICON (a twin that should fail now verifies, or a positive stops verifying),
   not only by its text needle. A mutation that only the needle catches is flagged in the table ("needle only")
   with the reason; add a case that Silicon fails under it if one can be written.
 - (d) against the local e2-il53 output. Snapshot e2-il57 = B1 proved (or e2-il56 confirmed as it is: then say
   "e2-il56 is the proof" and do not make a new name).

TASK 2, THE ONE BUILD TASK: item 7's and item 3's element read through pointer arithmetic in a contract:
`*(p + i)`, `*(p - i)`, `*(i + p)` and `cerastes_old(...)` of each, in a requires and an ensures, p a pointer
parameter. It is the element read p[±i] on record 0060 item 5's path: framed by the atoms before it (a cell
atom on that element, a range, a range at an offset: the framing interval you just built), with the
permission row in f__wf ("the contract of f reads ... without owning it"), the ghost value keyed by place and
state, the refusals of that path (a marked read, a structure element under old). The element key carries the
FORM (Add, Sub, the operand as written): `p - i` is never keyed or lowered as a negated index, and two reads
`*(p + i)` and `p[i]` of one element must agree on the ghost value (one key, or an equality of the two ghost
values: say which and show the case). Lift for a requires and an ensures the check.cpp refusal of a read
through `p ± i` (check.cpp near 4228) and the lowering's arith_form_chain backstop in deref, and re-point the
text of the rule that calls `cerastes_old(*(p + 1))` "`old` of a pointer value formed by arithmetic" (check.cpp
near 4074): it must keep refusing `old` of a pointer VALUE and let the element read through. In a loop
invariant: say what path a read `*(p + i)` takes there today; build it only if it is the same path, otherwise
leave its refusal and say so.
Cases e2c3r_*: `requires(owns_range(p, n) && n > 2 && *(p + 1) == 0)`, the same with `*(p - i)` under a range
at an offset (`owns_range(p + 2, n)`, `*(p + 2 - ...)` is not a form: use a second pointer parameter or
`*(q - 1)` with a range that covers it), `ensures(*(p + 1) == cerastes_old(*(p + 1)) + 1)`, an unsigned i with
the Sub form (the value must be p[-i] as an element count, not a wrapped number); twins: the read outside the
range (ONE `permission` at the contract), a body that breaks the ensures, the Sub form reading below the range.
Mutations: the framing interval reading the index without its sign for the Sub form (a named case fails in
Silicon); the old-state key shared with the post-state.
Snapshot after Task 2 (e2-il58 or the next free name), five conditions RUN locally.

Hand back when both tasks are done, or at the last proved snapshot if your context passes about 35 minutes.
NOT yours in this instance: audit round C-a's fixes (the next instance), callers, loops, markers, pure framers,
the quantifier's offset argument. Report 7 (build/m4.5e2/il-analyst-report-7.md): Task 1's verdict table (case,
expected, seen, what you changed), the mutation table with "fails in Silicon / needle only", Task 2 as built
with its cases and the five conditions, every run listed as local (fallback) with its command, questions,
your token count. State file exact.
