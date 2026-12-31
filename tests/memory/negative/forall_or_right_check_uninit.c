// expect: error uninitialized @ L22
// mode: c23, c++20
// twin: tests/memory/forall_or_right_check.c
// Pins: record 0086 item 8: the flag row of the elements under the guard: the last element is never written
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-4), before its first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}


int any_guard(int c)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4];
  a[0] = 1;
  a[1] = 2;
  a[2] = 3;
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, a, 4));
  (void)a[0];
  (void)c;
  return 0;
}
