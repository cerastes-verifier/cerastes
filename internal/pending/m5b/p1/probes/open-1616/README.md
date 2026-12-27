# Question 1616: programs that are still verified, and wrong

Each is verified by cerastes as built at Commit 3 (`W/build`, 2026-12-26). The front end drops what was written behind a
constant whose own evaluation made no call, and the constant then looks like a written literal. They were must-fail tests
of question 1614 and are kept here until the EDG fork's session closes the gap. Natives: g++ 16 and clang 21 at -O0 and
-O2 with libstdc++, and clang 21 with libc++.

- `c09.cpp` (a named constant): the front end computes 2 and `r == 2` is verified; every native build returns 1.
- `b03.cpp` (an element of a local `constexpr` array): the front end computes 2; every native build returns 1.
- `d14.cpp` (a bound): the front end makes `int b[2]` and `b[1] = 7` is verified; the compilers make `int b[1]`, so the
  write is behind the array (g++ 16 at -O0 aborts, the others return 7 or garbage).
- `f05.cpp` (`noexcept`): the front end computes 0; g++ 16 and clang 21 return 1 with libstdc++, clang 21 returns 0 with
  libc++.
- `u01.cpp` (a type picked by a constant): the front end computes 8; every native build returns 4.
