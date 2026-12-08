// expect: error null-dereference @ L45
// expect: error permission @ L46
// mode: c23, c++20
// twin: tests/memory/own_list_limits_mended.c
// Pins: 0071 listed limit (pin, home M8): `&v->m` gets no `unfold`: a pointer to the member of a closed node is formed and the read through it is the ordinary `permission` error (a written `CERASTES_UNFOLD` before the statement mends it)
// Pre-registered from record 0071 item 6 and its listed limits, before any run; one error: `permission` at the read `*p`; UNSURE whether forming `&n->value` already fails (then the line is the declaration's)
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
  int *p = &n->value;  // <- here
  return *p;  // <- here
}
