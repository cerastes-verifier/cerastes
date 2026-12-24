// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: three links in one condition and one return, each prefix opened once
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

int third(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head != NULL && s->head->next != NULL && s->head->next->next != NULL) {
    return s->head->next->next->value;
  }
  return 0;
}
