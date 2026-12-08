// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_check.c
// Pins: 0071 item 6, a `check` that is false for some value: `CERASTES_CHECK(n->value == 0)` reads the node's cell (the unfold ran) and fails for its own reason: one `check` error, not a `permission` one (which would mean no `unfold` was inserted)
// Pre-registered from record 0071 item 6, before any run; one error: `check` at the `check`
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_check(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
  CERASTES_CHECK(n->value == 0);  // <- here
}

void stack_check(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h == NULL) {
    abort();
  }
  CERASTES_CHECK(INT_MIN <= h->value && h->value <= INT_MAX);
}
