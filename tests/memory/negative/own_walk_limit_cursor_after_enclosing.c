// expect: rejected cerastes-unsupported_statement @ L22
// mode: c23, c++20
// twin: tests/memory/own_walk_nested_break.c
// Pins: 0077 item 8: a nested walk's cursor declared outside the enclosing loop and used after it: the reader refuses it today (the enclosing loop uses a pointer variable that its invariant does not hold), so item 8's later use beyond the enclosing body is not reachable this way
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_stamp_last(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int i = 0;
  struct node *c = h;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && h != NULL && 0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {  // <- here
    c = h;
    CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
    for (;;) {
      struct node *next = c->next;
      if (next == NULL) {
        break;
      }
      c = next;
    }
    i++;
  }
  c->value = 1;
}
