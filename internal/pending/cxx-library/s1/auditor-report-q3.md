# Audit Q3 (Opus): the re-read of question 2140 (saved by the orchestrator from the hand-back)

# Audit Q3 (Opus): re-read of the two fixes in question 2140

**VERDICT: APPROVED for F1 and F2 as Q2 asked; no blocking finding. Two new contrived holes (N1, N2) still let a wrong program verify with `-I`: fix each (a few lines) or state it before the commit. N3 is stated too narrowly.**
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1, Q = S/audit-q3, T = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/src/driver/two_readings.cpp (`src` equals the snapshot q2140b).
"Verified" = with the prover, S/frozen/q2140b-p. "Refuted" = that compiler's ASan binary overflows.

**Findings**
1. **N1, should fix, unsound, contrived: a file that only the third reading opens is taken for the run's own when its name is misread** (T:1390, name equality; T:311, `line_marker`).
   - The front end writes a non-printable byte in a line marker as `ooo`, without the backslash its own comment promises (third_party/edg/src/host_envir.c:5867-5873, upstream code since 2024). So `é/error.h` is read as `303251/error.h`.
   - Q/octboth-c and -cpp: `-I é`, and the program includes its own "303251/error.h". Verified; the C one is refuted by gcc and clang, the C++ one by `-E` of g++ and clang++. Q/oct-c is also verified on the pin build and refuted by gcc.
   - The driver has the same fault: a newline is written `\n` and decoded as the letter `n`. Q/nlspoof-c (`-I $'a\nb'` beside `anb/`): verified; gcc by `-E`.
   - The canonical path does not help, since it is taken of the misread name.
   - Fix: refuse a `-I` whose name, as written or canonical, has a byte that is not printable ASCII. Little is lost: a program that reads a header there already ends in exit 3 (reproduced, Q/na). The missing backslash is an EDG bug to record.
2. **N2, should fix or state, unsound, contrived: directories are compared by canonical path, compilers compare device and inode** (T:1533, T:1607). They differ for a bind mount, as in containers.
   - `-I bnd -I inc`, with bnd and /usr/local/include the same mounted directory and X.h in both it and inc. Verified, while `gcc -E` and `clang -E` drop bnd and read inc/X.h (Q/t/x.c, Q/t/ns.sh, under bwrap).
   - Fix: compare `st_dev` and `st_ino` in both functions.
3. **N3, should fix, text: "Not closed" is wider than record 0011 says.** It names "an internal name of the C library"; a public name does it too, with both compilers.
   - `<libintl.h>` includes `<locale.h>` under `__OPTIMIZE__` in C. Q/locale-c (`-I inc`, inc/locale.h): verified; refuted by `gcc -O2`; `clang -O2 -E` has `a[1]`, but its binary gave no report.
   - No optimization is needed either: `<error.h>` reads `<bits/error.h>` in plain gcc (Q/copybits-c, no prover).
   - I compared the files opened for 302 C headers (gcc, gcc -O2, clang -O2), 126 of libstdc++ 16 and 116 of libc++. Intrinsic headers aside, `locale.h` is the only other public name. doc/modules/ROOT/pages/verifying.adoc does not mention this case.
4. **Note:** no inhale, assume or axiom was added. Harness tests for F1, er3's shape, F2, stdarg.h and stdc-predef.h are in scripts/test_run_tests.py:25085-25178; I read them and did not run them. N1 and N2 need one each if fixed.

**The briefing's points**
- **1, held.** The third reading is erased (T:1898) and compared with the erased one. er, er2, er3, cfg, cfg2 and pie are refused by both builds; `late` is refused by `config_macro_read`. The other direction (`#ifdef CERASTES_ATTRIBUTES_`) is refused too, by the file rule.
- **2, held but for N1.** Identity is name, canonical path or bytes.
  - Refused: `#line` and `# 1` at the head of the passed-by header, a header with only defines, no final newline, history skips (`ncurses.h`, also empty), a guard already defined, a copy whose quoted include finds the user's file, a wrapper of cerastes.h, and names with `:`, `,`, a blank, a quote or a backslash.
  - The program cannot name a file by `#line` or a macro-made `#`: refused by other gates.
  - Links to and copies of the run's files, and an empty file where the run opened another empty one, are accepted. I found no wrong program through those.
- **3, held.** Ten spellings of gcc 15's private directory (`/.`, `..`, `//`, relative, links, /proc/self/root) and gcc 16's are refused. clang 21's own, /usr/include and the multiarch directory are accepted, as they should be. A dangling stdarg.h is accepted, harmlessly.
- **4, held.**
  - Q2's 40 header texts in C and C++ (gates.py): 80 of 80 refused with `-I`.
  - Q1's programs: as Q2 reported. F4 is still accepted on the pin build only; the `.gch` file and default-library F8 are the stated ones; F10 now reports out-of-bounds. F3 (cx) was not re-run: its directories are gone.
  - Random trees, no prover: 34,400 cases, a quarter of the files in 16,000 of them with compiler-only branches. 0 differ from gcc, 2 from clang; I opened both, and they are question 2142's class.

**Not run:** the self-test, the harness classes, check.sh, macOS, libstdc++ 15, the documented vlibc `-I` orders, the random macro comparison.
I edited no source, spawned no agent, and left no process. `unshare` was not permitted, so I used bwrap for N2; its mounts were private to that run. Scratch: Q.

