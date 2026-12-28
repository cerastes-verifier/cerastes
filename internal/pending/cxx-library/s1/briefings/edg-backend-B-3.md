# edg-backend-B, briefing 3 (a third, fresh instance): Audit P's findings F1, F2, F3, F5, N1

Read: S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/auditor-report-p.md whole (its programs: S/audit-p/src, scripts v.sh and b.sh beside it); record 0083 item 4 in
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/; questions 2144 to 2146 in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md; S/edg-backend-B-report-2.md (your predecessor's: state, tools, attacks). The owner has
been asked; **until I send the word, build in scratch copies only** (vlibc: a copy of /home/matt/Documents/cerastes/vlibc-cstdlib; src: a copy of W).
**You own:** the vlibc worktree /home/matt/Documents/cerastes/vlibc-cstdlib; scripts/vlibc_contracts.py, test_vlibc_contracts.py, check_vlibc_headers.sh; and for F2 one
function of src/backend/encode.cpp (check_reserved_library, near lines 43740 to 44000) with what calls it. src/driver is another item's (uncommitted, under audit): do not touch it.
**Build**
1. **F1 (2144).** In C++ every function that stdlib.h and string.h declare again keeps the exception specification of the platform's own declaration:
   `noexcept(noexcept(<a call of it>))`, through one helper macro defined and undefined inside the header (vlibc_contracts.py admits its lines by exact text; in C it is empty).
   All 17 functions; the vlibc_ twins as their definitions need. Check that the front end, g++ 15/16 and clang 21 agree on the type after every order: platform first,
   `<vlibc/stdlib.h>` written out, a program's own earlier declaration, extern "C++" around it (libc++ 18 and 20's <math.h>), the macOS SDK (no noexcept there: by reading).
   cerastes must take the declaration: 0084 C6 and record 0020 refuse some `noexcept` operands in verified code, and a vlibc header is a verified file. #541 in
   check_vlibc_headers.sh (suppressed for exactly this mismatch) should then be unnecessary: take the suppression out if so.
2. **F3 (2146).** The contracts say nullptr; no `__need_NULL`; tests/vlibc/trusted_contracts.txt follows by its own tool (its diff: six lines, nothing else).
3. **N1.** The macOS guards count only on macOS (`defined(__APPLE__)`).
4. **F2 (2145).** A program file that declares one of vlibc's own names (the generated list; any kind of entity: function of any type and linkage, variable, type,
   enumerator, template, in any namespace that an unqualified call could find; a parameter, a local and a member may stay if they cannot be confused: say why) is refused with
   annotation_reserved_library. vlibc's own sources and headers stay as they are. A self-test or tests are test-mutator's: list them.
5. **F5.** Each script refuses a shim header it has no entry for (vlibc_contracts.py here; shim_fingerprint.py is test-mutator's: tell him in the report).
**Prove:** every program of S/audit-p/src with verdicts against the binaries (ty9, ty10, ty10s, ty10v, f2_*, pop_null*, vc_cerastes_h stays 2127's, nt is stated); your predecessor's
attacks and proofs again (his report's list: vlibc's build and ctest three times, the scripts, the no-prover comparison old against new); line numbers in the two headers
do not move for the declarations that tests pin (his "lines 21 on unmoved"): if they must move, say which tests pin them.
**Think once more like the auditor** for 20 minutes: what else is part of a declaration's meaning and lost or added by a second declaration (default arguments, attributes such as
returns_nonnull, nonnull, malloc, pure that a compiler uses and cerastes does not; linkage; deprecated; [[noreturn]])?
**Freeze** S/frozen/p-v2/ (README last; default libc++; Commit 1 plus part P plus F2, no question 2129 code).
**Your share:** 6 front-end workers, 2 runs with the prover. Counsel: two calls.
Report S/edg-backend-B-report-3.md, at most 50 lines, the hand-back the same; you commit nothing.
