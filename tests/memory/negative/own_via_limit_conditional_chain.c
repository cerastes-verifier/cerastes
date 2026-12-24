// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: LISTED LIMIT (0073 'Not built'): a chain through a conditional expression is not opened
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

int head_value(struct stack *s, int c)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int v = (c ? s->head : s->head)->value;  // <- here
  return v + 0 * c;
}
