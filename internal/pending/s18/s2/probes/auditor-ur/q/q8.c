#include <cerastes.h>
#include <stdlib.h>
struct quad {
  CERASTES_OWNING struct quad *a;
  CERASTES_OWNING struct quad *b;
  CERASTES_OWNING struct quad *c;
  CERASTES_OWNING struct quad *d;
  int value;
};
void eat(struct quad *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  abort();
}
void cap(struct quad *t, int have)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  struct quad *u = t->a;
  if (u == NULL) {
    abort();
  }
  u->value = 1;
  struct quad *n = (struct quad *)malloc(sizeof(struct quad));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->a = NULL;
  }
  int v = have && n->a != NULL && n->a->value > 0;
  free(n);
  eat(t);
}
