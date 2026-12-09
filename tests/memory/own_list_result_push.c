// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 5 for a list (what the Memory page's text has to send to M4.5f5 today: a function that takes a list and returns it longer): the instance over the parameter in the `requires` and over the result in the `ensures` of one contract; `m->next = n` passes the value rule by the held list; the return folds `m` one node deep over `n`; `main` pushes twice and disposes the list
// Pre-registered from record 0073 item 5, before any run; verifies in both modes (no doc/ example returns a list longer: tutorial/lists_owning_stack.c builds its list through a `struct stack` because the result instance was refused, so this is written fresh; the page's example is for Part D to rewrite)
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

struct node *nodes_push(struct node *n, int value)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  m->value = value;
  return m;
}

int main(void)
{
  struct node *l = NULL;
  l = nodes_push(l, 1);
  l = nodes_push(l, 2);
  nodes_dispose(l);
  return 0;
}
