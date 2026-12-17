# Soundness re-read M2: Audit M's fix round, V2's S1, and the V2-free form of the macro channel, scoped, 40 minutes

You are the soundness-auditor of cerastes M4.6 session 3. You read and probe; you never edit any repository file or the
vlibc clone, and you never call the advisor. **Write your full report to `build/m4.6/s3/auditor-m2/report.md`** (scratch only
under `build/m4.6/s3/auditor-m2/`), and hand back only the verdict line (PASS, or BLOCKING with the count), the blocking list
and the report's path. Machine share: 2 verifier runs; every Silicon run under `setsid` or GNU `timeout` (not
`--foreground`), and after any run `ps -u $(id -u) -o pid,pgid,args | grep -E "z3|silicon"`, killing leftovers by process
group (the owner's rule). Read `build/m4.6/s3/briefings/common.md`.

**Context.** Audit M (`build/m4.6/s3/auditor-m/report.md`; you may reuse its probes in `p/` and `cls/`) found the `#if`/`#elif`
exemption's classifier blind to comments and raw strings (B1) and six should-fix items. The fix round:
`build/m4.6/s3/edg-backend-m3-report-1.md`; the diff `git diff refs/tmp/m4.6-s3-m1 refs/tmp/m4.6-s3-m2 -- src` in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`; the rule as now written: decision
`internal/decisions/0011-verify-driver.md` item 4's sub-item "No program macro inside a trusted file" (updated for this round:
comment/literal state, every ambiguous reading taken, the vlibc own-use exemption, the nearest-ancestor rule for names with no
position, unexpected records an internal error, wider than C's undefined cases). The audit worktree `build/m4.6/s3/audit-m` is
now at `refs/tmp/m4.6-s3-m2` with `frozen/m2`'s binaries (sha256 `21fd5e80…`) in its `build/`.

**Decide** (stop at the time box; say what you did not read):
1. **B1 closed:** the classifier (`src/backend/macro_channel.cpp`) keeps block-comment, line-comment, string, character and
   C++ raw-string state from the file's top; the audit's two shapes and their `#elif` forms are not exempt; the "every reading"
   rule is fail closed (a line is exempt only if all readings agree). Can a line still be read as a directive that the front
   end reads as code, or the reverse in the unsound direction?
2. **Should-fix 3:** the nearest-ancestor rule for a record with no position (`start.seq == 0`): a program macro that a
   predefined or `-D` macro's text names and a protected file then expands is still refused (`#define unsigned signed`
   before `<stddef.h>`); a name used only in the program's text is accepted (`d02`, `d03`). Can the ancestor walk be led to
   the program's text when the expansion really is in a protected file?
3. **Should-fix 4:** the unexpected records are internal errors.
4. **V2's S1** (a separate hunk of `encode.cpp`, `byte_param_in_type/_expr/_unevaluated`, call sites near :14220 and :18029):
   a `void *` parameter of a `vlibc_` definition inside `sizeof`, `alignof`, `typeof` (and C++'s `decltype` if reachable) is
   `byte_range`; the four pins `tests/vlibc/negative/string_src_memset_{sizeof_parameter,sizeof_dereference,sizeof_conversion,alignof_typeof}.c`.
   Is it positive identification (only the two accepted uses remain)?
5. **The V2-free form that Commit M will carry:** `build/m4.6/s3/m-only/macro_channel.cpp` (the marked V2 block's two
   functions return `false`; diff it against `src/backend/macro_channel.cpp`). In a tree without V2 (no vlibc source files
   exist as a class), is that form sound and complete for item 4's rule?
Each blocking item: a program that verifies though wrong, or a rule the record states that the code does not keep.
