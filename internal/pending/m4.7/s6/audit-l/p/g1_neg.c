#include "base.h"
void push_all_wrong_count(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(*a) < 1000 && nodes_count(m) < 1000)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes_count(*a) == cerastes_old_value(nodes_count(*a)))
    CERASTES_DECREASES(nodes_count(m))
{
  CERASTES_UNFOLD(nodes(m));
  if (m != NULL) {
    struct node *rest = m->next;
    struct node *first = *a;
    m->next = first;
    CERASTES_FOLD(nodes(m));
    *a = m;
    push_all_wrong_count(a, rest);
  }
} /*F postcondition*/

void push_all_keeps_m(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a))
{
  (void)a;
  (void)m;
} /*F leak*/

void take_claims_m_grew(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) < 10 && nodes_count(*a) < 10)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) == cerastes_old_value(nodes_count(*a)))
{
  (void)a;
  (void)m;
} /*F postcondition*/

void take_claims_a_is_m(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) < 10 && nodes_count(*a) < 10)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(*a) == cerastes_old_value(nodes_count(m)))
{
  (void)a;
  (void)m;
} /*F postcondition*/

void take_ok(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) < 10 && nodes_count(*a) < 10)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) == cerastes_old_value(nodes_count(m)) && nodes_count(*a) == cerastes_old_value(nodes_count(*a)))
{
  (void)a;
  (void)m;
}

void use_wrong(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *e = nodes_nil();
  struct node *m = nodes_cons(e, 1);
  take_ok(&x, m);
  CERASTES_CHECK(nodes_count(m) == 0); /*F check*/
  nodes_dispose(m);
  nodes_dispose(x);
}

void use_vac(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *e = nodes_nil();
  struct node *m = nodes_cons(e, 1);
  take_ok(&x, m);
  CERASTES_CHECK(nodes_count(m) == 1);
  CERASTES_CHECK(false); /*F check*/
  nodes_dispose(m);
  nodes_dispose(x);
}

void take_swapped_claim(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) == 1 && nodes_count(*a) == 0)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m) && nodes_count(m) == 0)
{
  (void)a;
  (void)m;
} /*F postcondition*/
