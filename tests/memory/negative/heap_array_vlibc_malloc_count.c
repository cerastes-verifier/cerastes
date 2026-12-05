// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23
// c-only: vlibc_malloc creates no C++ objects (record 0050 item 7)
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (the one accepted spelling is `(T *)malloc(n * sizeof(T))`, `T` one of the eight standard integer types, the count not itself a product; every neighbour is refused at the call's C line with its own text, never approximated, invariant 3): `vlibc_malloc(n * sizeof(int))`: `vlibc_malloc` of a count (M8)
// Pre-registered from record 0065 item 16 (the amendment of 2026-12-04), before any run; the tag and the line are the encoder's (edg-backend-2's patch, build/m4.5e2/s5/edg/tests-wanted.md); UNSURE: the tag (`cerastes-unsupported_expression` as for reject_malloc_size_array.c, 0047 item 11)
#include <vlibc/stdlib.h>
#include <cerastes.h>
#include <stddef.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *p = (int *)vlibc_malloc(n * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  vlibc_free(p);
  return 0;
}
