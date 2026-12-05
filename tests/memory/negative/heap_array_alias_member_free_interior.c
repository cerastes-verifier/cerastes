// expect: error invalid-free @ L26
// mode: c23, c++20
// twin: tests/memory/ptr_step_owner_alias.c
// Pins: 0065 items 17 and 18 (the alias path, audit round B finding 3, question 483): an n-slot block stored through an `int **` alias into an owning MEMBER (`pp = &s.q`) reaches no value row at the store (as built after session 1), so each CONSUMER reports it, and this is the free of an INTERIOR value stored that way (`*pp = p + 1`): `invalid-free` at the `free` (the pointer is not the start of an allocation: free's offset row), one error
// Pre-registered from record 0065 items 17 and 18, before any run; one error at the marked line; UNSURE: the failed offset row ends the path (no `leak` beside it), as ptr_step_owner_alias_wrong.c's x9; a test that VERIFIES is a STOP to report at once (an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

int member_free_interior(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  struct buf s = {NULL, 0};
  int **pp = &s.q;
  *pp = p + 1;
  free(s.q);  // <- here
  return 0;
}
