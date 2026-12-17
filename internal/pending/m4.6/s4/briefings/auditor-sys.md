# Soundness audit SYS: question 628's refusal (a program file the front end read as a system file), one bounded round, 45 minutes

You are the soundness-auditor of cerastes M4.6 session 4. You read and probe; you never edit any repository file or the
vlibc clone, and you never call the advisor. **Write your full report to `build/m4.6/s4/auditor-sys/report.md`**
(scratch only under `build/m4.6/s4/auditor-sys/`), and hand back only the verdict line (PASS, or BLOCKING with the count),
the blocking list and the report's path. Machine share: 2 verifier runs (no-Silicon probes through the regeneration
hook `--cerastes_verify_selftest=silicon_timeout` are enough for almost everything here); every Silicon run under
`setsid` or GNU `timeout`, and after any run `ps -u $(id -u) -o pid,pgid,args | grep -E "z3|silicon"`, killing
leftovers by process group (the owner's rule). Read `build/m4.6/s4/briefings/common.md` (rules 1, 3, 7-9 apply to you).

**The rule** (new; the record text that will land in decision 0011 item 4): `build/m4.6/s4/drafts/0011-item4-628.md`.
Read decision 0011 item 4 around it (`internal/decisions/0011-verify-driver.md`: what is verified, decided by path;
the macro channel's sub-item). The question: `internal/questions.md` 628 and 629. The finding it closes: Audit V2 S3,
`internal/pending/m4.6/s3/auditor-v2-report.md` section 10. The design: `build/m4.6/s4/part-sys-encoder.md`. The
builder's report: `build/m4.6/s4/edg-backend-sys-report-2.md`. **The code:** the worktree
`build/m4.6/s4/sys-wt` is the snapshot `refs/tmp/m4.6-s4-sys` (= `refs/tmp/m4.6-s3-final` + the rule + its tests; `git
-C build/m4.6/s4/sys-wt diff refs/tmp/m4.6-s3-final refs/tmp/m4.6-s4-sys -- src`), with its own build
(`build/m4.6/s4/sys-wt/build/cerastes`, sha256 prefix `633c8c16`; `. build/env.sh` inside sys-wt). Nobody edits sys-wt
during your round. The tests: `tests/scalar/negative/sysroute_*.c`, `tests/scalar/sysroute_*_quoted.c`, the headers in
`tests/scalar/headers/sysroute_*.h`, `scripts/test_run_tests.py`'s class `SystemIncludeRouteTests` (all in sys-wt).

**Decide** (stop at the time box; say what you did not read):
1. **Positive identification of the refusal's two facts:** the front end's flag (`a_source_file::from_system_include_dir`,
   inherited by every file a marked file includes) and the path classification (`is_program_file`: not a system file,
   not a library file, not a vlibc source file; an unresolvable path is the program's). Is there a route by which a
   file whose canonical path is the program's is read by the front end with its system relaxations (the four promoted
   errors #1162, #1828, #1422, #138 dropped) and still reaches the encoder? (`<../>`, a symbolic link inside a system
   directory, `#include_next`, `__has_include`, `#import` in C++ if accepted, `-I` of a system directory, a file a
   marked file includes by quotes or by an absolute path, a header first read through the route and later by quotes,
   C and C++.)
2. **The exemptions:** can a program put its own text into one of the three exempt classes by path (a library file, a
   vlibc source file, a system file) and so pass both this rule and the path rule? (vlibc's sources: record 0075 item 15;
   the macro channel already protects them from program macros.)
3. **The early end:** the pass runs first in `back_end()` and the run ends after its report: can anything verify or
   be encoded after a report? Does it change any existing program's verdict, Viper or map (the builder's regen says
   none: spot-check)?
4. **The walk:** the include-record tree walk (`src/backend/system_read.cpp`): `full_name == NULL` records, a repeated
   node, the anchor/top/covered logic, the reported position.

**Blocking** is exactly: a program file read with the front end's system relaxations that reaches the encoder unrefused
by a route a program can write, a program's text admitted into an exempt class, or a wrong program that verifies.
A message, position or test gap is a should-fix. Routes the builder could not probe (`/usr/local/include`: nobody can
write there) are read in the code.
