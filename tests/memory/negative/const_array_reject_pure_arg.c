// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: K as an argument of a pure function applied in a contract is refused (a read-only block under an Apply)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: rejected cerastes-unsupported_annotation at the clause
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

CERASTES_PURE int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 < n)
{
  return a[0];
}

int f(void)
    CERASTES_REQUIRES(first(K, 3) == 1)  // <- here
{
  return K[0] - 1;
}
