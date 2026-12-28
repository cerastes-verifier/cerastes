// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two structure types of one layout, one with a `const` member: a clause over the object of one, read under its own type, beside the atom on the other
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

struct mrec {
  int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
CERASTES_PURE bool id_pos(int i, const struct rec *a, int n) { return !(0 <= i && i < n) || a[i].id > 0; }
CERASTES_PURE bool mid_pos(int i, const struct mrec *a, int n) { return !(0 <= i && i < n) || a[i].id > 0; }

int leaf_req(struct rec *p, struct mrec *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(mid_pos, q, 1))
{
  return p->m[0] < q->id ? 0 : 1;
}

int leaf_req2(struct mrec *p, struct rec *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(id_pos, q, 1))
{
  return p->m[0] < q->id ? 0 : 1;
}

int arr_req(struct rec *p, struct mrec *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(pos_at, q->m, 4))
{
  return p->m[0] < q->m[0] ? 0 : 1;
}

int arr_req2(struct mrec *p, struct rec *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(pos_at, q->m, 4))
{
  return p->m[0] < q->m[0] ? 0 : 1;
}
