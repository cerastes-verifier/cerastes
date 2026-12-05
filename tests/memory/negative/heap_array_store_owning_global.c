// expect: error permission @ L18
// expect: error uninitialized @ L19
// mode: c23, c++20
// twin: tests/memory/owning_global_consume.c
// Pins: 0065 items 17 and 18 ("Owners never hold an array"): an n-slot block stored into an owning GLOBAL: `permission` at the store ("owning `g` receives the start of an array: an owner holds one object (an owner of an array: M8)"), one error
// Pre-registered from record 0065 items 17 and 18, before any run; permission at the assignment; UNSURE: the report's line when the value is the call result itself (the assignment) and whether the end of `fill`'s ensures `owns(g)` adds a second error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int *g = NULL;

void fill(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  free(g);
  g = (int *)malloc(n * sizeof(int));  // <- here
}  // <- here
