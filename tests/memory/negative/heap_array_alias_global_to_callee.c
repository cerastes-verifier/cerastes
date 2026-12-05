// expect: error permission @ L25
// expect: error uninitialized @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_step_global_alias_loop.c
// Pins: 0065 items 17 and 18 (the alias path, audit round B finding 3, question 483): an n-slot block stored through an `int **` alias into an owning GLOBAL (`pp = &g`) reaches no value row at the store (as built after session 1), so each CONSUMER reports it, and this is the hand-back to an UNCOUNTED `owns_block` callee (`give_one(g)`): `permission` at the call ("passes `g`, which may be an array of objects, where one object is owned"), one error
// Pre-registered from record 0065 items 17 and 18, before any run; one error at the marked line; UNSURE: that the argument `g` is read as the stored value `p`; a test that VERIFIES is a STOP to report at once (an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int *g = NULL;

void give_one(int *a)
    CERASTES_REQUIRES(cerastes_owns_block(a));

int global_to_callee(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_owns(g) && g == NULL)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int **pp = &g;
  *pp = p;
  give_one(g);  // <- here
  return 0;
}
