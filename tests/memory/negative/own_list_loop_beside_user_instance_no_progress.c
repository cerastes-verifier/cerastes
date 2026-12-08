// expect: error termination @ L42
// mode: c23, c++20
// twin: tests/memory/own_list_loop_beside_user_instance.c
// Pins: 0071 item 10: the list loop beside a user's instance (as the limit pin own_list_limit_loop_list_beside_user_instance.c) whose body leaves `n` where it is: the implied measure is the LIST instance, not the user's `items(m)`: `termination` at the loop keyword (the pair row holds here: `n` is unchanged, so no `permission`)
// Pre-registered from record 0071 item 10, before any run; one error: `termination` at the `while` (passed on the first run at the then L41)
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
  while (n != NULL) {  // <- here
    n->value = 0;
  }
}
