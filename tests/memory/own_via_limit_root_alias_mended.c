// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the way out of the listed limit of 0073 item 19 on the root variable's own `unfold`: the read stands in an `if` of its own
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; verifies in both modes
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
  int v = 0;
  if (have) {
    v = n->value > 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    free(n);
  }
  return v;
}
