// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: R3: the clause on a kept walk of a list owned through `owning` members (K1 takes no clause)
// Pre-registered from record 0077 item 11 and the reader's forms (edg-backend-b/keeps-forms.md, S14 Commit 2b), before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_zero(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_KEEPS()  // <- here
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
}
