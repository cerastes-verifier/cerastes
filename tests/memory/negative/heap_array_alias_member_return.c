// expect: error permission @ L27
// expect: error uninitialized @ L27
// mode: c23, c++20
// twin: tests/memory/ptr_step_owner_alias.c
// Pins: 0065 items 17 and 18 (the alias path, audit round B finding 3, question 483): an n-slot block stored through an `int **` alias into an owning MEMBER (`pp = &s.q`) reaches no value row at the store (as built after session 1), so each CONSUMER reports it, and this is the RETURN of it under an uncounted `ensures owns_block`: the return states `len == 1` as a user row ("returns `s.q`, which may be an array of objects, where its contract promises one object"): `permission` at the return, one error
// Pre-registered from record 0065 items 17 and 18, before any run; one error at the marked line; UNSURE: permission vs postcondition at the return (as heap_array_return_one_object.c), and whether returning an owning member of the local structure adds a row of its own; a test that VERIFIES is a STOP to report at once (an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

int *member_return(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return NULL;
  }
  struct buf s = {NULL, 0};
  int **pp = &s.q;
  *pp = p;
  return s.q;  // <- here
}
