# il-analyst-L report 1: T-A for the lowering (M4.5e3 session 1, Step 0)

Table: build/m4.5e3/s1/t-a-lower.md (sections 1 to 10). State: il-analyst-l-state.md. Base 104d615009.
Read only: no edit under src/, no build, no verifier run, no counsel call. Every point is by reading.
No soundness finding.

Results
1. §1's lower.cpp functions: today's lines in section 1; the survey's description holds. S15 changed only contract_read (ro_read and ro
   disjuncts, none reaches a class read) and wf_method above the hvq block, plus inv_elem/inv_deref/held groups. No change to the key code.
2. No reader or writer of the key outside §1 and the surveys (section 2). lower()'s Bound/ForallArg cases (18947-18960) read Fq, not the key.
3. Item 5's key can be the only source: HvqKey{root, rpath, lpath, post}; `hvq_M__ROOT{_r<k>}{_m<k>}_(pre|post)`; empty paths over a
   formal are today's name; std::tie order keeps today's order. Injective within a method (section 3).
4. Root: 17201 -> a Formal node or internal_error. No non-formal root found that reaches it today.
5. Trap 9: internal error in fq_loop_read's cls<0 arm (16598) on an address spine holding ElemAddr(ForallArg, bound). Trap 12: cannot fire
   today; harden 17024/17095 with `fq_cls >= 0 ||`.
6. Place kinds: section 6. No parent_of needed with the slot test. S15's read-only disjuncts match no class read.
7. F2: parameter p->a, local s.a, global gs.a framed; heap structure's array in a loop not; pointer variable q->a only into those places.
8. A pointer leaf passes as a pointer element does (fact (a) wf_expr; no value rule at a call).
9. Product over leaves of terms_of(j); one empty leaf gives today's text (chain_ref of an empty path is the identity).
10. Part K here: K1 key (~80), K2 root (~12), K3 traps (~22), K4 per-leaf class with consumers refusing a non-empty path (~60): ~175 lines.

For the orchestrator
A. Rule text, item 5 (c) / 1956: today's fact (c) compares the cell field only (40567-40573), so `long*` with `long long*` gets it. "One
   pointer type" for empty leaf paths narrows today's text (V-0 risk). I would apply the type test to non-empty leaf paths only and record it.
B. gs.a's single read is framed in contract, loop and check, so §2's "unless T-A finds its single read framed" is met; item 6 names only
   roots from a bare parameter in contracts. Which is meant for F2 (session 4; not blocking now).
C. Later parts: ArrayPlace/RangePlace keep the leaf type, not the structure; item 4's static type test needs a new field (sessions 3).
