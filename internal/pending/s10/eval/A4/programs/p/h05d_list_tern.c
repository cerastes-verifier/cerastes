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

struct node *one(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 1;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(n));
  return n;
}

struct node *pick(struct node *a, struct node *b, int first)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(r, nodes(r))
{
  if (first) {
    return a;
  }
  return b;
}

int main(void)
{
  struct node *a = one();
  struct node *b = one();
  struct node *c = pick(a, b, 1);
  CERASTES_UNFOLD(nodes(c));
  if (c != NULL) {
    struct node *t = c->next;
    free(c);
    CERASTES_UNFOLD(nodes(t));
    (void)t;
  }
  return 0;
}
