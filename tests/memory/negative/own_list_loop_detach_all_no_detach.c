// expect: error lifetime @ L39
// mode: c23, c++20
// twin: tests/memory/own_list_loop_detach_all.c
// Pins: 0073 item 14 and S59 (l) `node_site_loop_fail`: the same without `n->next = NULL`: `node_free`'s site closure takes the tail (the instance over `n->next`), and the back edge's fold on demand over `n = next` finds it gone: S59's row, the liveness use of `next` in `n = next`: one error at that statement
// Pre-registered from record 0073 item 14, before any run; one error (UNSURE: the category, `lifetime` or `permission`, and that the leak row at the back edge adds nothing)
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

void node_free(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
{
  struct node *next = n->next;
  nodes_dispose(next);
  free(n);
}

void detach_all(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    node_free(n);
    n = next;  // <- here
  }
}
