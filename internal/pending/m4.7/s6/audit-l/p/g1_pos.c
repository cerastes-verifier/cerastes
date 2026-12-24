#include "base.h"
void push_all(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(*a) < 1000 && nodes_count(m) < 1000)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes_count(*a) == cerastes_old_value(nodes_count(*a)) + cerastes_old_value(nodes_count(m)))
    CERASTES_DECREASES(nodes_count(m))
{
  CERASTES_UNFOLD(nodes(m));
  if (m != NULL) {
    struct node *rest = m->next;
    struct node *first = *a;
    m->next = first;
    CERASTES_FOLD(nodes(m));
    *a = m;
    push_all(a, rest);
  }
}

void take(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) < 10 && nodes_count(*a) < 10)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) == cerastes_old_value(nodes_count(m)) && nodes_count(*a) == cerastes_old_value(nodes_count(*a)))
{
  (void)a;
  (void)m;
}

void use(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *e = nodes_nil();
  struct node *m = nodes_cons(e, 1);
  take(&x, m);
  push_all(&x, m);
  nodes_dispose(x);
}

void use_both_empty(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *m = nodes_nil();
  take(&x, m);
  push_all(&x, m);
  nodes_dispose(x);
}
