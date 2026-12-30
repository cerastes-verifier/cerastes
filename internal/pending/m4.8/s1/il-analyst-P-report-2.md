# il-analyst-P-2 report: Part P, final code (M4.8 session 1)

## Verdict
Done and frozen as p1. Record 0088 item 1 is in the tree as the prototype had it (the filed record changed no code); self-test 6230 lowering + 2014 rejection cases, 0 problems; the 17 changed and 14 new cases give their headers' lines under Silicon; the inverse tool gives all changed files back. Three points need your word (below).

## p1
- Snapshot 0f42624a9f0e11916e14d021b554198778313c37 (ref refs/tmp/m4.8-s1-p1): the whole tree, so it includes edg-backend-3's finished driver (Part N) as well. src/ unchanged since the snapshot.
- Binaries: S/frozen/p1/{cerastes,cerastes-fe,cerastes-vir-selftest} (SHA256SUMS), worktree S/p1-wt (keep: include/ compiled in). Log S/il-analyst-P-2-mkwt.log.
- S/frozen/p1/cerastes-vir-selftest: "6230 lowering cases written, 2014 rejection cases checked, 0 problems" (output S/t-p/stp1).
- Sanity (S/t-p/sanity/m.c, memrun): requires(p <= q) with two members reported (line 15), requires(!!(p <= q)), a check and a code ordering hold.

## Changed (uncommitted, not staged; selftest_cases125.inc is git add -N)
- src/vir/lower.cpp (ptr_order, ptr_order_statement, dispatch, one_complete_object, c_order, pre-pass), src/vir/lowered.h, lowered.cpp, src/viper/prelude.cpp, prelude.h, emit.cpp.
- src/viper/selftest.cpp: the include line AND two calls in the driver function (define_order_of_members_cases, define_order_of_members_rejections): the registration needs both.
- src/viper/selftest_cases125.inc: 14 lowering cases (po_*), 2 internal-error cases (po_rej_*).
- S/tools/unorder.py (--test: ok). S/tools/README not edited.
- clang-format applied to my files only (scripts/format.sh takes no file list and would format others' files).

## Evidence
- Self-test files against the base: S/tools/unorder.py NEW S/base/st: 6216 in both, 6199 identical, 17 restored, 0 failed, 14 new (list S/t-p/st-restored.list).
- Against the predecessor's regeneration of the ordering tests (prototype code, not p1): unorder.py S/t-p/pvpr S/base/vpr: 2874 programs, 2822 identical, 52 restored, 0 failed. The whole-tree proof with p1 is edg-backend's.
- Silicon: run_tests.py on the 14 new (S/t-p/po-run.log: 14 passed) and the 17 changed (S/t-p/po17-run.log: 17 passed). The other 6199 files are byte-identical to the base's and were not rerun.
- Covered by cases: siblings both directions; edge (also x+1 against z) undecided both ways; nested against outside, members of two array elements; nested siblings decided; two locals (annotation false, negation holds, code pointer-comparison); code row and branches; S under &&, ||, both arms of ?:, ToBool/BoolToInt, ReportAt, right of !a||, ensures, loop and do-while-0 invariant; C under !!, !, ==, condition of ?:; function-pointer conformance both ways; rank line present only where C's order is used; "not classified" (raw program: a pure body with an ordering); "two meanings" (one node in two clauses).

## Not done
- "Not classified" in a do-while-0 invariant: no case. Every clause and every statement child is walked by the pre-pass, so the backstop's once_invariant_ half is unreachable without a new LowerOptions hook (lower.h is not mine).
- A keeps clause (record 1c: condition C, kept statement today's): no case and no program. Every form I tried was refused before lowering (self comparison; pointer variable not an instance's argument; member of an element; pointer arithmetic: "a part of CERASTES_KEEPS that it does not take"; ordering against NULL). Probes S/t-p/keeps. The code classifies when=false, then=true (read, not exercised).
- No tests/ file written or run; lint_viper not run (rank is not yet in its closed list: lint-owner).

## For your word
1. S8 as worded in my briefing ("rank in no axiom and no contract line") cannot hold for Viper contract lines: a requires with C's order (e.g. requires(!!(p <= q))) emits "requires !(!(... rank(...)))" (S/t-p/stp1/po_contract_c_order.vpr). The lint must forbid rank in axioms (and prelude contracts, if that is what was meant), not in a method's requires/ensures/invariant. My text check forbids axioms only. Recommended: lint-owner's rule is "no axiom, no prelude function's contract".
2. The record's 1c keeps sentence may be vacuous, like the pure-body one; nothing to change in code. Recommended: leave it.
3. S/p-wt (predecessor's prototype worktree) is still registered; remove at session end (git worktree remove --force; its third_party entries are symlinks into W).

No counsel call. No process of mine is left.
