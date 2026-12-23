// expect: error fold @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_list.c
// Pins: record 0076 item 9 (question 722, the owner's (b)): the recursive predicate's clause over its own member at `fold`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int (*cb)(int);
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && n->cb != NULL);
}

struct node *push(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = head;
  n->cb = NULL;
  CERASTES_FOLD(nodes(n));  // <- here
  return n;
}
