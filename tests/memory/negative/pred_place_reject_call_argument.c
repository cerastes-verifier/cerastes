// expect: rejected cerastes-unsupported_expression @ L53
// expect: rejected cerastes-unsupported_expression @ L60
// expect: rejected cerastes-unsupported_expression @ L69
// mode: c23, c++20
// twin: tests/memory/pred_place_passed_on.c
// Pins: N4: the argument is a pointer variable or `&v->m` with `v` an unmarked variable whose address is not taken: `&(*n)->next`, a member of a member (`&w->inner.head`), a variable whose address is taken
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
// Corrected (question 160): the C++ front end warns that `pv` is set and never used (`(void)pv` is no use to it)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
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

struct wrap {
  struct holder inner;
};

void keep(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

void through_load(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && *n != NULL)
    CERASTES_ENSURES(cerastes_owns(*n))
{
  keep(&(*n)->next);  // <- here
}

void nested(struct wrap *w)
    CERASTES_REQUIRES(cerastes_owns(w->inner.head))
    CERASTES_ENSURES(cerastes_owns(w->inner.head))
{
  keep(&w->inner.head);  // <- here
}

void taken(struct holder *v)
    CERASTES_REQUIRES(cerastes_owns(v->head))
    CERASTES_ENSURES(cerastes_owns(v->head))
{
  struct holder **pv = &v;
  (void)(pv != NULL);
  keep(&v->head);  // <- here
}
