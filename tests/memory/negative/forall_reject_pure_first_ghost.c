// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/forall_pure_first_way.c
// Pins: record 0086 item 7: the same application in a ghost value
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-4), before its first run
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

void use(void)
{
  int s[4] = {0, 1, 2, 3};
  CERASTES_GHOST(int v = least(s, 4));
  CERASTES_CHECK(v == 0);
  (void)s[0];
}
