// expect: rejected cerastes-unsupported_statement @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_return_after_break.c
// Pins: 0077 item 8 (listed limit): `return h;` inside the walk: the loop uses the pointer variable `h`, which is not the argument of an instance of its invariant (0070 item 11), so the form is refused at the loop
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_scan(struct node *h, int key)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    if (n->value == key) {
      return h;
    }
    n = n->next;
  }
  return h;
}
