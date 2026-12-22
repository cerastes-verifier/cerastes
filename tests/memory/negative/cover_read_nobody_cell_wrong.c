// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/cover_read_nobody_cell.c
// Pins: the fact of *r says nothing about the structure's last leaf v.b. This wrong program VERIFIES on the base (and on frozen/a1): the read of *r was routed to the last leaf where the cell covers
// Pre-registered from record 0055 item 3, "The read of a covered place" (the same holds for every read of *r in the ensures) before any run with the fix: check at the check
#include <cerastes.h>
#include <stdlib.h>

struct two {
  int a;
  int b;
};

int *make(CERASTES_OWNING int *p, CERASTES_OWNING struct two *s)
    CERASTES_REQUIRES(p != NULL && s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

void use(void)
{
  int c = 0;
  struct two v = {0, 0};
  int *q = make(&c, &v);
  if (q == &c) {
    CERASTES_CHECK(v.b == 5);  // <- here
  }
}
