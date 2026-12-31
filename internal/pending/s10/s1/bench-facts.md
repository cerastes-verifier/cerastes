# S10 s1: what the bench can rely on, on this Mac (edg-backend; measured 2026-12-31)
Host: macOS 27.2 arm64; gcc-16/g++-16 = Homebrew GCC 16.2.0; clang/clang++ = Apple clang 21.0.0.
Scripts and outputs: S/bench-facts-work/ (san.sh, leak2.sh, leak3.sh, con.sh).  Use bash, not zsh.

## 1. -fsanitize=address,undefined -fno-sanitize-recover=all: works, gcc and clang, C and C++
    gcc-16  -x c   -std=c23   -O0|-O2 -g -fsanitize=address,undefined -fno-sanitize-recover=all f.c
    g++-16  -x c++ -std=c++20 ... f.cpp       clang -x c -std=c23 ...       clang++ -x c++ -std=c++20 ...
A right program exits 0 and prints nothing.  Heap use after free, signed overflow and an index past an array are
reported at -O0 and -O2 by all four: the process aborts (status 134, SIGABRT), and the report is
"ERROR: AddressSanitizer: <kind>" or "<file>:<l>:<c>: runtime error: ...".

## 2. Leaks: NO sanitizer reports one; `leaks --atExit` does, with limits
- ASan builds of a leaking program exit 0 silently (gcc and clang).
- clang, ASAN_OPTIONS=detect_leaks=1: aborts "detect_leaks is not supported on this platform" (status 134).
- gcc,   ASAN_OPTIONS=detect_leaks=1: HANGS, also on a clean program (killed by timeout, 124).  NEVER set it.
- -fsanitize=leak: clang rejects it; gcc builds it and reports nothing.  Useless.
- leaks(1) on a build WITHOUT sanitizers:  leaks --atExit -- ./prog
    status 1 and "Process N: K leak(s) for B total leaked bytes." when it finds one; status 0 and "0 leaks" else.
    The program's own exit status is lost, and its stdout is mixed with the report.
    False negatives: a single lost block is often missed (a stale pointer in a register or on the stack still
    "reaches" it: clang -O0 and -O2 missed 1 of 1; gcc -O0 found it), and -O2 removes a malloc whose block does
    not escape.  Ten lost blocks were found by gcc and clang at -O0 and -O2 (10 leaks).  So: "leaks found" is a
    witness; "0 leaks" says nothing.  To make a leak visible, allocate in a loop and store through a
    `volatile` pointer, then overwrite it (bench-facts-work/leak3.c).

## 3. Contracts that run (g++ 16 only): work
    g++-16 -std=c++26 -fcontracts -Wall -Wextra -Werror -O0|-O2 -DCERASTES_RUN_CONTRACTS=1|2 \
        -I <W or frozen include> -I <vlibc include> f.cpp
A false precondition aborts (status 134) with "contract violation in function int f(int) at f.cpp:3:
CERASTES_REQUIRES" and "[assertion_kind: pre, semantic: enforce, ...]"; a right program exits 0.  It also works
together with -fsanitize=address,undefined.  Level 1 = preconditions and checks, level 2 = postconditions too.
A C file (-x c -std=c23): builds, and the contracts do nothing (run status 0), as scripts/run_contracts.py says.
Apple clang: "unknown argument: '-fcontracts'".  run_contracts.py adds -Werror: a warning is a failed build.

## 4. Other
No `timeout` flags beyond /usr/bin/timeout.  No core dumps by default.  "Abort trap: 6" lines that bash prints
come from the shell, not from the program's output.
