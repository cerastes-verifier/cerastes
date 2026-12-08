// expect: error permission @ L46
// mode: c23, c++20
// twin: tests/memory/own_list_loop_beside_user_instance.c
// Pins: 0071 'Listed limits' (two empty lists at one call or one return, the pair row's false alarm, as for record 0070) in a loop invariant: the invariants hold a list instance over `n` and a user's instance over `m` (the contract is `items(m)`, the list a fresh local node): the strict pair row `a != b` at the back edge cannot tell the two instances of different predicates apart: `permission` at the body's closing brace ("... they may be for the same object when an iteration ends"), a FALSE ALARM; the user's instance alone verifies (the twin)
// Pre-registered from the orchestrator's decision after report 2, before any rerun; one error: `permission` at the loop body's closing brace (the run of the first draft gave exactly it at L45: the back edge; the entry row passed)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct item {
  struct item *next;
  int x;
};

CERASTES_PREDICATE bool items(struct item *m);

CERASTES_PREDICATE bool items(struct item *m)
{
  return m == NULL || (cerastes_owns_block(m) && items(m->next));
}

void dispose_beside(struct item *m)
    CERASTES_REQUIRES(items(m))
    CERASTES_ENSURES(items(m))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  (void)m;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && items(m))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }  // <- here
}
