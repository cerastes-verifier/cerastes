// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8 and 9 (question 563): the same hand-over through a written `CERASTES_FOLD(cerastes_owns_block(n))` of the node over a NULL `next`: a written fold takes the same step as the fold on demand (the null instance below, then the node), and the store `s->head = n` passes the value rule by its second disjunct
// Pre-registered from record 0071 items 8 and 9 (question 563), before any run; verifies in both modes once item 9 is built (Part B, Commit 2: until then the written form is refused with a message naming Part B)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_set_single(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = value;
  CERASTES_FOLD(cerastes_owns_block(n));
  s->head = n;
}
