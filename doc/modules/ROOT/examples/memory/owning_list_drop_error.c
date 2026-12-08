// expect: error leak @ L17
// mode: c23, c++20
// Freeing a node does not free the list its `next` owns: the list is dropped.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_free(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
{
  free(n);
}
// end::source[]
