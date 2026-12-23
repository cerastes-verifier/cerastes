# auditor-a (M4.6 session 10): question 667's rule `config_macro_read`, one full round, 120 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict (PASS /
PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. **Machine share: 3 verifier runs** (`cerastes verify` of the
frozen binaries, the regeneration hook `--cerastes_verify_selftest=silicon_timeout` for no-Silicon probes, direct
Silicon under `timeout` in the foreground; no `run_tests.py`). Time box: 120 minutes.

**What to read.** The snapshot `8c876f40` (`refs/tmp/m4.6-s10-snapA`; the audit worktree `$S/audit-a`, detached at it, its `build/` binaries and `build/env.sh` are c3's; `git -C $S/audit-a diff 6e27aaf7`
shows the whole change): `src/backend/config_macros.{h,cpp}`, `pp_scan.{h,cpp}`, `annotation_checks.{h,cpp}`,
`macro_channel.{h,cpp}`, `diagnostics.def`, `encode.cpp`, `src/driver/selftest.cpp`; the new tests
`tests/**/config_read_*`, `config_own_*`, `config_names_*`, `config_define_*` and the two re-expected
`tests/memory/{,negative/}lit_has_paste_not_a_file_query*.c` (question 673); the pages
`doc/modules/ROOT/pages/verifying.adoc` "Macros your build defines differently" and its examples; the harness's new
`expect:` form for a rejection with no position (`scripts/run_tests.py`, `tests/README.md`, `scripts/test_run_tests.py`):
every verdict of the command-line tests rests on it. The list: 106 names (the design's 86 and 20 from the session's
evidence: `$S/il-analyst-667ev-report-2.md` §2.2-2.3), groups A 22, B 44, C 4, D 25, E 11; the diagnostic clauses of A
and B were widened for the additions (`src/backend/config_macros.cpp`). Its binaries: `$S/frozen/c3/`; the tip's: `$S/frozen/base/`. **The rule:** decision 0011 item 4, the sub-item "No configuration
macro read in a verified file" (`internal/decisions/0011-verify-driver.md`): judge the code against it, and the record
against the truth. Background: the design `internal/pending/m4.6/s9/667/design-667.md`; record 0074 item 18 (the
`__COUNTER__` channel whose machinery this reuses: tainted names, the pool of formable names); the implementer's plan
and reports `$S/edg-backend-667/plan.md`, `$S/edg-backend-667-report-*.md`; the evidence `$S/667/evidence/` and
`$S/il-analyst-667ev-report-2.md`; the differential `$S/edg-backend-base-report-2.md`.

**The question is soundness: can a program whose own text reads a configuration macro (one on the list) be
verified?** The rule refuses; its only accepting paths are what it exempts. Each answer [R] (file:line or a probe's
output) or [I].
1. **The operand exemption first** (`#define`/`#undef` of a listed name is not a read): it is the text scan's only
   accepting path. `%:define` (digraph), `#  define`, `#define` after a comment `/**/`, a directive inside a macro's
   arguments, `#undef A B`, an operand followed by a read on the same logical line and across a line splice
   (`#define X __ED\` newline `G__` is the operand; `#define X Y __EDG__` the read), `#define __EDG__(x)` and a use,
   a `#define` in a skipped group then a read, an `#undef` operand that is a tainted name.
2. **Direct reads the scan might miss:** splices, trigraphs (C23 has none; C++20 none), UCNs (`\u005f_EDG__`), a
   name in `#pragma`, `#line`, `#error`, `#include` operands (`#include MACRO` where MACRO names one), attributes
   (`[[gnu::...]]`), `__VA_OPT__`, a raw string, a name in a header reached only by `-include`-like routes (none in
   item 2's allow-list: check).
3. **Route (a), reached names:** the taint closure over every definition of every macro of any origin outside the
   verified files (a system header's, a predefinition, the command line); a definition later `#undef`ed; a macro
   defined differently in two system headers; a predefined macro whose body names a listed one; `#ifdef` of a tainted
   name; a tainted name formed by pasting; a tainted name read in a skipped group.
4. **Route (b), formed names:** the second pool's targets (listed and tainted names), pastes through three levels, a
   name formed from a system macro's pieces and the program's, a paste that forms a tainted name.
4b. **The command line:** a `-D` macro whose replacement list names a listed or a tainted name is refused with no
   position, used or not. Probe the shape this exists for: a non-reserved command-line macro that a system header
   reads in its own `#if` line (`NDEBUG` is read by `<assert.h>`; find others), with a body naming a listed name
   (`-DNDEBUG=__EDG__`) and a tainted one (`-DX=FLT_EVAL_METHOD`); and item 2's refusals of reserved `-D` names.
5. **Route (c), expansion records:** the root in a verified file (library files and vlibc sources included, not only
   the main file); `-DX=...` roots; a root with no position; a record of a listed macro whose root is in a system file
   but whose expansion was steered by a program macro (item 4's channel refuses that already: say whether a gap is
   left between the two rules).
6. **The list:** against the evidence (`$S/667/evidence/`), is any name that the two builds define differently, that a
   program could read to change its meaning, missing from groups A to E and not named in the record's residuals?
7. **The gate:** the check runs in verify mode only, last, and only when nothing else was reported: can a program
   reach Viper emission without the scan having run (an early return, a refused-then-accepted path, `--keep-vpr`, the
   regeneration hook)? Is an internal inconsistency in the records exit 3?
8. **Regressions** are the differential's (`$S/edg-backend-base-report-2.md`: every existing `.vpr` identical,
   rejections changed only for the two re-expected tests): read it, do not redo it.
9. Anything in the record's new text or the page's that is not true of the code.
Report: verdict, blocking items (each with its program and its outcome on `c3`), should-fix items, what you did not
check.

