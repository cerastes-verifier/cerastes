#include "j.h"
struct on *s1(struct on *o)
    CERASTES_REQUIRES(o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  static struct on keep;
  keep.value = 1;
  if (o != NULL && o->next != NULL && o->next->next == NULL) {
    o->next->next = &keep;
  }
  return o;
}
int main(void)
{
  return 0;
}
