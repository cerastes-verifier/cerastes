// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/own_walk_return_head.c
// Pins: 0077 item 6, K1's row: the function returns the spent cursor instead of the head, so the row's exemption does not cover the walked list: ONE error, at the loop
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_keep(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n = n->next;
  }  // <- here
  return n;
}
