// expect: error permission @ L29
// expect: error uninitialized @ L29
// mode: c23, c++20
// twin: tests/memory/ptr_step_owner_alias.c
// Pins: 0065 items 17 and 18 (the alias path, audit round B finding 3, question 483): an n-slot block stored through an `int **` alias into an owning MEMBER (`pp = &s.q`) reaches no value row at the store (as built after session 1), so each CONSUMER reports it, and this is the hand-back to an UNCOUNTED `owns_block` callee: the call states `len == 1` as a user row ("passes `s.q`, which may be an array of objects, where one object is owned"): `permission` at the call, one error
// Pre-registered from record 0065 items 17 and 18, before any run; one error at the marked line; UNSURE: that the argument `s.q` is read as the stored value `p` (the owner's value after an alias store) and that the call's `len == 1` row fires for it; a test that VERIFIES is a STOP to report at once (an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void give_one(int *a)
    CERASTES_REQUIRES(cerastes_owns_block(a));

int member_to_callee(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  struct buf s = {NULL, 0};
  int **pp = &s.q;
  *pp = p;
  give_one(s.q);  // <- here
  return 0;
}
