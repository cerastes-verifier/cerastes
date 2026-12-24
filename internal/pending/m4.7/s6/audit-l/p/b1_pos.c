// attack 4, positives over places: must verify
#include "base.h"

struct holder {
  struct node *a;
  struct node *b;
  int tag;
};

void swap2(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  struct node *t = *a;
  *a = *b;
  *b = t;
}

void keep_pm(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  (void)a;
  (void)m;
}

void keep_mp(struct node *m, struct node **a)
    CERASTES_REQUIRES(nodes(m) && cerastes_owns(*a) && nodes(*a))
    CERASTES_ENSURES(nodes(m) && cerastes_owns(*a) && nodes(*a))
{
  (void)a;
  (void)m;
}

void locals_both_empty(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(y));
  swap2(&x, &y);
  nodes_dispose(x);
  nodes_dispose(y);
}

void locals_mixed(void)
{
  struct node *e = nodes_nil();
  struct node *x = nodes_cons(e, 1);
  struct node *y = NULL;
  CERASTES_FOLD(nodes(y));
  swap2(&x, &y);
  swap2(&y, &x);
  nodes_dispose(x);
  nodes_dispose(y);
}

void fields(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->a = NULL;
  h->b = NULL;
  h->tag = 1;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
  swap2(&h->a, &h->b);
  struct node *p = h->a;
  struct node *q = h->b;
  nodes_dispose(p);
  nodes_dispose(q);
  free(h);
}

void place_and_plain(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *m = nodes_nil();
  keep_pm(&x, m);
  keep_mp(m, &x);
  nodes_dispose(x);
  nodes_dispose(m);
}

void place_and_its_own_value_two_units(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(x));
  keep_pm(&x, x);
  nodes_dispose(x);
  struct node *z = NULL;
  CERASTES_UNFOLD(nodes(z));
}

