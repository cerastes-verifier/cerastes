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
    switch (o->next->next->value) {
      case 1:
        t = cnt;
        break;
      default:
        o->next->next = NULL;
        break;
    }
    int *g = get();
    *g = 5;
  }
  on_free(o);
  return t;
}
int main(void)
{
  return s2();
}
