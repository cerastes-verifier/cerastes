// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 5 and 7: a walk to the last node with `for (;;)` and `break`, then a write into the last node; the list is given back after the last statement that uses the cursor
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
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
  c->next = m;
}

int main(void)
{
  struct node *a = node_new(1);
  struct node *b = node_new(2);
  nodes_append(a, b);
  nodes_dispose(a);
  return 0;
}
