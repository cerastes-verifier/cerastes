// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6 (S58 (d)'s cell-tested guard): two locals `a` and `b` loaded from `s->head` are one node: `a->value` opens it, `b->value` finds the cell held and opens nothing (a variable-keyed guard would try to unfold twice), and the cell reads agree
// Pre-registered from record 0071 item 6, before any run; verifies in both modes once Part B builds item 6
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_alias(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *a = s->head;
  struct node *b = s->head;
  int x = a->value;
  int y = b->value;
  if (x != y) {
    abort();
  }
  return x;
}
