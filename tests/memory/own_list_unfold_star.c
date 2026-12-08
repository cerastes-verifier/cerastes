// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, the dereference form `*v`: `(*n).value` over a parameter and `(*h).value = v` over a local (the whole-structure copy `*n` is a copy of a list holder: refused, M8); the `unfold` is inserted as for `v->m`
// Pre-registered from record 0071 items 5, 6 and 8, before any run; verifies in both modes once Part B builds item 6
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_get_star(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return (*n).value;
}

void stack_set_star(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *h = s->head;
  (*h).value = v;
}
