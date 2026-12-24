#include "j.h"
struct pn {
  CERASTES_OWNING struct pn *next;
  int *where;
};
struct pn *mkp(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
void pfree(struct pn *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n));

int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int s2(void)
{
  static int cnt;
  cnt = 3;
  int t = 0;
  struct pn *o = mkp();
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    int *p = &cnt;
    *p = 3;
    int *q = o->next->next->where;
    int *g = get();
    *g = 5;
    if (q == p) {
      CERASTES_CHECK(cnt == 3);
    }
  }
  pfree(o);
  return t;
}
int main(void)
{
  return s2();
}
