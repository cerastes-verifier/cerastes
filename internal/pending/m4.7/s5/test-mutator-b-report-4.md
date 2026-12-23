# test-mutator-b, M4.7 session 5, report 4 (Audit R's S2 to S4; two more 749 pins)

W = the worktree; S = W/build/m4.7/s5; B = S/test-mutator-b. [R] = run or read this session.

## Outcome
- **35 files installed in W/tests/memory{,/negative}/** (10 verified, 15 error, 10 rejected; list B/s4/list-all.txt, generator B/s4/gen.py). `--check-headers` on W: 12,540 of 12,540 ok [R].
- **33 of them run on p1: 100 passed, 0 failed** (mode and native-ok runs) [R: B/s4/run2.log]. The S2 pair (fnptr_tab_struct_array_init, negative/..._hole) is **not run**: predictions for edg-backend-d's fix (verified; `null-dereference`).
- **749:** S/q749-final has two more pins (33 files now): reject_drop_const_return_member (`return &ps->cb;`) and reject_drop_const_return_deep (`unop **f(unop *const *pp)`); with the existing return pin 3 passed on q1 [R: B/q749b.log]. `unop **f(unop *const *pp)` IS the "`K **const *` as `K ***`" form (unop is the pointer K *); the one already there, `unop *f(unop const *t)`, is the level below.

## What differs from the audit's probes
| point | what I wrote | why |
|---|---|---|
| S3 e18 | does not verify as given | `ref_to_uninit` promises nothing on return: the caller's `t[1](1)` gives `null-dereference` and `uninitialized` [R: S/audit-r/out/e18.p1.sil and my first run]. So e21 alone did not discriminate (it fails with both written too) |
| S3 pairs | ref: positive reads nothing back, twin reads (`uninitialized`); NEW `must_init` pair (verified; `postcondition` when one element is unwritten: a table accepts `must_init` too) | the rule as record 0042 has it |
| S3 e17/e19/e22/e23 | as the audit has them, each with a twin | |
| S4 recursion | the rejection's line is the **conversion** (`return f;`, `o.f[0] = handler;`, `gt[0] = f;`), not the call | as the installed grant pins |
| S4 declared-only, global | the positive is "the table holds `inc`, the caller of `run` is not converted" (fnptr_tab_grant_global_not_held) | a converted function cannot require a permission (`function-type:permission`), so "the contract names another global" is not a program that verifies |
| S4 escape | one positive for s1 to s3 (a table of nulls); w6 as a pair; the compound literal is c-only | |
| C++ tables | verified; `null-dereference` on the null element; `*(table + 1)` refused | |

## For your information
- Nothing verified that should not have; no tool defect seen.

## (4) The mutation lane: NOT started
A hand-back ends my run. Send me a message and I start `scripts/viper_mutate.py` on the new must-fail tests (p1, own --vpr-dir, 4 jobs, MEM_ONE=34G memrun) and report 5.

No process of mine left.
