# il-analyst-V, report 1 (session 1, Step 0: T-A checker half). Read only; no build, no test, no run.
Full table: build/m4.5e3/s1/t-a-check.md (items 1 to 7 there).

## T-F self-test half: nothing outside §2's lists must change (conditional on substrings, table §7).

## Part K plan in my files (item 8)
Key: no change (arg, c) = slot class. Only the match strips member steps.
- K1 (vir.h + vir.cpp, ~25 lines): `bool bound_read(const Expr& deref, int bound_id, BoundRead& out)` with BoundRead{elem (ElemAddr or
  null), arg (ForallArg), path (member steps, outermost first)}, built on member_root(addr, &path) (V.cpp). Positive: Deref; after the
  MemberAddr chain either ElemAddr over a ForallArg of this id or (unindexed) that ForallArg; with a non-empty path the Deref's type is
  bool, integer, enumeration or pointer. `p[i].a[j]` does not match. Offered to il-analyst-L for fq_collect/fq_binder_class so checker's
  "first class" and lowering's class 0 cannot diverge (forall_first_class must follow fq_collect's order, C 8300).
  Proof: build -Werror, format, self-test unchanged.
- K2 (check.cpp, ~25 lines): forall_classes_in, forall_first_class, forall_widened_read use it (mentions_bound and forall_index_form
  stay). Proof: same; identity on every program without MemberAddr under a binder.
- K3 (check.cpp, ~20 lines): forall_shape takes the stripped address for the pointer-argument branch (read_not_indexed_by_bound, the
  `*p` message, the walk of elem->a / elem->b). forall_multi_class, forall_node: no edit but a comment. Proof: same; only 43:6000 loses
  two messages and keeps its expected one.
The path is carried by the helper and unused in check.cpp until Commit 2's 8-set backstop (collect set<path> per key there).

## Can the self-test reach a member read past the checker with the gates shut?
Only as an `ru` case (Reject::Where::Raw: check_program refuses, lower_program runs with skip_check, selftest.cpp 2248-2276), which
asserts one internal-error substring and writes no .vpr; `lc` cases must pass the checker. In check.cpp the slot class cannot be asserted
(rc asserts a message is present, not absent). Proposal (not written, self-test stays unchanged in Commit 1): a scratch probe under S/
(il-analyst-L's) that builds the two-leaf program with Kit, lowers with skip_check and prints ghost names - and it may not get that far in
Commit 1, since contract_read's class branch for a member is Commit 2 (not checked in lower.cpp).

## Could not confirm by reading
The encoder refuses before VIR (survey's word); the three messages of 43:6000; marked `p + 1` ending as `permission`; that no other
local-lambda self-test case pins a re-worded text; whether lowering survives a member read under skip_check.
