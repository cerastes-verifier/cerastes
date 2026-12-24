#include "j.h"
int f(void)
{
  struct on *o = mk3();
  struct node *p = NULL;
  CERASTES_FOLD(nodes(p));
  if (o != NULL) {
    int v = o->value;
    CERASTES_CHECK(nodes_count(p) == 0 && o->value == v);
  }
  if (o != NULL && o->next != NULL) {
    struct on *m = o->next;
    m->value = 0;
    CERASTES_CHECK(nodes_count(p) == o->next->value);
  }
  CERASTES_UNFOLD(nodes(p));
  on_free(o);
  return 0;
}
int main(void)
{
  return f();
}
