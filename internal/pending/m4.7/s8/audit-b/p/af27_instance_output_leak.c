#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct node {
  struct node *next;
  int value;
};
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
struct node *obtain(void) CERASTES_ENSURES(r, nodes(r) && r != NULL);
void keep(struct node *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void lose(struct node *n) CERASTES_REQUIRES(nodes(n));
void where(void)
{
  static struct node s;
  keep(&s);
  struct node *g = obtain();
  s.value = 3;
  CERASTES_UNFOLD(nodes(g));
  g->value = 5;
  CERASTES_CHECK(s.value == 3);
  CERASTES_FOLD(nodes(g));
  lose(g);
}
