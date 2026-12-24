#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
void nodes_dispose(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n != NULL) { nodes_dispose(n->next); free(n); }
}

// OK a node chain in the first clause of a loop over the list
int d6a(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n == NULL || n->next == NULL) { nodes_dispose(n); return 0; }
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  for (c = n->next->value == 1; n != NULL; ) { struct node *q = n->next; free(n); n = q; }
  return c;
}
// W the same, the second node cut off in the first clause
int d6b(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n == NULL || n->next == NULL) { nodes_dispose(n); return 0; }
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  for (c = n->next->value == 1, n->next = NULL; n != NULL; ) { struct node *q = n->next; free(n); n = q; }
  return c;
}
