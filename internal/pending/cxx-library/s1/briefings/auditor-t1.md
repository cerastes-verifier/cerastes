# soundness-auditor (Opus), round T1: part T of record 0083, the table of installed C++ libraries and --stdlib=

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1), record /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md items 1 and 2 (rule text), record 0011
items 2 to 4 (its first paragraphs), S/edg-backend-A-report-2.md. The diff: `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library show a2e14581a4de840dde0b8f3808f09653bce9260a` (six scripts, src/driver). The tree
with frozen binaries: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/audit-t1-wt (read only). The default library stays libc++ in this part.
**The question:** can a program verify, with or without the option, that a build with the named library would refute, where the base
(S/bin/cerastes-base-v1) is right? And is the default really the base? In particular:
1. Everything in the driver that depends on the system list: the EDG command, the second reading (two_readings, the pragma gate, the
   preprocessor events), system_directories / is_system_file, the platform include options, --cerastes_print_edg_command. Does every one
   take the chosen row? Is there one that still reads the default's or the C list, or a cached one? Run small programs under each row.
2. The refusals of item 2: another word, a missing version, twice, a C program by --std, by a .c file and by a .c file with --std=c++20
   (which is C++ and allowed), `--stdlib` without `=`; a value that only differs in case or has a trailing blank.
3. Bootstrap: a row whose directories or major are another library's than its name says; a row silently missing; the tail check (C list);
   the measured majors (2133); what build/env.sh hands to the harness; a stale CMake cache. By reading, and with fake compilers in your scratch
   if you want: never run bootstrap in W.
4. A file of one row's library under another row (item 5 refuses it from session 2 on): what happens today? Report, do not block.
5. ci-linux.sh: do its new asserts pass where they must fail?
Known and accepted: config_macro_read's text still says "cerastes reads libc++" under --stdlib=libstdc++ (part W); question 2032's class is open
for a build with another library than the named one.
**Time box: 60 minutes; at most 2 verifier runs at a time, through S/tools/memrun.** Scratch: S/audit-t1/ (create it). You edit nothing.
**Report** in the hand-back: the verdict first (approve, or fix first), then findings, each as blocking / should fix / note, unsound or fail closed,
with the program and the command, at most 70 lines.
