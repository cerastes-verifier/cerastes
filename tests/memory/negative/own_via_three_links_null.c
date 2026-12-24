// expect: error null-dereference @ L23
// mode: c23, c++20
// twin: tests/memory/own_via_three_links.c
// Pins: 0073 item 18: the test of the third link removed
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `null-dereference` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int third(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head != NULL && s->head->next != NULL) {
    return s->head->next->next->value;  // <- here
  }
  return 0;
}
