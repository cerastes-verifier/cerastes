// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, a `check`: `CERASTES_CHECK(INT_MIN <= n->value && n->value <= INT_MAX)` over a parameter and over a local: the `unfold` is inserted before the `check`, whose condition reads the node's cell (a value the contract cannot name: item 4's listed limit); the check is true for any int
// Pre-registered from record 0071 items 5, 6 and 8, before any run; verifies in both modes once Part B builds item 6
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
  CERASTES_CHECK(INT_MIN <= n->value && n->value <= INT_MAX);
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
