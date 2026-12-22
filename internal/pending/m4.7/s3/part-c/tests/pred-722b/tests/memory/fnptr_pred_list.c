// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (question 722, the owner's (b)): a recursive predicate with a nested instance and a value clause over its own member: push folds it, fire unfolds and calls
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

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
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
  n->cb = inc;
  CERASTES_FOLD(nodes(n));
  return n;
}

int fire_first(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head))
{
  if (head == NULL) {
    return x;
  }
  CERASTES_UNFOLD(nodes(head));
  int r = head->cb(x);
  CERASTES_FOLD(nodes(head));
  return r;
}
