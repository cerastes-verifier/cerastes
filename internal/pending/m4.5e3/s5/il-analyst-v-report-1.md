# il-analyst-v report 1 (M4.5e3 session 5, phase A). A1-CHECK READY
Full text: S/il-analyst-v/a1-check.md (85 lines). No edit of src/, scripts/, tests/; no build; no verifier (prover) run; no counsel call.
1. Acceptance in `forall_node`: the argument already goes through `expr` with no binder, so every node rule of the site applies; `marked_reads` and `ro_walk` see it
   too. New: old first; memory = `reads_heap || reads_cell`; refuse a pointer argument; refuse outside (ordinary function's requires/ensures, loop invariant, check);
   then a default-deny kind list and the read-only global (1971). `in_count_`, `str_count_root`, `apply` unchanged.
2. Backstop: one walk of the body for those arguments: not under an `ElemAddr` index at any depth, not under `Old`, unknown kind refused.
3. A guard `i < n` with a memory-reading `n` is NOT "a guard that reads memory" in either gate (both ask `reads_heap` of the body; `ForallArg` is none), and should not
   be: E reads nothing there. Nothing new to tell a user. Lowering's points (il-analyst-l): keep the count's value in `f__wf` a method parameter (lower.cpp 18006-18025
   drops an untagged row that holds a non-binder `hvq_` application; today's binder-free reads are parameters: probes/drop2.vpr, wf_scalar.vpr); a `check` needs the
   bound local (`reach_parts`, 18515).
4. Cases: 19 verify/twin pairs, F-4, 17 refusals and 2 only the checker stops, outcomes listed before code.
Choices for the orchestrator (no consumer, so refused; pins and M8 home needed; edg-backend does the same): `CERASTES_KEEPS`, and a function-pointer TYPE's contract.
Against edg-backend's gates.md: same order, sites, walks; two differences no user sees (§5).
To confirm (from gates.md §5): plan §2 "Stay, text only" names forall_reject_base_loaded.c, common.md does not.
