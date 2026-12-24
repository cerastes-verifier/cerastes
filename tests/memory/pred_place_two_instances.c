// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 22 (the forms of the retired `pred_place_reject_second_instance.c`): two places, a place and a parameter in either order, each handing both instances back
// Pre-registered from record 0076 item 22 and Part L's build reports, before any verifier run of it (the encoder alone had read it); the program was corrected after its first run (question 160), its expectation unchanged
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

void two_places(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b) && nodes(*a) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b) && nodes(*a) && nodes(*b))
{
  (void)a;
  (void)b;
}

void place_and_parameter(struct node **n, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes(m))
{
  (void)n;
  (void)m;
}

void parameter_first(struct node **n, struct node *m)
    CERASTES_REQUIRES(nodes(m) && cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(nodes(m) && cerastes_owns(*n) && nodes(*n))
{
  (void)n;
  (void)m;
}

int main(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *y = NULL;
  CERASTES_FOLD(nodes(y));
  two_places(&x, &y);
  place_and_parameter(&x, y);
  parameter_first(&x, y);
  nodes_dispose(x);
  nodes_dispose(y);
  return 0;
}
