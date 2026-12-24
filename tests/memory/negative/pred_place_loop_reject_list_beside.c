// expect: rejected cerastes-unsupported_statement @ L47
// mode: c23, c++20
// twin: tests/memory/pred_place_loop_owning_framed.c
// Pins: a list instance of `owning` fields beside the pair over `*m`
// Written for record 0076 item 23 from Audit B2's probe j03 (test-mutator-c)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct item {
  struct item *next;
  int x;
};

CERASTES_PREDICATE bool items(struct item *m);

CERASTES_PURE int items_count(struct item *n)
    CERASTES_REQUIRES(items(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(items(n))
{
  return cerastes_unfolding(items(n), n == NULL ? 0 : 1 + items_count(n->next));
}

CERASTES_PREDICATE bool items(struct item *m)
{
  return m == NULL || (cerastes_owns_block(m) && items(m->next) && items_count(m->next) < INT_MAX);
}

void f(struct item **m)
    CERASTES_REQUIRES(cerastes_owns(*m) && items(*m) && items_count(*m) == 0)
    CERASTES_ENSURES(cerastes_owns(*m) && items(*m))
{
  (void)m;
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && cerastes_owns(*m) && items(*m))
  while (n != NULL) {  // <- here
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int main(void)
{
  return 0;
}
