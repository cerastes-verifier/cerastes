// expect: error precondition @ L27
// mode: c23, c++20
// twin: tests/memory/forall_pure_first_loop.c
// Pins: record 0086 item 7: an element is smaller than the first
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_first(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= a[0];
}

CERASTES_PURE int least(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(ge_first, a, n))
{
  return a[0] + 0 * n;
}

int limit[4];

int local_array(void)
    CERASTES_ENSURES(r, r == 0)
{
  int s[4] = {0, -1, 2, 3};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && least(s, 4) == 0)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return s[0];
}

int parameter(const int *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 2) && s[0] == 0 && s[1] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(s, 2) && r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && least(s, 2) == 0)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return s[0];
}

int global_array(void)
    CERASTES_REQUIRES(cerastes_reads(limit) && limit[0] == 0 && cerastes_forall(ge_first, limit, 4))
    CERASTES_ENSURES(r, cerastes_reads(limit) && r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && least(limit, 4) == 0)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return limit[0];
}
