// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_route.c
// Pins: the cell holds the address of an int instead of an allocation: the clause of *r, read through the cell, is false at the return
// Pre-registered from record 0055 item 3, "The read of a covered place" (Audit A, finding 1) before any run with the fix: permission at return p; on frozen/a1 not predicted (the internal check, by the positive's run)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};
static int x;

int **make(CERASTES_OWNING int **p, int c)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  static struct cell s;
  if (c == 2) {
    s.m = NULL;
    return &s.m;
  }
  *p = &x;
  return p;  // <- here
}
