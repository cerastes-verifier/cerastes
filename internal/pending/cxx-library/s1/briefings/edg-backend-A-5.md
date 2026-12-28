# edg-backend-A, briefing 5 (a fifth, fresh instance): the two fixes of Audit Q2 in the third reading

Read: S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/auditor-report-q2.md (F1 to F3 are yours; each fix is described there; the auditor emulated them: S/audit-q2/emul.py,
emul2.py); record 0011's last section in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0011-verify-driver.md (rewritten for them: build exactly it); S/edg-backend-A-report-4.md; the
uncommitted diff `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library diff -- src` (your predecessor's: all of it is this item's); two_readings.{h,cpp}, where compare_readings already has the check for a
file that only the other compiler reads.
**You own:** src/driver/two_readings.{h,cpp}, verify_main.cpp, selftest.cpp, the one entry in src/backend/diagnostics.def.
**Build**
1. The third reading is erased, and is compared with the erased reading (F1).
2. A file that it opens and the run (the annotated reading) did not is a refusal: by canonical path, or by the same bytes (F2). The message names the file and says that
   cerastes has not checked its text; the advice stays (rename it, or keep it beside the file that includes it and use quotes).
3. A -I directory that holds stdarg.h and is not one of the driver's own list: refused on the command line, with the reason (F3).
4. Self-test rows for each; the header comments of two_readings.h say the chain (run = annotated ~ erased = erased with the user's directories first).
**Prove:** every program of S/audit-q2/ (er, er2, er3, cfg, cfg2, pie, gccdir, gates.py) and of S/audit-q/ with the driver and the binaries; the documented
-I <vlibc>/include/vlibc for this checkout and, with part P's vlibc, for a second one, in C and in C++ under every row of --stdlib= (libstdc++ was not run by the auditor);
-I <cerastes>/include of a second checkout with the same bytes; an ordinary project: a program with three headers of its own in -I (names that the system does not have), which must stay
accepted with no new message; your predecessor's random comparison and the auditor's S/audit-q2/fuzz.py again on the final driver.
**Then** think once more like the auditor, for 20 minutes, before you hand over: what else does a compiler read, or read otherwise, with the same -I, that these two readings
and the list of files cannot show?
Build in a directory of your own; freeze S/frozen/q2140b/ (README with the sums last; it names the vlibc compiled in), once with the pinned vlibc and once with part P's
(S/frozen/q2140b-p/; part P's final text is in /home/matt/Documents/cerastes/vlibc-cstdlib as soon as S/frozen/p-v1/README exists).
**Your share:** 6 front-end workers, 2 runs with the prover. Counsel: one call.
Report to S/edg-backend-A-report-5.md, at most 40 lines, and hand the same text back; do not commit.
