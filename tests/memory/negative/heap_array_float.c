// expect: rejected cerastes-unsupported_type @ L13
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (the one accepted spelling is `(T *)malloc(n * sizeof(T))`, `T` one of the eight standard integer types, the count not itself a product; every neighbour is refused at the call's C line with its own text, never approximated, invariant 3): `float` elements: a floating type (the cast's own pointee may be refused first by the value-type rule: `unsupported_type`)
// Pre-registered from record 0065 item 16 (the amendment of 2026-12-04), before any run; the tag and the line are the encoder's (edg-backend-2's patch, build/m4.5e2/s5/edg/tests-wanted.md); UNSURE: the tag (`cerastes-unsupported_expression` as for reject_malloc_size_array.c, 0047 item 11); the pin is the category and the line, whichever rule refuses the `float *` first (to settle at the first run); the `float *` is used on no other line, each use of it would draw its own refusal
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  float *p = (float *)malloc(n * sizeof(float));  // <- here
  return 0;
}
