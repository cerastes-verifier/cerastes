// expect: error lifetime @ L53
// expect: error permission @ L53
// expect: error permission @ L59
// mode: c23, c++20
// twin: tests/memory/own_walk_append_then_loop.c
// Pins: 0077 item 7: the give-back stands behind a later loop that uses the cursor, so its rows are reported at that loop's closing brace
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; first-run correction (question 160): item 8 (`lifetime` at the copy of the lent head), the store's own `permission` row, and item 7's give-back row at the later loop's closing brace
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *node_new(int value)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = value;
  return n;
}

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

int nodes_append(struct node *n, struct node *m)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)) && (m == NULL || cerastes_owns_block(m)))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *c = n;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    struct node *next = c->next;
    if (next == NULL) {
      break;
    }
    c = next;
  }
  nodes_dispose(m);
  c->next = n;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  while (k < 2 && c != NULL) {
    k++;
  }  // <- here
  return k;
}
