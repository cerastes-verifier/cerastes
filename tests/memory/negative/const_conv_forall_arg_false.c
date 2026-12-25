// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/const_conv_forall_arg.c
// Pins: the quantifier over the dropping cast reads the elements the body wrote, so a bound of 2 fails on the third
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe a14c), before this file was first run
// Expect corrected after the first run: was L16, the `ensures` clause; a failed postcondition is reported at the exit, the clause is its note
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool small_at(int i, int *a, int n)
{
  return !(0 <= i && i < n) || a[i] <= 2;
}

void f(const int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3) && cerastes_forall(small_at, (int *)a, 3))
{
  int *m = (int *)a;
  m[0] = 1;
  m[1] = 2;
  m[2] = 3;
}  // <- here
