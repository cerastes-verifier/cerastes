// expect: error invalid-free @ L28
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_route.c
// Pins: where q is the caller's own cell c no clause gives the block of the plain member v.k (it still points to the local x), so freeing it is rejected; a clause that names the structure's last leaf there gives it (the contract ties s->k to its old value, unlike Audit A's probes z1 and z2, so that v.k is known after the call and each twin fails for one cause)
// Pre-registered from record 0055 item 3, "The read of a covered place" (Audit A, finding 1) before any run with the fix: invalid-free at free(v.k) only; on frozen/a1 verified (measured by Audit A; the prediction had been invalid-free at free(*q))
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
  int x = 0;
  int *c = NULL;
  struct cell v = {NULL, &x};
  int **q = make(&c, &v);
  free(*q);
  if (q == &c) {
    free(v.k);  // <- here
  }
}
