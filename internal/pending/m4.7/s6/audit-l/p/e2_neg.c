#include "base.h"
void keep_mp(struct node *m, struct node **a)
    CERASTES_REQUIRES(nodes(m) && cerastes_owns(*a) && nodes(*a))
    CERASTES_ENSURES(nodes(m) && cerastes_owns(*a) && nodes(*a))
{
  (void)a;
  (void)m;
}

struct holder {
  struct node *a;
  struct node *b;
};

void swap2(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  struct node *t = *a;
  *a = *b;
  *b = t;
}

void cross_mp(void)
{
  struct node *e = nodes_nil();
  struct node *n = nodes_cons(e, 1);
  CERASTES_UNFOLD(nodes(n));
  keep_mp(n, &n->next); /*F permission*/
  CERASTES_FOLD(nodes(n));
  nodes_dispose(n);
}

void fields_one_list(struct holder *h)
    CERASTES_REQUIRES(h != NULL)
{
  struct holder *g = (struct holder *)malloc(sizeof(struct holder));
  if (g == NULL) {
    abort();
  }
  (void)h;
  struct node *e = nodes_nil();
  struct node *l = nodes_cons(e, 1);
  g->a = l;
  g->b = l;
  swap2(&g->a, &g->b); /*F permission*/
  nodes_dispose(l);
  free(g);
}

void fields_same(void)
{
  struct holder *g = (struct holder *)malloc(sizeof(struct holder));
  if (g == NULL) {
    abort();
  }
  g->a = NULL;
  g->b = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
  swap2(&g->a, &g->a); /*F permission*/
  struct node *p = g->a;
  nodes_dispose(p);
  struct node *q = g->b;
  nodes_dispose(q);
  free(g);
}

void after_swap_vac(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(y));
  swap2(&x, &y);
  CERASTES_CHECK(false); /*F check*/
  nodes_dispose(x);
  nodes_dispose(y);
}

void after_swap_three(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(y));
  swap2(&x, &y);
  nodes_dispose(x);
  nodes_dispose(y);
  struct node *z = NULL;
  CERASTES_UNFOLD(nodes(z)); /*F permission: no third unit*/
}
