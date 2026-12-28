#include <cerastes.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

CERASTES_PREDICATE bool list(struct node *n)
{
  return n == 0 || (cerastes_owns_block(n) && list(n->next));
}

struct node *cons(int v, struct node *t)
    CERASTES_REQUIRES(list(t))
    CERASTES_ENSURES(r, list(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == 0)
    return t;
  n->value = v;
  n->next = t;
  CERASTES_FOLD(list(n));
  return n;
}

int head(struct node *n)
    CERASTES_REQUIRES(list(n) && n != 0)
    CERASTES_ENSURES(list(n))
{
  CERASTES_UNFOLD(list(n));
  int v = n->value;
  CERASTES_FOLD(list(n));
  return v;
}

struct node *pop(struct node *n)
    CERASTES_REQUIRES(list(n) && n != 0)
    CERASTES_ENSURES(r, list(r))
{
  CERASTES_UNFOLD(list(n));
  struct node *t = n->next;
  free(n);
  return t;
}

void head_owns(struct node *n)
    CERASTES_REQUIRES(list(n) && n != 0)
{
  CERASTES_UNFOLD(list(n));
  n->value = 5;
  CERASTES_FOLD(list(n));
}
