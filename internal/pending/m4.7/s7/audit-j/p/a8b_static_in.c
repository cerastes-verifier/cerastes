#include "j.h"
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int s2(struct on *o)
    CERASTES_REQUIRES(o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  static int cnt;
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    int *p = &cnt;
    *p = 3;
    int *g = get();
    *g = 5;
    o->next->next->value = *p;
    CERASTES_CHECK(o->next->next->value == 3);
  }
  return cnt;
}
int main(void)
{
  struct on *c1 = on_new(1, NULL);
  struct on *c2 = on_new(2, c1);
  struct on *c3 = on_new(3, c2);
  s2(c3);
  on_free(c3);
  return 0;
}
