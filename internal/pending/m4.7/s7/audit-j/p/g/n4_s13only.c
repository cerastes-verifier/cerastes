#include "j.h"
int g(struct on *o)
    CERASTES_REQUIRES(o == NULL || cerastes_owns_block(o))
{
  int t = 0;
  CERASTES_INVARIANT((o == NULL || cerastes_owns_block(o)) && 0 <= t && t <= 1)
  while (o != NULL) {
    if (o->next != NULL && o->next->next != NULL) {
      o->next->next->value = 9;
    }
    struct on *next = o->next;
    free(o);
    o = next;
  }
  return t;
}
int main(void)
{
  struct on *a = mk3();
  int r = g(a);
  return r;
}
