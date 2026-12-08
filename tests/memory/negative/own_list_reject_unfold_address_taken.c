// expect: rejected cerastes-unsupported_annotation @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9 (home M8): a written `CERASTES_UNFOLD(cerastes_owns_block(m))` over a pointer variable whose address is taken (0070 item 6's argument rule: a pointer variable whose address is not taken): `unsupported_annotation` at the `unfold`
// Pre-registered from record 0071 item 9 and edg-backend report 2 (pin 2, probe p/w2.c f_addr), before any run; one rejection at the `unfold`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void unfold_address_taken(struct node *n)
{
  struct node *m = n;
  struct node **pp = &m;
  CERASTES_UNFOLD(cerastes_owns_block(m));  // <- here
  if (pp == NULL) {
    abort();
  }
}
