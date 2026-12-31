# edg-backend, S10 s1, report 1: the frozen build and the process tools (all four tasks done)

Paths: W = /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10, S = W/build/s10/s1, F = W/build/s10/frozen/eval.
Base: git diff --stat 16b59a7724 HEAD -- src include scripts third_party tests CMakeLists.txt cmake = empty (checked
before and after).  Nothing changed outside build/ by me.  Times are wall time, started 18:09.

## 1. Build (4 min)
scripts/bootstrap.sh, CERASTES_BUILD_JOBS=10.  Run 1 failed after 118 s; run 2 passed in 38 s.  Logs:
S/bootstrap-run1.log, S/bootstrap.log.
**A bootstrap bug on this Mac, not fixed (scripts/ is not mine):** Apple clang 21 adds -I/usr/local/include because
the directory exists (only absl in it), so it leads both include lists, and section 6a's add_library stops: "the
search list of libc++ does not end in the C list" (the check came with 076022acd).  Decision 0011 item 4 expects
/usr/local/include in the lists, so such a host is meant to work.  Workaround, environment only:
    PATH="S/tools/scrape-shim:$PATH" CERASTES_BUILD_JOBS=10 W/scripts/bootstrap.sh
The shim python3 removes that directory from the scraped lists and passes everything else through.  Every later
bootstrap or check.sh (--build-only) on this Mac needs it until the script is fixed.

## 2. Frozen copy (4 min)
F: cerastes, cerastes-fe, env.sh, README, SHA256SUMS; read-only (chmod -R a-w).
Sums: F/SHA256SUMS (23825 lines; SHA-256 of that file 248c96e2beaeaff10dad21c0dbe6d1c7b15a871164415f581a06f28d76399f31):
    cd F && shasum -a 256 -c --quiet SHA256SUMS        (about 2 s; OK at hand-back)
**Deviation:** the tool paths are compiled in, so a plain copy of the binary would still have read W's include/,
vlibc, silicon.jar, Z3 and EDG_BASE, which fix sessions will edit.  S/tools/make-frozen.sh therefore builds the same
commit a second time from `git archive` (F/src) with every tool path inside F (33 s; build dir S/frozen-cmake, 566 MB,
holds the debug objects).  Checked against bootstrap's build/cerastes: the kept .vpr and .vpr.map of four smoke
programs are identical but for the paths; statuses and messages too; the lint accepts the frozen .vpr.
**Live reads of the frozen binary: nothing in W.**  Outside W: the JDK (/opt/homebrew/opt/openjdk@17/...) and the
Command Line Tools headers (clang 21, SDK MacOSX27.2); both are in the sums.  The bench's lint is W's live
scripts/lint_viper.py with W/build/tools/viper-tokens.jar (not part of F).
/usr/local/include is in neither list of this build (see 1).
Smoke, frozen binary (S/tools/smoke.sh, programs S/smoke/): right.c c23 and right.cpp c++20 "verified" (0);
wrong.c and wrong.cpp (use after free) "error: permission: reads `*p` ..." at line 13 (1); 3 to 5 s each; again after
the chmod.  --version: "cerastes (M3 development build); vlibc 8034236", libc++ 22.

## 3. Tools (10 min), each with a header
- S/tools/memrun (python3; S/tools/cap = 9; log S/memrun.log).  Test S/tools/test-memrun.sh, 11 cases pass:
  passthrough, signal, not found, limit (137 and the line), width 1 and 2, cap 9, nested, TERM, leftovers, killed
  memrun frees its slot.  On the frozen verifier: tiny program peak 782 MB; MEM_ONE=200M ends java too (137).
  The driver gives Silicon its own process group (silicon.cpp:173), so memrun follows the whole descendant tree, not
  only the child's group.  It also ends what a command leaves behind.  A memrun inside a memrun takes no second slot.
  Not enforced: the 20 GB is checked before a start only; `ps rss` misses compressed and swapped pages.
  A crash signal of the command gives status 128+N (not a signal death), to avoid macOS crash reports of python.
- S/tools/stopours.sh.  Test S/tools/test-stopours.sh: empty, non-numeric, 0, 1, negative ids, claude, iTerm2,
  Finder, another user's process, a process outside W, a session shell: all refused; ours stopped (TERM, and KILL
  after 5 s); --match; an orphaned loop script.  **A background Bash call's own group holds a session shell and is
  refused: end it with TaskStop.**  A memrun child has its own group and can be stopped; --match skips the group
  that holds memrun and its shell.
- S/tools/watchdog.sh.  Test S/tools/test-watchdog.sh: an orphaned fake z3 and fake silicon java ended (through
  stopours.sh), a java with a living parent kept.  Logs S/memory.log and S/watchdog.log.  NOT STARTED.  Start it as
  one background Bash call:
      /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/tools/watchdog.sh 43200
  It also ends a z3 under W/build that someone runs by hand (parent not java), within 20 s.

## 4. Bench facts (3 min, during the bootstrap): S/bench-facts.md
ASan+UBSan work (gcc-16 and Apple clang, C and C++, -O0/-O2).  No sanitizer reports a leak: clang rejects
detect_leaks=1, **gcc with detect_leaks=1 hangs** (never set it), gcc -fsanitize=leak reports nothing.
`leaks --atExit -- prog` on an unsanitized build finds ten lost blocks, but often misses a single one: "leaks
found" is a witness, "0 leaks" says nothing.  g++-16 -std=c++26 -fcontracts with CERASTES_RUN_CONTRACTS=1|2 works;
in a C file the contracts do nothing; Apple clang has no -fcontracts.

## Counsel, open questions, not checked
Counsel calls: none.  No question blocks.  For the orchestrator: file the bootstrap bug of 1.  Not checked: check.sh
or any test suite on this host (not asked); memrun under real memory pressure from nine large runs at once.
