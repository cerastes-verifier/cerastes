// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (the one accepted spelling is `(T *)malloc(n * sizeof(T))`, `T` one of the eight standard integer types, the count not itself a product; every neighbour is refused at the call's C line with its own text, never approximated, invariant 3): `malloc(n * sizeof(struct S))`: a structure element type (item 20: M8; M4.8 for the three kinds of item 1's table)
// Pre-registered from record 0065 item 16 (the amendment of 2026-12-04), before any run; the tag and the line are the encoder's (edg-backend-2's patch, build/m4.5e2/s5/edg/tests-wanted.md); UNSURE: the tag (`cerastes-unsupported_expression` as for reject_malloc_size_array.c, 0047 item 11)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int a;
  int b;
};

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct S *p = (struct S *)malloc(n * sizeof(struct S));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}
