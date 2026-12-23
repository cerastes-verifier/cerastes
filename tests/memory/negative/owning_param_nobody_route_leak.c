// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_route.c
// Pins: the block of *q is the caller's where q is its own cell c: a clause that names the structure's last leaf (v.k, null by the tie) hands over nothing there and this drop verifies (the contract ties s->k to its old value, unlike Audit A's probes z1 and z2, so that v.k is known after the call and each twin fails for one cause)
// Pre-registered from record 0055 item 3, "The read of a covered place" (Audit A, finding 1) before any run with the fix: leak at the closing brace of use; on frozen/a1 predicted verified (the wrong verdict)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING int **p, CERASTES_OWNING struct cell *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s) && s->k == cerastes_old(s->k))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  int *c = NULL;
  struct cell v = {NULL, NULL};
  int **q = make(&c, &v);
  if (q != &c) {
    free(*q);
  }
}  // <- here
