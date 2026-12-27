// expect: error null-dereference @ L37
// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/own_via_cond_address_mended.c
// Pins: LISTED LIMIT (0073 item 19, 'What can newly fail'): `&n->next->value` stored behind a read under a flag: item 18 opens nothing for an address
// and the node is closed where the flag is false
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; 2 error(s), as `own_via_limit_address_of_chain.c`
// A written step of another list `o` stands before the read: without one no step has a condition (0073 item 19, 'Where', question 1738)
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

int stored(struct node *o, struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  int v = have && n->next->value > 0;
  int *q = &n->next->value;  // <- here
  v = *q > v;  // <- read
  return v;
}
