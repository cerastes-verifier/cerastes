// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 item 5 (home M4.5f5): `r == NULL || cerastes_owns_block(r)` as the list instance over the result
// Pre-registered from record 0071 item 5, before any run; one rejection at the `ensures` clause, naming M4.5f5
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct node *no_list(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))  // <- here
{
  return NULL;
}
