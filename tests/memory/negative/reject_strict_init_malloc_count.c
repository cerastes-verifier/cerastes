// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// verify-options: --strict-init
// twin: tests/memory/heap_strict_init_free.c
// Pins: 0065 item 16 (the one accepted spelling is `(T *)malloc(n * sizeof(T))`, `T` one of the eight standard integer types, the count not itself a product; every neighbour is refused at the call's C line with its own text, never approximated, invariant 3): under `--strict-init` a local initialized from a counted `malloc` is refused as the one-object `malloc` is (reject_strict_init_malloc_local.c; the refactored `allocation_context_ok`): `unsupported_annotation` at the call's line
// Pre-registered from record 0065 item 16 (the amendment of 2026-12-04), before any run; the tag and the line are the encoder's (edg-backend-2's patch, build/m4.5e2/s5/edg/tests-wanted.md); UNSURE: the tag (`cerastes-unsupported_expression` as for reject_malloc_size_array.c, 0047 item 11); the same category and line as the one-object tests (0047 item 8)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}
