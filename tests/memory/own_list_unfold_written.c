// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 9: a written `CERASTES_UNFOLD(cerastes_owns_block(n))` before the reads (the inserted `unfold`'s guard sees the open node and does nothing: a statement inserted before the written one's successors never opens twice), a written `CERASTES_FOLD(cerastes_owns_block(n))` after them, and a later read `n->value` (the cell test finds the node closed again: a second inserted `unfold`); the return folds on demand
// Pre-registered from record 0071 items 6 and 9, before any run; verifies in both modes once Part B builds items 6 and 9
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_peek(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_UNFOLD(cerastes_owns_block(n));
  int a = n->value;
  int b = n->value;
  if (a != b) {
    abort();
  }
  CERASTES_FOLD(cerastes_owns_block(n));
  int c = n->value;
  return c;
}
