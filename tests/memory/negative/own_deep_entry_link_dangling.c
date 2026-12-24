// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_loop_entry_two_deep.c
// Pins: 0073 item 17 at a loop's entry: the third node is freed, so the SECOND node's link dangles: the entry's nested fold below `m` cannot take `k`'s block: `permission` at the invariant
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_second_then_dispose(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *m = n->next;
  int v = 0;
  if (m != NULL) {
    v = m->value;
    struct node *k = m->next;
    if (k != NULL && k->next == NULL) {
      free(k);
    }
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))  // <- here
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return v;
}
