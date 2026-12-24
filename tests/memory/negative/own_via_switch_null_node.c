// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/own_list_limit_switch.c
// Pins: 0073 item 18: the node of the `switch`'s condition may be null: the read's null row, not `permission`
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `null-dereference` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int node_switch(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  switch (n->value) {  // <- here
    case 0:
      return 0;
    default:
      return 1;
  }
}
