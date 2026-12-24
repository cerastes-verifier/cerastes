// expect: error null-dereference @ L22
// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: LISTED LIMIT (0073 'Not built'): `&n->next->value` gets no `unfold`: the pointer is formed into a closed node and the read through it fails (as own_list_limit_address_of_member.c)
// Pre-registered from record 0073 item 18 (S13), before any run; 2 error(s): `null-dereference` and `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int second_addr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int *p = &n->next->value;  // <- here
  return *p;  // <- read
}
