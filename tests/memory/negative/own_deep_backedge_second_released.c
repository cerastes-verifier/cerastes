// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/own_list_loop_backedge_two_deep_missing.c
// Pins: 0073 item 17 at a back edge: on one path the second node `k` is handed to `list_release`, `n->next` dangles: the back edge's nested fold of `k` below `n` cannot take `k`'s block
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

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

void nodes_dispose_poke(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      struct node *k = n->next;
      if (k != NULL) {
        int v = k->value;
        if (v < 0) {
          list_release(k);
        }
      }
    }
  }  // <- here
}
