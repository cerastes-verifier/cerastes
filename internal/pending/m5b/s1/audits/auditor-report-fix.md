# Scoped read of the fix-ups `c915b633c1` and `7ca74c058a` (07:05Z to 07:14Z)

Saved by the orchestrator from the auditor's hand-back (it wrote no file); condensed, the verdicts and issues complete.

**Verdict: both commits hold; no blocking issue.** Neither changes compiled code; the named cause explains the five removed recordings; the two new `FAIL` lines are true and come
from the old generator defect.
- **Ask 1, yes.** `cb9b7b6ac5` touches no compiled input but `cmake/macro-conf/default/cpfe-cp.cmakedef` (ALL_TEMPLATE_INFO_IN_IL=1, PARENS_IN_IL=1). `--dump_configuration` of cpfe-cp, base
  against merge: these two and the derived GENERATE_MICROSOFT_IF_EXISTS_ENTRIES. All nine cases on three builds: base fails 1, 2, 4, 6, 8 with the removed recordings' errors; merge and tip
  pass all nine with no output. A missing `_cp` recording falls back to `default`. Not reproduced: the bisection (build gone), the box runs.
- **Ask 2, true, and nothing of the front end is hidden** under edgy's default comparison: the front end accepts case 4 of both tests with no output; one generated line is broken (`[[using edg:void uu();`),
  replaced by hand the rest compiles. The defect: cp_gen_be.c 7809, ae98d79a22; the functions are byte-identical at c7c4769bca and the tip.
- **Ask 3, yes:** identical token sequences and comment words; ext_intf.rst: the same 45,789 words.
**Issues.** (1) should fix or decide: `edg_variants_cp` (one of upstream's new configurations) inherits from `edg_x86_64_cp` and keeps the old macros, so the five cases probably still fail there without a
recording [inferred, not run]; settle by one run of `changes/GH-generic-lambda-substitution` there; if so restore the five files as `edg_variants_cp.{1,2,4,6,8}.1.txt` with five FAIL lines in its `changes.log`.
(2) note: merge-resolutions.md 72 was misleading (cerastes does set ALL_TEMPLATE_INFO_IN_IL=1 itself; it does not read that file). (3) note: the two FAIL lines are first recordings of new tests; session 2's fix
removes both lines and all four `edg_x86_64_cp.4.*` files. (4) note: until then the 15 declarations after the open group are not compiled by the second pass in `_cp`; `edgy --replay regress` would not show a new
first-pass error of these two cases in `_cp`. (5) note for the fix's test: a registered attribute last in a mixed group; a `using` prefix with only registered attributes on a first declaration and on a redeclaration
(the generator writes two different forms). (6) note: `7ca74c058a` holds two unrelated changes (recordings, line wraps).
