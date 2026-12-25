// expect: error lifetime @ L53
// expect: error permission @ L53
// expect: error permission @ L53
// mode: c23, c++20
// twin: tests/memory/own_walk_append.c
// Pins: 0077 item 7: the last node is linked back to the head after the walk; the fold of the cursor node needs the lent list
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 7: the rows stand at the statement the give-back stands behind (a loop: its closing brace), at a jump at the jump; first-run correction (question 160): item 8 makes copying a pointer to a passed node `lifetime`, and the store of it has its own `permission` row beside the give-back's: three errors at the store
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

void nodes_append(struct node *n, struct node *m)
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
  c->next = n;  // <- here
}

int main(void)
{
  struct node *a = node_new(1);
  struct node *b = node_new(2);
  nodes_append(a, b);
  nodes_dispose(a);
  return 0;
}
