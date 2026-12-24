// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17, the opener by a block site in `requires`: the parameter `n` is never dereferenced; the fold on demand closes it below the new head
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void push_onto_new_head(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL && cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) {
    abort();
  }
  h->next = n;
  h->value = 0;
  s->head = h;
}
