// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 5 and F2 (the program of the retired pin negative/own_list_reject_instance_over_result.c, whose form now verifies): `r == NULL || cerastes_owns_block(r)` over the result of a function that returns NULL (the fold on demand over a null result makes the empty instance); the caller receives the empty list and disposes it
// Pre-registered from record 0073 item 5 and F2, before any run; verifies in both modes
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

struct node *no_list(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return NULL;
}

int main(void)
{
  struct node *l = no_list();
  nodes_dispose(l);
  return 0;
}
