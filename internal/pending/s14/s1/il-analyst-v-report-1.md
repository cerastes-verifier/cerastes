# il-analyst-V, report 1: Step 1 (interface notes)

**Outcome:** `build/s14/s1/interface-notes.md` is written (2026-12-24 23:53 UTC). Nothing under `src/` edited, nothing built, no verifier
run, no probe, no counsel call, no process left running. The working tree's changes are Commit Q's (not mine).

**What it fixes** [I, design; not compiled]: `vir::KeptReject` / `KeptWalk` / `kept_walk(f, loop, why)` / `kept_walks(f)`;
`Stmt::Kind::GiveBack` with `Stmt::walk`, `Stmt::kept_actions` (marks on Break, Continue, Return), `place_give_backs(Program&)` called by
`verify_encode` before `check_program`; `low::` `Wand`, `PermOfWand`, `ForPermWand`, `Package`, `Apply`, `more_checks`, `PW_` names; ghost
names `w_h_<n>` / `w_p_<n>` / `w_c_<n>`; the walker table; the traps.

**Decisions needed**
1. Assign `src/vir/lowered.cpp` (no owner; it holds the `low::` builders and `is_predicate_name`, lowered.cpp:233 [R]). Proposed: me.
2. `-Wall -Werror` (CMakeLists.txt:29 [R]): the new `Stmt::Kind` breaks `lower.cpp`'s ten exhaustive switches until il-analyst-L adds the
   cases. Protocol: I tell him when the `vir.h` edit lands; he adds them in the same step.
3. A node on a mutual cycle that also has a self-link: item 1 admits `a = a->next`, §1 "Not built" excludes walking nodes of a mutual
   cycle. My default: `kept_walk` refuses (`KeptReject::mutual`; fails closed).

**Differences from the plan's wording, not from the rule's behaviour** [I]
- The step is no VIR statement: `loop()` writes it at the back edge from `KeptWalk`, and jumps carry `kept_actions`. A `return`'s give-back
  is a mark too, because it stands between the value and the rows (item 7).
- There is no VIR dump in the tree [R: no printer in src/vir], so nothing has to show the new statement there.
- Item 7's place text is read as: a `break`/`continue` needs `G` only if its target construct contains the place (the bullet's heading,
  "a jump that passes the place").

**For Commit 2 (edg-backend):** `loop_dereferences_list_node` runs before `b_.loop` builds the statement (encode.cpp, the `stmk_for` arm) [R],
so Part C must build the loop first; the unfolds of a condition or step have no VIR slot today: I will add one then (not in these notes).
