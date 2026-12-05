// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (the one accepted spelling is `(T *)malloc(n * sizeof(T))`, `T` one of the eight standard integer types, the count not itself a product; every neighbour is refused at the call's C line with its own text, never approximated, invariant 3): `malloc(n * m * sizeof(int))`: a count that is itself a product stays rejected (item 16: a count of more than one factor, M8; orchestrator 2026-12-04)
// Pre-registered from record 0065 item 16 (the amendment of 2026-12-04), before any run; the tag and the line are the encoder's (edg-backend-2's patch, build/m4.5e2/s5/edg/tests-wanted.md); UNSURE: the tag (`cerastes-unsupported_expression` as for reject_malloc_size_array.c, 0047 item 11)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n, int m)
    CERASTES_REQUIRES(0 <= n && n <= 10 && 0 <= m && m <= 10)
{
  int *p = (int *)malloc(n * m * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}
