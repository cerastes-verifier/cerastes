// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/own_via_cut.c
// Pins: the list below the link is dropped, not moved out and disposed of: `leak`
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `leak` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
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

void cut_third(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL && n->next->next != NULL) {
    n->next->next = NULL;
  }
}  // <- here
