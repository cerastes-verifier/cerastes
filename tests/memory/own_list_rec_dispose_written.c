// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 10 and F2 (the program of the retired pin negative/own_list_reject_measure_function.c, whose form now verifies): a FUNCTION's `decreases` over a list, written, over the parameter whose instance the `requires` holds
// Pre-registered from record 0073 item 10 and F2, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_rec(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return;
  }
  struct node *next = n->next;
  free(n);
  nodes_dispose_rec(next);
}
