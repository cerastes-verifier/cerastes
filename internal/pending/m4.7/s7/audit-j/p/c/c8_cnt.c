#include "j.h"

int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int s2(void)
{
  static int cnt;
  cnt = 3;
  int t = 0;
  struct on *o = mk3();
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    int *g = get();
    *g = 5;
    o->next->next->value = cnt;
    CERASTES_CHECK(o->next->next->value == 3);
    t = cnt;
  }
  on_free(o);
  return t;
}
int main(void)
{
  return s2();
}
