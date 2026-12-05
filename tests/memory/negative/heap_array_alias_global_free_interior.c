// expect: error invalid-free @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_step_global_alias_loop.c
// Pins: 0065 items 17 and 18 (the alias path, audit round B finding 3, question 483): an n-slot block stored through an `int **` alias into an owning GLOBAL (`pp = &g`) reaches no value row at the store (as built after session 1), so each CONSUMER reports it, and this is the free of an INTERIOR value stored that way (`*pp = p + 1`): `invalid-free` at the `free` (free's offset row), one error
// Pre-registered from record 0065 items 17 and 18, before any run; one error at the marked line; UNSURE: that `requires owns(g)` with no `ensures` consumes the global (as owning_global_consume.c's `destroy`) so the failed row is the only error; a test that VERIFIES is a STOP to report at once (an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int *g = NULL;

int global_free_interior(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns(g) && g == NULL)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int **pp = &g;
  *pp = p + 1;
  free(g);  // <- here
  return 0;
}
