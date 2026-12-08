// expect: error termination @ L17
// mode: c23, c++20
// A loop over a list whose body never shortens the list.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_spin(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    // the body does not touch the list
  }
}
// end::source[]
