// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 at a call: a chain of three new nodes built in `main` with no written fold: the depth is three
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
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
  a->value = 1;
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
  nodes_dispose(c);
  return 0;
}
