// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_forms.c
// Pins: 0082 item 8 (A1), the program of the pin forall_reject_argument_reads_memory.c (flip F-4): a trailing argument that reads a[0] under reads_range(a, n): at n == 0 nothing holds a[0]
// Pre-registered from record 0082 item 8 (A1), before the code: permission at the requires
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_m(int i, const int *a, int n, int m)
{
  return !(0 <= i && i < n) || a[i] >= m;
}

void use(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_forall(ge_m, a, n, a[0])) // <- first
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
}
