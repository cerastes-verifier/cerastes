// expect: verified
// expect: native-ok
// mode: c23, c++20
// A list owned through its `next` member: built, borrowed and released one node at a time.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int list_first(struct node *n, int otherwise)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return otherwise;
  }
  return n->value;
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
  CERASTES_FOLD(cerastes_owns_block(a));
  list_first(b, 0);
  nodes_dispose(b);
  return 0;
}
// end::source[]
