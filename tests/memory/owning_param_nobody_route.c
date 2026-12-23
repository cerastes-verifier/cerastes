// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: where a cell (the owning int ** parameter) covers beside a structure with two leaves of the result's type, the clause of *r names *r and not the structure's last leaf, so a caller frees *q wherever q points (the contract ties s->k to its old value, unlike Audit A's probes z1 and z2, so that v.k is known after the call and each twin fails for one cause)
// Pre-registered from record 0055 item 3, "The read of a covered place" (Audit A, finding 1) before any run with the fix: verified; on frozen/a1 a false invalid-free at the free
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
  free(*q);
}
