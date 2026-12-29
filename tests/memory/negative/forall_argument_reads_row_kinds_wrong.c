// expect: error overflow @ L17
// expect: error out-of-bounds @ L28
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_roots.c
// Pins: 0082 item 8 (A1) twin, the count's own rows that no other must-fail fails on: *n - 1 below INT_MIN in a requires (the signed subtraction row of f__wf), and p[2] as the count of a `check` where p covers two elements (the pointer-read bound row)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool keeps(int i, const int *a, int n, [[maybe_unused]] int m)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

// the signed subtraction
void at_requires(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(keeps, a, 4, *n - 1)) // <- subtraction
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  (void)a;
  (void)n;
}

void element(const int *a, const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads_range(p, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads_range(p, 2))
{
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, p[2])); // <- element
  (void)a;
  (void)p;
}
