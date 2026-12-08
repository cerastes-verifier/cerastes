// expect: verified
// expect: native-ok
// mode: c23, c++20
// Written `unfold` and `fold` of a list node: the second node's value is set.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void set_second(struct node *n, int value)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return;
  }
  struct node *m = n->next;
  if (m != NULL) {
    CERASTES_UNFOLD(cerastes_owns_block(m));
    m->value = value;
    CERASTES_FOLD(cerastes_owns_block(m));
  }
}
// end::source[]
