# soundness-auditor (Opus), round Q2: question 2129 as a comparison of two readings (question 2140)

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); record 0011's last section in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/audit-q2-wt/internal/decisions/0011-verify-driver.md (the rule); S/auditor-report-q1.md (round Q1 refuted a rule
on file names; its programs: S/audit-q/); S/edg-backend-A-report-4.md. The diff: `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library diff 076022acdae350a63883d90cbbd5b8f863ab746c 1ce23e33fffb53ceb2086adbb75ae45dea25734f -- src`. Drivers: S/frozen/q2140/cerastes (vlibc as pinned) and
S/edg-backend-A/q2140/p/out/cerastes (a copy of part P's vlibc: commit order is part P first, so that is what lands).
**The question:** with `-I` on the command line, is there a program that verifies while gcc, g++ or clang with the same `-I` reads other tokens and the binary refutes the
contract?
1. The third command line against what a compiler does with the same options: the order, repeated and equal directories (the front end drops one: which?), a directory that is also
   the platform's, `..` and links, vlibc's and cerastes's directories in the user's list and in the driver's, several -I, /usr/local/include (a user directory for cerastes).
2. The comparison: can two token sequences be equal and the programs differ (spelling of a token, white space in a stringized argument, a pragma's text, line and file:
   __LINE__, __FILE__, assert; a literal split over readings; an output that cannot be split; __DATE__)? Can a difference be lost where the splitter follows line markers?
3. The third reading fails, ends late, is killed, or prints a warning only: is there a way to acceptance?
4. The removed code: is the backend exactly HEAD's but for the one diagnostic? Does the option `--incl_suffixes=::` reach every run (the main one, both readings, the listing runs of the
   pragma gate, --cerastes_print_edg_command)? Does it change what any existing program reads?
5. The gates that run over the first two readings only (pragma operators, evaluation modes, includes of a .c file, S18): do they lean on an order of directories?
6. The refusals of a -I that is a file and of `=`. Q1's F1 to F10, each again.
Stated, not to report again: gch, another library than the one read, $SYSROOT, question 2142 (#include_next beside the program).
**Time box: 60 minutes; 2 verifier runs at a time, through S/tools/memrun; 6 front-end workers.** Scratch: S/audit-q2/. You edit nothing.
**Report** in the hand-back: the verdict first, then findings (blocking / should fix / note; unsound or fail closed; program and command), at most 50 lines.
