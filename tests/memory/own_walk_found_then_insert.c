// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 8: the mended form of a search followed by an insert: the answer is taken from the cursor before the `if`, so the list is given back before the insert
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = s->head;
  m->value = k;
  s->head = m;
}

void stack_add_missing(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *p = s->head;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value == k) {
      break;
    }
    p = p->next;
  }
  bool found = p != NULL;
  if (!found) {
    stack_push(s, k);
  }
}
