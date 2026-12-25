// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_walk_two.c
// Pins: 0077 'Not built' (M8): a second walk that starts from the first one's cursor through another variable
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24); first-run correction (question 160): the entry row of an invariant stands at the invariant, not at the `while`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_two_from_cursor(struct node *n)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *c = n;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    struct node *next = c->next;
    if (next == NULL) {
      break;
    }
    c = next;
  }
  struct node *d = c;
  CERASTES_INVARIANT(d == NULL || cerastes_owns_block(d))  // <- here
  while (d != NULL) {
    d = d->next;
  }
}
