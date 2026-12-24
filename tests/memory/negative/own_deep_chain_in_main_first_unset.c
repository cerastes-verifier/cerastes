// expect: error uninitialized @ L44
// mode: c23, c++20
// twin: tests/memory/own_deep_chain_in_main.c
// Pins: the node at the far end of the chain (two nodes below the one handed over) has no value: the value row of the third level
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `uninitialized` at the marked line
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

int main(void)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  if (a == NULL) {
    abort();
  }
  a->next = NULL;
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (b == NULL) {
    abort();
  }
  b->next = a;
  b->value = 2;
  struct node *c = (struct node *)malloc(sizeof(struct node));
  if (c == NULL) {
    abort();
  }
  c->next = b;
  c->value = 3;
  nodes_dispose(c);  // <- here
  return 0;
}
