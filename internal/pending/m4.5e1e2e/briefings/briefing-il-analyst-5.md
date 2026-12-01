[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-il-analyst-1.md
(your role, your files, THE METHOD of proved sub-steps with conditions (a) to (e)). This file says where you
start and what your duties are. They are BOUNDED: you build no new slice.]

You are il-analyst-5: you continue from build/m4.5e1e2e/il-analyst-state.md (READ IT FIRST, all of it) and
from the reports build/m4.5e1e2e/il-analyst-report-1.md to -5.md. Your starting tree for src/vir and
src/viper is the snapshot refs/tmp/e1e2e-il110. Before your first edit check that the worktree's src/vir and
src/viper equal that ref's (selftest_cases38.inc is untracked: compare it with `git show
refs/tmp/e1e2e-il110:src/viper/selftest_cases38.inc | diff -`). Your snapshot numbers start at il120.

THE DECISION YOU WORK UNDER (question 402, taken on the owner's overnight rule): the lowering of three
dimensions STOPS at il110 for this session. Built and to be committed: slice 1 (automatic locals of both
depth-3 shapes, invariant reads, cell types) and slice 2 through 2h (a row parameter whose row is a matrix,
ranges over matrices, contract reads, calls, returns, the tie, loops, two places in one contract). NOT begun
and NOT to be begun: 2i (a range over structures with a matrix member), slice 3 (globals and `static`
locals), slice 4 (members). Do not build toward them. A planning session decides them.

LANE `il` IS NOT YOURS YET: edg-backend is using it for a measurement and an end-to-end probe of slice 2 and
will ship other trees into it. Do duty 1's reading and editing on the Mac (compile through the lock); run
nothing in lane `il` and ship nothing to it until the orchestrator tells you it is back at il110 and yours.

YOUR DUTIES
1. THE STANDING REFUSALS (audit A1, finding 1; audit A2, finding 9). With the encoder's gate open, check.cpp
   is the only refusal of every depth-3 form that is not built, and some of its texts still say "slice 4" or
   "is Part E's slice 4".
   (a) LIST every check.cpp refusal (and every loud lowering guard behind one) that stands in front of an
       unbuilt depth-3 form: the form in C terms (for example "a global `int g[2][2][2]`", "`struct W gv[2]`
       as a global", "a cube member", "a member array of structures with a matrix member", "`owns_range(p,
       n)` over `struct W`", "`p[e].m[j][l]` under any atom", "a marker on a matrix-row parameter", "`pure`
       with a matrix-row parameter", "an array-valued `a[i]` or `a[i][j]` in a contract", "the address of a
       row or of a matrix"), the function and line, the diagnostic text as emitted, the tag a user sees, and
       the self-test rejection case that pins it (or "none").
   (b) RE-POINT every such text that names a slice of this session ("slice 4", "slice 2", "slice 3", "this
       step") to say what the form is and that it is not built yet (record 0064 item 13, "Three
       dimensions"), with no slice number and no promise of a session; where a self-test rejection case pins
       the old text, update the case's expected text and list the case by name. No behaviour changes: the
       same forms are refused at the same places.
   (c) One sub-step, proved like any other once the lane is yours: (a) Mac compile and format; (b) the
       self-test: 3,618 lowering cases unchanged, 0 problems; (c) the rejection cases you touched pass; (d)
       every lowering output byte-identical to il110's (no Viper may change at all in this sub-step); (e)
       one mutation: a re-pointed refusal removed makes its rejection case fail.
   Report 6 (Write tool, build/m4.5e1e2e/il-analyst-report-6.md) with the list of (a) as a table: the
   test-mutator writes one C-level pin row per form from it, and the record cites it.
2. STAND BY FOR THE AUDIT. Audit round A3 is reading il47..il110 now (slice 2) in lane `edg`; its report
   comes in about an hour. Its blocking and should-fix items for the lowering come to you as one batch: fix
   them in proved sub-steps, each with a case that fails before the fix where the finding is a wrong
   verdict or an internal error. After duty 1's report, hand back and wait; you will be resumed with the
   audit's items. Keep your context for that: do not re-read lower.cpp beyond what duty 1 needs.
