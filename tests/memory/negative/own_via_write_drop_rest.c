// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/own_via_write.c
// Pins: 0073 item 18 and item 17: a write of a null link through a chain drops the nodes below: `leak`
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `leak` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void set_second(struct node *n, int v)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL) {
    n->next->next = NULL;
    n->next->value = v;
  }
}  // <- here
