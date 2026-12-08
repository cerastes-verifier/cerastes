// expect: error termination @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_loop_nested_outer_holds.c
// Pins: 0071 item 10 nested: the same outer loop without its `decreases`: it holds exactly one list instance, so the measure is implied (`decreases P(n)`), and an iteration that disposes the list leaves a null instance made afresh, not nested in the old: `termination` at the outer loop's keyword
// Pre-registered from record 0071 item 10, before any run; one error: `termination` at the outer `while` (UNSURE: that the inner loop adds nothing)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_k(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= k)
  while (i < k) {  // <- here
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      struct node *next = n->next;
      free(n);
      n = next;
    }
    i++;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *rest = n->next;
    free(n);
    n = rest;
  }
}
