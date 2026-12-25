// expect: error permission @ L56
// mode: c23, c++20
// twin: tests/memory/own_walk_append.c
// Pins: 0077 item 7: a new last node whose value was never written is linked in after the walk: the give-back's rows are `permission`, not `uninitialized`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; the category follows item 7 (all of the give-back's rows are `permission`)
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
  struct node *r = (struct node *)malloc(sizeof(struct node));
  if (r == NULL) {
    abort();
  }
  r->next = NULL;
  c->next = r;  // <- here
}

int main(void)
{
  struct node *a = node_new(1);
  struct node *b = node_new(2);
  nodes_append(a, b);
  nodes_dispose(a);
  return 0;
}
