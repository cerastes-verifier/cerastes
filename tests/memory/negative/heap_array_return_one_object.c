// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/heap_owning_result.c
// Pins: 0065 item 17: the n-slot block returned under an `ensures` that names ONE object (`r == NULL || cerastes_owns_block(r)`): `permission` at the return ("returns `p`, which may be an array of objects, where its contract promises one object"), one error
// Pre-registered from record 0065 item 17 (trap 8), before any run; permission at the return; UNSURE whether the driver files it as `postcondition` (the README's table: 'an ensures may not hold' at the return) rather than `permission`: item 17 says permission
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int *make(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return NULL;
  }
  p[0] = 1;
  return p;  // <- here
}
