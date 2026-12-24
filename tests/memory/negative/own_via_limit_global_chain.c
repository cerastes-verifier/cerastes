// expect: error permission @ L54
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: LISTED LIMIT (0073 'Not built'): a chain that starts at a global is not opened
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `permission` at the marked line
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

int first(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return 0;
  }
  return n->value;
}

struct node *g;

int main(void)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  if (a == NULL) {
    abort();
  }
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (b == NULL) {
    abort();
  }
  b->next = NULL;
  b->value = 2;
  a->next = b;
  a->value = 1;
  CERASTES_FOLD(cerastes_owns_block(b));
  first(a);
  g = a;
  int v = g->next->value;  // <- here
  nodes_dispose(a);
  return v;
}
