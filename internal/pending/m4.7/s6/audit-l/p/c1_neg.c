// attack 3, negatives: two different predicates; every line marked F must be reported; nothing else
#include "base.h"

void keep2(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b))
{
  (void)a;
  (void)b;
}

void same_nonnull(void)
{
  struct node *e = nodes_nil();
  struct node *x = nodes_cons(e, 1);
  keep2(x, x); /*F permission*/
  nodes_dispose(x);
}

void same_unknown(struct node *x)
    CERASTES_REQUIRES(nodes(x))
    CERASTES_ENSURES(nodes(x))
{
  keep2(x, x); /*F permission*/
}

void same_unknown_both(struct node *x, struct node *y)
    CERASTES_REQUIRES(nodes(x) && marks(y))
    CERASTES_ENSURES(nodes(x) && marks(y))
{
  keep2(x, x); /*F permission*/
}

void holds_one(void)
{
  struct node *a = nodes_nil();
  keep2(a, a); /*F permission*/
  CERASTES_UNFOLD(nodes(a));
}

void false_start(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b))
{
  CERASTES_CHECK(false); /*F check*/
}

void false_same(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b) && a == b)
    CERASTES_ENSURES(nodes(a) && marks(b))
{
  CERASTES_CHECK(a == NULL);
  CERASTES_CHECK(false); /*F check*/
}

void extra_unit(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b))
{
  (void)a;
  (void)b;
  CERASTES_FOLD(marks(NULL));
} /*F leak*/

struct node *ret_same(struct node *m)
    CERASTES_REQUIRES(nodes(m))
    CERASTES_ENSURES(r, nodes(m) && marks(r))
{
  return m; /*F permission*/
}
