// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit B's loop note (a `while` with a `switch` inside, refused naming Part C in l/l13.c) and 0071 items 6 and 8: a `switch` inside a list loop whose cases store into the node (`n->value = ...`: each case's first use of `n` gets the inserted `unfold`, item 6, in a `switch` body); both cases leave the value 1, the `check` after the switch reads it (the unfold guard stands before the `check` too), and the back edge folds on demand whichever path opened the node
// Pre-registered from record 0071 items 6 and 8 (own_list_unfold_switch_body.c is the straight-line case), before any run; verifies in both modes once Part C lands (UNSURE: the open node on one path and the closed on the other join at the switch's end, then the loop body goes on)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void dispose_checked(struct node *n, int c)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    switch (c) {
      case 0:
        n->value = 1;
        break;
      default:
        n->value = 1;
        break;
    }
    CERASTES_CHECK(n->value == 1);
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
