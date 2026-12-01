TASK 3 for edg-backend: the rulings on your report 2's questions, built with the gate still closed.

Your report 2 is accepted: the three things you built (shape (ii) under the gate, values of depth 3 closed,
the element copy rejected) stand, with these changes. Record 0064 item 13's bullet "Three dimensions" was
amended after your report (questions 396 to 398, settled with the advisor): re-read its paragraphs "Not built
at this depth: whole structure values" and "A range atom under a guard" before you edit.

1. QUESTION 396 (your Q1; fail closed). The record now states ONE predicate instead of a list of forms: a
   structure is never read or written as a whole when a leaf path through it, counted from the root object
   of its place, has three index steps. That covers a value whose own type has such a path, and a
   structure with a matrix member standing in a place reached through an index step: an element `v[i]` or
   `p[i]` of an array of `struct W`, in EVERY whole-value position: `v[i] = v[j]`, `t = v[i]`, `v[i] = t`,
   `struct W t = v[i];`, `f(v[i])`, `return p[0];`, an arm of `?:`, an operand of a comma, a member-array
   element `z->v[0]`. So your broad reading of the copy is confirmed, AND the by-value argument and result
   from an element, which the encoder accepts today, are rejected too (`unsupported_type`, the message
   naming record 0064 item 13). Implement it as one predicate on the place and the type, called from every
   whole-value position, not as one test per form. Item 12's depth-2 types are unchanged where no index
   step stands above them (`w = u;` of two `struct W` locals still verifies).
   MEASURE AND REPORT, with the throwaway gate-open build in lane `edg`: for each whole-value position
   above, BEFORE your rejection (i.e. on your report 2's tree) what VIR the encoder writes: a struct-valued
   node (Load/Store/StoreE/aggregate/argument) that check.cpp can refuse, or cell-by-cell statements that
   check.cpp cannot see. The record needs that table: where the encoder's rejection is the only one, and
   where check.cpp stands behind it.
2. QUESTION 397 (your Q2; fail closed). Extend question 384's predicate to a range atom under a guard
   (`z == 0 || owns_range(p, n)`, an arm of `?:`) whose range is over structures with a matrix member or
   over rows that are matrices (`int a[][2][3]`): `unsupported_annotation`, M4.5e2, the message of 384's
   family. A no-op below depth 3: show by `rejections.py --base` and vprdiff that nothing differs with the
   gate closed. Guarded ranges over rows and over structures at two dimensions stay accepted.
3. ONE MORE PROBE (gate open): question 381's own form at depth 3: `cerastes_old` of a cell of a GLOBAL
   ARRAY of `struct W` (`cerastes_old(gv[e].m[e2][e3])`), and of a global array of structures with a scalar
   array member for comparison (`cerastes_old(g[e].a[e2])`, rejected today). Your report 2 probed only the
   global-structure member. If the depth-3 form is accepted by the encoder, reject it by 381's rule.
4. Your Q3 went to the il-analyst (check.cpp's refusals for question 377 and the contract-position
   `p[e].x` must still fire at depth 3). Q4 is settled: two message families, the declaration's "the third
   bound of" and the access row's "the third index", both fine. Q5 (a test header's wrong sentence) is the
   test-mutator's, later.
Proof as before, gate CLOSED in the tree you leave: your build; `rejections.py --base` against
build/m4.5e1e2e/s0/rejected-base.txt identical; regen and vprdiff against the baseline: 0 differences;
format.sh --check. Snapshot refs/tmp/e1e2e-edg3 (src/backend only: the worktree holds others' uncommitted
work). Report 3 with the Write tool: what you built, the table of item 1, the probes, the proof, what did
not run. Then wait for the interim joined proof.
