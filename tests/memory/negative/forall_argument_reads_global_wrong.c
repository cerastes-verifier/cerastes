// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_check.c
// Pins: 0082 item 8 (A1), the program of the pin forall_reject_argument_cell_by_name.c (flip F-4): a trailing argument that reads the global g in a `check`: nothing says a[i] >= g
// Pre-registered from record 0082 item 8 (A1), before the code: check
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_m(int i, const int *a, int n, int m)
{
  return !(0 <= i && i < n) || a[i] >= m;
}

int g;

void use(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns(g))
    CERASTES_ENSURES(cerastes_reads_range(a, n) && cerastes_owns(g))
{
  CERASTES_CHECK(cerastes_forall(ge_m, a, n, g)); // <- global
  (void)a;
  (void)n;
}
