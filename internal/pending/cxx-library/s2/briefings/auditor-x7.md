# Audit X7 (Opus): the last re-read of rule (6), of the fixes to Audit X6 alone
First S/briefings/auditor-w2-common.md (rules and limits). The finding list: S/auditor-report-x6.md; the order for the fixes: S/orch/x6-fix.md; the diff: S/edg-backend-H/x6-fix.diff, in the tree S/edg-backend-H/wt (read there); binary S/frozen/x8, before the fixes S/frozen/h1; the implementer's report S/edg-backend-H-report-1.md; the rule's text S/orch/0011-6-final.md.
**The standard for this read:** every wrong program that Audit X6 found is accepted on main today, so an open contrived form is no reason against the commit if the text says it is open; a form that main REFUSES and this tree accepts is, and so is ordinary code refused without a real difference between the compilers.
Questions, in this order:
1. Ordinary code: take 30 more everyday C and C++ macro idioms that X6 did not (container_of, ARRAY_SIZE, stringizing version macros, unit-test frameworks, enum/string X-tables, bit masks with UINT32_C, `offsetof` helpers, logging with __VA_ARGS__, min/max with typeof, feature checks) and list each that c2b accepts and x8 refuses, with whether gcc and clang (-O0, -O2) really differ there.
2. Does anything pass now that c2b refused? The older groups' "can be formed" route must be unchanged.
3. The formed names judged by what was formed (tokens of either reading, records): a formed name of I, F or O that changes the program and passes, beyond the stated one (consumed by another # or ##).
4. Findings 2 and 3: the auditor's programs refused? One step beyond each.
5. Is every sentence of S/orch/0011-6-final.md true of this build? Name each that is not.
At most 3 prover runs at a time (another session's full check runs here); hook runs are free. Scratch S/audit-x7-scratch/. Time box 35 minutes. Hand back at most 30 lines, outcome first; the hand-back is the only copy.
