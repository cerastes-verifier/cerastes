// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/own_via_cond_no_written_address.c
// Pins: 0073 item 19, 'Where': the callee's result read back through the link and claimed wrong (the callee gives 7)
// Written after Audit U
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void set_seven(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 7)
{
  *x = 7;
}

int passed(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  set_seven(&n->next->value);
  CERASTES_CHECK(n->next->value == 8);  // <- here
  return v;
}
