# Fixes of Audit C (encoder: edg-backend-c, in `$W/src/backend`; the audit's report `$S/auditor-report-2.md`)

**F1.** Record 0076 item 8's fourth bullet, amended: a caller through a pointer to K1 gets the marked edges to every implementer of every K that K1's **signature** reaches (parameters and result, through pointees and members: the walk that a declared-only function's signature has), as K1's own trusted method is a function without a body whose signature mentions K. Program: `$S/audit-c/p/d17_cycle_ext_get_runner.c` (must be `function_pointer_recursion`); control: the same with `f` not calling through `run` verifies;
the atoms are carried already. No existing `fnptr_*` test may change (`regen_vpr.py --only`, `rejections.py`).
