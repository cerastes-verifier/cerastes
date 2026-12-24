// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_via_loop_value_before.c
// Pins: LISTED LIMIT (0073 item 18): a chain that starts at a holder is not opened inside a loop
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int sum_head(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    v = s->head->value;  // <- here
    i = i + 1;
  }
  return v;
}
