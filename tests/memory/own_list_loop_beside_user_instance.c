// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 10 and the listed limit own_list_limit_loop_list_beside_user_instance.c's mend: a user's predicate instance ALONE in a loop's invariant in a program that declares a list predicate (the function's whole contract is `items(m)`, the loop counts to 3 and carries it; the local list node is freed before the loop): verifies; the pair of the user's instance and a list instance in one invariant is the limit pin
// Pre-registered from the orchestrator's decision after report 2 (the first draft held the user's instance and the list instance in one invariant and reported the pair row's false alarm), before any rerun; verifies in both modes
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
  free(n);
  int i = 0;
  CERASTES_INVARIANT(items(m) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
