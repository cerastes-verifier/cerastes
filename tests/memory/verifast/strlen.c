// expect: verified
// expect: native-ok
// mode: c23, c++20
// Expectation (record 0075 items 3 to 6; question 585): verifies in both modes (VeriFast's tutorial_solutions/strlen.c as `vf_strlen` over `cerastes_string(s)`, its `ensures` the string's length, and `main` with `vf_strlen("Hello, world!")` checked against 13: a literal argument, item 6 (i), the constant length 13). Probed on the frozen cfe85aa1 build before this header was written (`frozen/base`, one run per mode): verified, 4.9 s (c23) and 4.6 s (c++20), and on `frozen/c2` 17.7 s and 17.2 s (machine load average 25 to 39 on 16 cores); the twins are negative/strlen_*.c
// Port of VeriFast's tutorial_solutions/strlen.c (~/Documents/verifast at 0fb63506, 25 lines) to cerastes (record 0075 Part P, M4.6). VeriFast, from its source and its testsuite (not a run here): the tutorial's solution; `testsuite.mysh` line 477 verifies it with `verifast_both -c -disable_overflow_check` (its `int` result and `i++` are not checked for overflow; the lines 475 and 476 verify `memcpy.c` and `memcmp.c` without the flag); the function loops over `string(s + i, cs1)` with `old_i`, and `main` checks `strlen("Hello, world!")` by `assert`
// Adaptation: (1) `strlen` is `vf_strlen` (question 585: vlibc declares the standard names with contracts, so a definition of `strlen` outside a library file is `annotation_reserved_library` and a native compiler objects to a redefined builtin). (2) `char *s` is `const char *s` (the function only reads it). `requires [?f]string(s, ?cs)` is `cerastes_string(s)` (record 0075 item 3: a read share, a terminator, no zero before it; the fraction `f` is the atom's read share, the content `cs` its value rows), `length(cs)` is `cerastes_strlen(s)` (item 4) and `ensures [f]string(s, cs) &*& result == length(cs)` is `cerastes_string(s)` given back and `(size_t)r == cerastes_strlen(s)`. (3) The bounds `-disable_overflow_check` hides are explicit: cerastes checks `i++` for overflow, so the `requires` adds `cerastes_strlen(s) <= INT_MAX` (then `i <= cerastes_strlen(s)` at every increment), and the `ensures` states `0 <= r` before the cast `(size_t)r` (an `int` compared with a `size_t` is converted; the clause is the result's sign, which VeriFast's `result == length(cs)` gives as a mathematical fact). (4) The loop's own contract (`requires [f]string(s + i, ?cs1)`, `ensures [f]string(s + old_i, cs1) &*& i == old_i + length(cs1)`) is `CERASTES_INVARIANT(0 <= i && (size_t)i <= cerastes_strlen(s))`: inside the function the atom is the range `s[0..strlen + 1)` (item 5), so no loop atom is named (of the invariant's two conjuncts either alone verifies, probes of two variants that dropped one: the cast `(size_t)i` carries `0 <= i` as its own `conversion` row, an invariant of the emitted Viper (record 0022 items 1 and 2), and the measure's unsigned subtraction carries `i <= cerastes_strlen(s)`), and the `ensures`' `i == old_i + length(cs1)` is the loop exit (`s[i] == 0`, `i <= strlen`, no zero below `strlen`) read against the atom's rows; the loop gains `CERASTES_DECREASES(cerastes_strlen(s) - (size_t)i)` (every loop has a measure), and `//@ open [f]string(s + i, cs1)` is absent (no predicate to open). (5) `for (;; i++)` keeps its shape with the index declared before the annotations (an annotation is read before the loop's own declarations exist). (6) `int main()` is `int main(void)`, the `requires true;` and `ensures true;` clauses are absent, `assert(n == 13)` is `CERASTES_CHECK(n == 13)` and `(void)n;` keeps a native build (`-Wall -Wextra -Werror`, the check expands to nothing) from refusing an unused variable. (7) `#include <cerastes.h>`, `<limits.h>` (`INT_MAX`) and `<stddef.h>` (`size_t`) have no counterpart
// Left out: nothing of the program (`strlen` and `main` are both here); of its ghost text the `?f` and `?cs` binders (the read share and the string's characters are the atom's), the loop's `ensures` as a clause of its own (it is the exit of the loop read against the atom) and the `open` (no predicate)
// Line map (this file : VeriFast's):  13 : 1   14 : 2   15 : 3   16 : 4   17 : 5   18 : 7   20 : 6   21 : 11   22 : 12   23 : 13   24 : 14   25 : 15   26 : 16   28 : 18   29 : 21   30 : 22   31 : 23   33 : 24   34 : 25   (lines of this file with no VeriFast line: 9, 10, 11, 12, 19, 27, 32)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int vf_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) <= INT_MAX)
    CERASTES_ENSURES(r, cerastes_string(s) && 0 <= r && (size_t)r == cerastes_strlen(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (size_t)i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - (size_t)i)
  for (;; i++) {
    if (s[i] == 0) {
      break;
    }
  }
  return i;
}

int main(void)
{
  int n = vf_strlen("Hello, world!");
  CERASTES_CHECK(n == 13);
  (void)n;
  return 0;
}
