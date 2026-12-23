# auditor-a2 (M4.6 session 10): re-read of question 667's fixes after Audit A, 75 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict (PASS /
PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. **Machine share: 3 verifier runs** (the frozen binaries with
the regeneration hook `--cerastes_verify_selftest=silicon_timeout`, or `cerastes verify`; no `run_tests.py`). Time box:
75 minutes. This is a **re-read scoped to the fixes**, not a new full round: Audit A (`$S/auditor-report-a-1.md`, its
probes in `$S/audits/a/`) read the rule at snapshot `8c876f40` (build c3) and blocked on B1, B2, B3.

**What changed since c3** (the diff of `src/` against the snapshot: `$S/edg-backend-667b/c5-vs-snapA.diff`; the build:
`$S/frozen/c5/`; the audit worktree `$S/audit-a2` at snapshot `22eccedc` (`refs/tmp/m4.6-s10-snapB`), whose `build/` binaries are c5's):
- **B1:** rule (iii): every command-line macro's replacement list is a root of the formed-name pool, whether or not
  the program names the macro; a name formed only from command-line pieces is refused with no position.
- **B2:** c4's narrowing (`linux`/`unix` off the formed-name route) was withdrawn on your counterexamples; instead the
  formed-name route gained a **paste precondition**: a name is formable only when some replacement list feeding the
  pool holds `##`/`%:%:` (every `#define` of a verified file whether or not named, every command-line macro, every
  macro the pool's fixpoint reaches; where the reader's two readings disagree, a paste is counted). With a paste
  reachable, the pool still counts any concatenation (a listed limit). The record's argument: a new identifier arises
  only from a paste or the re-lexing of a paste's joined text (0074 item 18 (b)(ii)).
- **B3:** group H, 107 public names whose presence differs between cerastes's headers and gcc-16's (the owner's
  answer (a) to question 675), all formed-name targets; `static_assert`/`thread_local` left off with a reason.
- Also: `__STDC_UTF_16__`/`__STDC_UTF_32__` moved from A to B; 213 names (A 20, B 46, C 4, D 25, E 11, H 107).
- The record (decision 0011 item 4, the sub-item, `internal/decisions/0011-verify-driver.md`) and the page
  (`doc/modules/ROOT/pages/verifying.adoc` "Macros your build defines differently") as amended.

**Jobs, in order** (each answer [R] with the program and its outcome on c5, or [I]):
1. **First: a listed or tainted name formed while the paste gate is closed** (no `##`/`%:%:` in any replacement list
   the gate inspects), or a paste the gate does not see: a `##` the reader misses (splices, digraphs, a raw string, a
   macro defined by `#pragma push_macro`/`_Pragma` (refused elsewhere?), a predefined macro, a macro defined in a
   system header that the pool's fixpoint does not reach but that a program macro's expansion reaches inside a
   protected `#if`), a re-lex without a paste.
2. One probe c3 shares: a system macro's paste fed by a program macro's expansion in a protected `#if`, where the
   program writes no paste (`#define _POSIX_C_SOURCE X` with a system macro pasting it?): if no header has one, say
   so; it is then a stated residual.
3. Your counterexamples on c5: `n11`, `n08`, `c03`/`c05` (with their `-D`), report 6's `AP(defined, li, nux)` and
   `DEF(def, ined, li, nux)` (`$S/edg-backend-667-report-6.md`), and a pasted group H name (`CAT(DBL_, SNAN)` after
   `<float.h>`) in an `#if` and in a `defined`: each must be refused.
4. B3: is group H complete against the evidence (`$S/667/evidence/four.{c23,c++20}.ext.json`, presence at default
   flags) and are the record's corrected sentences (the standard's macros; the reserved tail) now true?
5. The differential on c5 (`$S/edg-backend-base-report-4.md` when it exists): read, do not redo.
Report: verdict, blocking items (program and outcome on c5), should-fix items, what you did not check.
