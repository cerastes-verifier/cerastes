// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 'Loops' (Audit CL re-read, e4): the hand-over inside a loop followed by a `return` out of the loop: the `return` leaves the predicate loop and meets the function's end rows with the list handed over (nothing held), the `if`'s other path reaches the back edge as before
// Pre-registered from record 0071 item 8 and the re-read's e4_handover_then_return.c (verified), before any run in the tests tree; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void f(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct node *m = NULL;
    if (i == 1) {
      consume(m);
      return;
    }
    i++;
  }
}
