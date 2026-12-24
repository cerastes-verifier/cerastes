// expect: error permission @ L51
// mode: c23, c++20
// twin: tests/memory/own_via_switch_loop_open.c
// Pins: LISTED LIMIT (question 1207): a `switch` in a loop over a node that the invariant does not hold and that is closed when the loop begins is not opened
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int first(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return 0;
  }
  return n->value;
}

int count_one(int k)
    CERASTES_REQUIRES(0 <= k)
    CERASTES_ENSURES(r, 0 <= r)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 1;
  first(n);
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    switch (n->value) {  // <- here
      case 1:
        c = 1;
        break;
      default:
        c = 0;
        break;
    }
    i = i + 1;
  }
  nodes_dispose(n);
  return c;
}
