// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 5, 10 and 11 for a list node (items 10 and 11 hold for any node): the recursion walks a list by `n->next = nodes_append(n->next, value);` (item 11's store form), its measure implied by the one list instance of the `requires` (the list `n` owns gets shorter at the call), the result's instance handed back at both returns
// Pre-registered from record 0073 items 5, 10 and 11, before any run; verifies in both modes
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

struct node *nodes_append(struct node *n, int value)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  if (n == NULL) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = value;
    return m;
  }
  n->next = nodes_append(n->next, value);
  return n;
}

int main(void)
{
  struct node *l = NULL;
  l = nodes_append(l, 1);
  l = nodes_append(l, 2);
  nodes_dispose(l);
  return 0;
}
