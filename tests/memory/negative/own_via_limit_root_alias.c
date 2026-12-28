// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_via_limit_root_alias_mended.c
// Pins: LISTED LIMIT (0073 item 19, 'Not built'): the root variable's own `unfold` has no condition; where the flag is false the variable holds `o`, which
// the read's `unfold` opens: a correct program, `permission` at the written `CERASTES_UNFOLD`
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int root_alias(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = o;
  if (have) {
    n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->next = NULL;
    n->value = 1;
  }
  int v = have && n->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));  // <- here
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    free(n);
  }
  return v;
}
