// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 (C2): a call hands over a stack with two open nodes and a block of its own: the separation rows of every level pass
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

void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  (void)s;
  (void)n;
}

void list_release(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *h = s->head;
  struct node *m = h->next;
  if (m != NULL) {
    m->value = 1;
  }
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = NULL;
  x->value = 2;
  both(s, x);
  list_release(x);
}
