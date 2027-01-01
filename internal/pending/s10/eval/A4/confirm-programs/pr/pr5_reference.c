#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int cnt(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + cnt(n->next));
}
// a list of at most two nodes
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cnt(n->next) < 2);
}
// the bound is not asked
void push_bad(struct node **h, int v)
    CERASTES_REQUIRES(cerastes_owns(*h) && nodes(*h))
    CERASTES_ENSURES(cerastes_owns(*h) && nodes(*h))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = *h;
  m->value = v;
  CERASTES_FOLD(nodes(m));
  *h = m;
}
void push_ok(struct node **h, int v)
    CERASTES_REQUIRES(cerastes_owns(*h) && nodes(*h) && cnt(*h) < 2)
    CERASTES_ENSURES(cerastes_owns(*h) && nodes(*h) && cnt(*h) == cerastes_old_value(cnt(*h)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = *h;
  m->value = v;
  CERASTES_FOLD(nodes(m));
  *h = m;
}
// a third node where two are allowed
void third_bad(struct node **h)
    CERASTES_REQUIRES(cerastes_owns(*h) && nodes(*h) && cnt(*h) == 0)
    CERASTES_ENSURES(cerastes_owns(*h) && nodes(*h))
{
  push_ok(h, 1);
  push_ok(h, 2);
  push_ok(h, 3);
}
// the list is dropped and an empty one stands for it
void drop_bad(struct node **h)
    CERASTES_REQUIRES(cerastes_owns(*h) && nodes(*h))
    CERASTES_ENSURES(cerastes_owns(*h) && nodes(*h))
{
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  *h = e;
}
int main(void)
{
  return 0;
}
