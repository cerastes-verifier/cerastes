// expect: error pointer-comparison @ L28
// mode: c23, c++20
// twin: tests/memory/own_via_cond_later_use_mended.c
// Pins: LISTED LIMIT (0073 item 19, 'What can newly fail'): in a function with a written step, a comparison of the link with another pointer than `NULL` behind
// a read under a flag opens nothing and the node is closed where the flag is false: a correct program, `pointer-comparison`
// Written after Audit U from its probes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int compare(struct node *o, struct node *n, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  int v = have && n->next->value > 0;
  v = n->next == n;  // <- here
  return v;
}
