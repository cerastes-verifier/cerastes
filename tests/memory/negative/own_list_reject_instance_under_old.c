// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 items 4 and 5 (home M8): a list instance is held in the state its clause reads, never under `cerastes_old`: `old(n) == NULL || cerastes_owns_block(old(n))` over a list node is refused (edg-backend report 6, trap 6 reader (ii))
// Pre-registered from record 0071 item 5 and edg-backend report 6's probe a2/p/conv_old2.c ("an `owns_block` under `old` is refused earlier"), before any run on the lifted build; one rejection at the `ensures` atom; UNSURE: the tag (the report names no tag) and whether the front end's own `old` rule or the list's reports it
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void f(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_old(n) == NULL || cerastes_owns_block(cerastes_old(n)))  // <- here
{
}
