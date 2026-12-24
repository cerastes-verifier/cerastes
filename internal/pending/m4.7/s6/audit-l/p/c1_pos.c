// attack 3, positives: two different predicates
#include "base.h"

void keep2(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b))
{
  (void)a;
  (void)b;
}

void both_null(void)
{
  struct node *a = nodes_nil();
  struct node *b = marks_nil();
  keep2(a, b);
  keep2(a, a);
  keep2(NULL, NULL);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(marks(b));
}

struct node *one_null(void)
    CERASTES_ENSURES(r, marks(r))
{
  struct node *a = nodes_nil();
  struct node *e = marks_nil();
  struct node *b = marks_cons(e, 1);
  keep2(a, b);
  CERASTES_UNFOLD(nodes(a));
  return b;
}
