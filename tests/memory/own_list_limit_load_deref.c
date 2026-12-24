// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: `s->head->value`, a read through a chain that starts at a holder, is opened; kept under its old name (the local form is own_list_limits_mended.c)
// Verifies since 0073 item 18 (S13); it pinned a listed limit before (answer 1203)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_head_value(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int v = s->head->value;
  return v;
}

int node_switch(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int k = n->value;
  switch (k) {
    case 0:
      return 0;
    default:
      return 1;
  }
}

int node_addr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  int *p = &n->value;
  return *p;
}
