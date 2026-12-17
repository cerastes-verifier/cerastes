# Soundness re-read V2d: V2's last fix (the type search in a byte-range definition), scoped, 30 minutes

You are the soundness-auditor of cerastes M4.6 session 4. You read and probe; you never edit any repository file or the
vlibc clone, and you never call the advisor. **Write your full report to `build/m4.6/s4/auditor-v2d/report.md`**
(scratch only under `build/m4.6/s4/auditor-v2d/`), and hand back only the verdict line (PASS, or BLOCKING with the
count), the blocking list and the report's path. Machine share: 2 verifier runs; every Silicon run under `setsid` or
GNU `timeout`, and after any run `ps -u $(id -u) -o pid,pgid,args | grep -E "z3|silicon"`, killing leftovers by process
group (the owner's rule). Read `build/m4.6/s4/briefings/common.md` (rules 1, 3, 7-9 apply to you).

**Context.** Record 0075 item 15 (`internal/decisions/0075-chars-and-strings.md` ~425-466, "As designed") verifies
vlibc's own source files; in a byte-range definition's body a `void *` parameter is read only as the operand of one
conversion to a pointer to plain `char` or as a `return` operand, and every other mention, an unevaluated one included,
is `byte_range`. Audit V2 (`internal/pending/m4.6/s3/auditor-v2-report.md`) and re-read M2
(`internal/pending/m4.6/s3/auditor-m2-report.md`, S1, lines 84-100) found the **type** search not positive
identification. This session's fix: `build/m4.6/s4/edg-backend-v2c-report-2.md` and `-report-3.md`. The diff:
`git -C build/m4.6/s4/audit-v2d diff refs/tmp/m4.6-s3-final -- src/backend/encode.cpp internal/encoding.md` (the
functions `byte_param_in_type`, `byte_param_in_expr`'s `enk_constant` case, the new call at a local declaration). The
audit worktree `build/m4.6/s4/audit-v2d` is the snapshot `refs/tmp/m4.6-s4-v2d` with its **own build** (`build/cerastes`, sha256 prefix `4010ed48`,
same source as `build/m4.6/s4/frozen/v2d`), so its compiled-in fixture directory is
`build/m4.6/s4/audit-v2d/tests/vlibc/negative`: **you may write probe files there** (only there and under your
scratch directory) and run them with `--cerastes_verify_selftest=vlibc_source_fixture` (add `silicon_timeout` for a
no-Silicon probe, as `scripts/regen_vpr.py` does).

**Decide** (stop at the time box; say what you did not read):
1. Is `byte_param_in_type` now positive identification: every type kind answers "free" only when it can hold no
   expression and no other type, function types and arrays (element and bound) are walked, and everything else is
   "not shown free"? Does any **evaluated** read of a byte parameter (a value read, a store, an address, a conversion
   other than the one, a call argument) escape `byte_range` through a type or a declaration?
2. The new call site at a local declaration in a byte-range body: is every local declaration's type and initializer
   searched (C23: `typeof`, a VLA bound, a compound literal's type; a `static` local; a declaration in a `for`
   header)? Does it run after the earlier refusals only (no existing category reordered)?
3. The `enk_constant` tightening: a constant that records an expression it cannot fetch is "not shown free".
4. Do the six bodies of vlibc's `src/string.c` still verify through `tests/vlibc/string_src.c` (no false refusal)?
   (The test owner times it with Silicon; you need only the no-Silicon probe.)

**Blocking** is exactly: an evaluated read of a byte parameter that is accepted, or a wrong program that verifies.
Another **unevaluated** form that is accepted (nothing can be read through it) is a should-fix that becomes a listed
limit in the record, not a blocking item. The re-read does not reopen V2's other rules (Audit V2 read them) or the
macro channel (Commit M's audits).
