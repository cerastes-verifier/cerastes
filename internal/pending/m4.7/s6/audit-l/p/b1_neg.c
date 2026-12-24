// attack 4, negatives over places: every line marked F must be reported; nothing else
#include "base.h"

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

void same_cell(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  CERASTES_FOLD(nodes(x));
  swap2(&x, &x); /*F permission*/
  nodes_dispose(x);
  struct node *z = NULL;
  CERASTES_UNFOLD(nodes(z));
}

void two_cells_one_list(void)
{
  struct node *e = nodes_nil();
  struct node *l = nodes_cons(e, 1);
  struct node *x = l;
  struct node *y = l;
  swap2(&x, &y); /*F permission*/
  nodes_dispose(l);
}

void two_cells_one_null_unit(void)
{
  struct node *x = NULL;
  struct node *y = NULL;
  CERASTES_FOLD(nodes(x));
  swap2(&x, &y); /*F permission*/
  nodes_dispose(x);
  nodes_dispose(y);
}

void place_and_value_one_unit(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  keep_pm(&x, x); /*F permission*/
  nodes_dispose(x);
  struct node *z = NULL;
  CERASTES_UNFOLD(nodes(z));
}

void place_and_value_nonnull(void)
{
  struct node *e = nodes_nil();
  struct node *x = nodes_cons(e, 1);
  keep_pm(&x, x); /*F permission*/
  nodes_dispose(x);
}

void cross_pm(void)
{
  struct node *e = nodes_nil();
  struct node *n = nodes_cons(e, 1);
  CERASTES_UNFOLD(nodes(n));
  keep_pm(&n->next, n); /*F permission*/
  CERASTES_FOLD(nodes(n));
  nodes_dispose(n);
}

void cross_pp(void)
{
  struct node *e = nodes_nil();
  struct node *n = nodes_cons(e, 1);
  struct node *y = n;
  CERASTES_UNFOLD(nodes(n));
  swap2(&n->next, &y); /*F permission*/
  CERASTES_FOLD(nodes(n));
  nodes_dispose(n);
}

void swap_false_start(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  CERASTES_CHECK(false); /*F check*/
}

void swap_same_false(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && *a == *b)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  struct node *p = *a;
  CERASTES_CHECK(p == NULL);
  CERASTES_CHECK(false); /*F check*/
}

void swap_false_end(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  swap2(a, b);
  swap2(b, a);
  CERASTES_CHECK(false); /*F check*/
}

void swap_drop(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  struct node *t = *a;
  if (t == NULL) {
    CERASTES_UNFOLD(nodes(t));
  }
} /*F permission*/

void swap_extra(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  (void)a;
  (void)b;
  CERASTES_FOLD(nodes(NULL));
} /*F leak*/

void swap_overwrite(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  *a = *b;
} /*F permission and leak*/

void pm_false_same(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && *a == m)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  CERASTES_CHECK(m == NULL);
  CERASTES_CHECK(false); /*F check*/
}

void pm_overwrite_with_m(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  struct node *old = *a;
  *a = m;
  nodes_dispose(old);
} /*F permission: one list is promised twice unless m is null, and then one unit short*/
