#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int head(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && 0 <= head(n->next) && head(n->next) < 2);
}
struct node *push(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n) && 0 <= head(n) && head(n) < 2)
    CERASTES_ENSURES(r, nodes(r) && head(r) == v)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  m->value = v;
  CERASTES_FOLD(nodes(m));
  return m;
}
int pop_index(struct node *n)
    CERASTES_REQUIRES(nodes(n) && head(n) >= 0)
{
  int a[2] = {4, 5};
  int r = 0;
  if (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *m = n->next;
    free(n);
    if (m != NULL) {
      CERASTES_UNFOLD(nodes(m));
      r = a[m->value];
      m->next = m->next;
      struct node *k = m->next;
      free(m);
      (void)k;
      if (k != NULL) {
        abort();
      }
    }
  }
  return r;
}
int main(void)
{
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *a = push(e, 50);
  struct node *b = push(a, 1);
  return pop_index(b);
}
