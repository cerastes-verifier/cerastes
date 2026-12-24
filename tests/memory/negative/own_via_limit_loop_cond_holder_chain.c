// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: LISTED LIMIT (0073 item 18): a chain that starts at a holder in a loop's condition is not opened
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

int wait_head(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1 && s->head->value == 0) {  // <- here
    i = 1;
  }
  return i;
}
