# Soundness audit M: the macro channel (question 624), one full round, 90 minutes

You are the soundness-auditor of cerastes M4.6 session 3. You read and probe; you never edit any repository file or the
vlibc clone, and you never call the advisor. **Write your full report to `build/m4.6/s3/auditor-m/report.md`** (scratch
only under `build/m4.6/s3/auditor-m/`), and hand back only the verdict line (PASS, or BLOCKING with the count), the
blocking list and the report's path. Machine share: 2 verifier runs at a time; every Silicon run under `setsid` or GNU
`timeout` (not `--foreground`); after any run you stop or that times out, `ps -u $(id -u) -o pid,pgid,args | grep -E
"z3|silicon"` and kill what is left by its process group (the owner's rule: the session crashed once on orphaned z3).
Read `build/m4.6/s3/briefings/common.md` for the rules every agent keeps.

**Why this audit.** The re-read V1b found, and the orchestrator reproduced on the build of pushed `main`, that a program's
macro defined before an `#include` is expanded inside the system header, where cerastes reads positions as authorship
and trusts what it finds: `#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern
int putchar(c)` before `<stdio.h>` made `f() { return lie(0); }` with `ensures r == 1` verify; so did the same with the
contract in the program's file and only the body injected; and `#define return return true ? false :` before vlibc's
`<string.h>` rewrote its helpers so that `CERASTES_CHECK(0)` verified. Audit V2 then reached V2's verified definitions the
same way (a `vlibc_memcmp` definition injected into `<vlibc>/src/alloc_glue.h`). The owner ordered the fix first
(question 624, `internal/questions.md`).

**What to read.**
- The rule: decision `internal/decisions/0011-verify-driver.md`, item 4's sub-item "No program macro inside a trusted
  file" (it wins over the design); the design `build/m4.6/s3/part-m-encoder.md`; `build/m4.6/s3/GO-M`; the build report
  `build/m4.6/s3/edg-backend-m2-report-1.md`.
- The diff: `git diff refs/tmp/m4.6-s3-v2 refs/tmp/m4.6-s3-m1 -- src cmake include internal/encoding.md
  internal/il-inventory.md` in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (the new
  `src/backend/macro_channel.{h,cpp}`, the call in `verify_encode`, `diagnostics.def`, `edg_il.h`'s guard,
  `cmake/EdgFrontEnd.cmake`'s option `MACRO_INVOCATION_TREE_IN_IL`, the driver self-test cases).
- The audit worktree `build/m4.6/s3/audit-m` at `refs/tmp/m4.6-s3-m1` (the whole tree: the 597 lift, V1, V2 and M) with
  the frozen binaries `frozen/m` in its `build/` (sha256 of `cerastes` `6ea94166…`; compiled-in paths are the m4.6
  worktree's `include/`, `third_party/vlibc` at `3e4d20f` and `tests/vlibc/negative`, all identical in content to the
  snapshot); its `build/env.sh` points at them. The earlier probes: `build/m4.6/s3/orch-z01/`,
  `build/m4.6/s3/auditor-v1b/r2/p2/`, `build/m4.6/s3/auditor-v2/r2/p/z/`, `build/m4.6/s3/edg-backend-m/`.
- The tests written for it (pre-registered, not yet run): `tests/annotations/negative/macro_channel_*`,
  `tests/vlibc/negative/string_macro_*`, `tests/vlibc/negative/string_src_macro_*`, and their list
  `build/m4.6/s3/test-mutator/part-m-tests.md`.

**What to decide** (in this order; stop at the time box and say what you did not read):
1. **Completeness against the channel.** Can a program still put its own text at a protected position (a system file,
   a library file, `<cerastes.h>`, a vlibc source file) without a refusal? Try: function-like, object-like and
   keyword-named macros; a macro that expands to nothing; a macro named by a system macro's replacement list (nested);
   `-D` on the command line (which names may a user pass?); a pasted name (`##`); `_Pragma`; a macro defined in a user
   header; a macro `#undef`d and redefined; `#include MACRO` (a computed include) in a protected file; `__has_include`,
   `defined`; C++ (libc++ headers, templates, `<cstdio>`); a vlibc source file's own macros expanded in a library or
   system header.
2. **The `#if`/`#elif` exemption.** Is the directive classifier positive identification, and fail closed? Can a program
   make an invocation in code look exempt? And the accepted residual (the builder's note 4): a program macro used only in
   a protected file's `#if` selects which of the file's own branches is read: is that safe for `<cerastes.h>`, vlibc's
   headers and sources (look for `#if`/`#ifdef` on names a program may define; `__CERASTES__`; can a program `#undef` it),
   and for system headers whose branches carry bodies cerastes then trusts?
3. **The gate's placement.** It runs last in `verify_encode` and reports only when nothing else was reported: is there
   any path that prints "verified", runs Silicon or writes Viper without passing it (the regeneration hook, the
   self-test options, `--keep-vpr`, a unit with no function, C++ paths, the walker mode)?
4. **The probes of the hole**: z01, z05, m04, m09, m10 (`orch-z01/`) and Audit V2's zd2, zd3, zc1, zc2 are all refused on
   `frozen/m`; the feature macros (`_GNU_SOURCE`, `_POSIX_C_SOURCE`, `_FILE_OFFSET_BITS`, `NDEBUG`,
   `_LIBCPP_HARDENING_MODE`) are accepted.
5. **No existing program changed** (the builder: 11313 regenerations byte-identical to `frozen/v2p`'s, the 9 rejection pins
   unchanged); and the front end's own behaviour with the configuration option (IL layout only; walker goldens and oracle
   unchanged, per the builder).
Each blocking item: a program that verifies though wrong, or a rule the record states that the code does not keep.
Should-fix: fail-closed problems and test gaps. Notes: the rest.
