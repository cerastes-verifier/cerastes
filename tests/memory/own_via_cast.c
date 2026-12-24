// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: a chain through a cast to the node's own structure, `(struct node *)` over `n->next` and `(const struct node *)` over `s->head`, is opened
// Registered in S13 from Audit U's run of the former limit pin on v1; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int head_value(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  return ((const struct node *)s->head)->value;
}

int second_value(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL) {
    return ((struct node *)n->next)->value;
  }
  return 0;
}
