// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: a `check` reads through a chain (the node is opened before it, as before every ghost statement and expression statement)
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int head_twice(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int a = s->head->value;
  CERASTES_CHECK(s->head->value == a);
  return a;
}
