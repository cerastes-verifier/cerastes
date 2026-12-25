// expect: error postcondition @ L31
// mode: c23, c++20
// twin: tests/memory/own_walk_holder_count.c
// Pins: 0077 item 8: after the give-back the function's `ensures` is checked: a count that is claimed to be zero
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_len(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && r == 0)
{
  int k = 0;
  struct node *n = s->head;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= k)
  while (n != NULL) {
    if (k < 1000) {
      k++;
    }
    n = n->next;
  }
  return k;  // <- here
}
