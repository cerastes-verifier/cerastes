// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/own_list_limits_mended.c
// Pins: 0071 listed limit (pin, home M8): a dereference in a `switch`'s condition gets no `unfold` (item 6 names the expression statement, the initializer, the `return`, the `check` and the `if`): `permission` at the `switch` (a local, `int k = n->value; switch (k)`, mends it)
// Pre-registered from record 0071 item 6 and its listed limits, before any run; one error: `permission` at the `switch` line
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
  struct node *h = s->head;
  int v = h->value;
  return v;
}

int node_switch(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  switch (n->value) {  // <- here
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
