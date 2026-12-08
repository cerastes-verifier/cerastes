// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8, 11 and 12: `stack_clear` disposes the list `s->head` owns with its loop beside the site over `s`, stores NULL into the owning member afterwards and hands the header back: the `return` folds the null instance for `s->head`, the leak row's exemption is the leaf's value (NULL), and the loop's own null instance at its exit is exempt too
// Pre-registered from record 0071 items 8, 11 and 12, before any run; verifies in both modes once Part C lands (UNSURE: the store `s->head = NULL` over a dangling old value: the value rule of item 7 admits NULL with no row)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_clear(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && s->head == NULL)
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  s->head = NULL;
  return 0;
}
