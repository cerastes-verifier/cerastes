// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/own_via_unset_link_mended.c
// Pins: LISTED LIMIT (0073 item 18): a link that is written only under a flag and read under the same flag, then a written `CERASTES_UNFOLD` of another list: where the flag is false the link has an arbitrary value, so the chain's guarded `unfold` may have opened `o`; a correct program that verified before S13
// Pinned from Audit U's program g2a (S13), before any run of this file: 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int read_behind_flag(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  int v = have && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));  // <- here
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    free(m);
  }
  free(n);
  return v;
}
