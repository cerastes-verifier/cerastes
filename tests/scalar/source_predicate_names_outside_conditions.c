// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests of record 0011 item 4 (a rejected twin does not count for the twin rule)
// Pins: (f) the names of gcc's predefined assertions, `cpu`, `machine` and `system`, stay usable where no `#if` line reaches them: as names of the program and in a macro
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6), the predicate names, before any run of this file with the rule: verifies.
#include <cerastes.h>

#define CORES cpu
#if 1
#define SEEN 1
#endif

int f(int system)
    CERASTES_REQUIRES(0 <= system && system < 10)
    CERASTES_ENSURES(r, r == system + 4)
{
  int cpu = 1;
  int machine = 2;
  return system + CORES + machine + SEEN;
}
