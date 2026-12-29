// expect: error overflow @ L24
// expect: error overflow @ L33
// expect: error overflow @ L43
// expect: error overflow @ L53
// expect: error overflow @ L63
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_roots.c
// Pins: 0082 item 8 (A1) twin: the obligations of an argument that reads memory are rows of the site, whether or not `keeps` uses the value: *n + 1 at the int boundary in a requires, an ensures, a `check` and a loop invariant, and *n - 1u below zero on an unsigned count
// Pre-registered from record 0082 item 8 (A1), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool below_u(int i, const int *a, unsigned n)
{
  return !(0 <= i && (unsigned)i < n) || a[i] >= 0;
}

CERASTES_PURE bool keeps(int i, const int *a, int n, [[maybe_unused]] int m)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

void at_requires(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && *n <= 2147483647 && cerastes_forall(keeps, a, 4, *n + 1)) // <- requires
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  (void)a;
  (void)n;
}

void at_ensures(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(keeps, a, 4, *n + 1)) // <- ensures
{
  (void)a;
  (void)n;
}

void at_check(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, *n + 1)); // <- check
  (void)a;
  (void)n;
}

void in_loop(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(keeps, a, 4, *n + 1)) // <- loop
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  (void)a;
  (void)n;
}

void unsigned_under(const int *a, const unsigned *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && *n <= 4u && cerastes_forall(below_u, a, *n - 1u)) // <- unsigned
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  (void)a;
  (void)n;
}
