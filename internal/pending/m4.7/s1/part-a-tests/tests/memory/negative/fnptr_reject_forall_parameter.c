// expect: rejected cerastes-forall_function @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_contract_designator.c
// Pins: record 0076 item Not built: a quantifier's function with a function pointer parameter
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag and that the quantified function is not also reported at its declaration
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE bool mapped(int i, const int *a, int n, int (*g)(int))
{
  return !(0 <= i && i < n) || (g != NULL && a[i] >= 0);
}

int use(const int *a, int n, int (*g)(int))
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(mapped, a, n, g))  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return 0;
}
