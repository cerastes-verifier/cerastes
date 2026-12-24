// attack 1, positives: must verify
#include "base.h"

void keep(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}

void both_null(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  keep(a, b);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(b));
}

void same_var_null_two_units(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  keep(a, a);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(b));
}

void null_written_out(void)
{
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
  keep(NULL, NULL);
  struct node *z = NULL;
  CERASTES_UNFOLD(nodes(z));
  CERASTES_UNFOLD(nodes(z));
}

void one_null_each_side(void)
{
  struct node *a = nodes_nil();
  struct node *e = nodes_nil();
  struct node *b = nodes_cons(e, 1);
  keep(a, b);
  keep(b, a);
  CERASTES_UNFOLD(nodes(a));
  nodes_dispose(b);
}

void distinct(void)
{
  struct node *e = nodes_nil();
  struct node *a = nodes_cons(e, 1);
  struct node *f = nodes_nil();
  struct node *b = nodes_cons(f, 2);
  keep(a, b);
  nodes_dispose(a);
  nodes_dispose(b);
}

struct node *companion(struct node *a)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_ENSURES(r, nodes(a) && nodes(r))
{
  (void)a;
  struct node *e = nodes_nil();
  return e;
}

void use_companion(void)
{
  struct node *a = nodes_nil();
  struct node *r = companion(a);
  CERASTES_UNFOLD(nodes(a));
  if (r == NULL) {
    CERASTES_UNFOLD(nodes(r));
  } else {
    nodes_dispose(r);
  }
}
