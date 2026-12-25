// expect: rejected cerastes-unsupported_statement @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_break.c
// Pins: 0077 'Not built' (M8): a second pointer into the structure kept in a variable of the function (`found = n; break;`) is today's refusal
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_find_value(struct node *n, int key)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *found = NULL;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    if (n->value == key) {
      found = n;
      break;
    }
    n = n->next;
  }
  return found != NULL ? 1 : 0;
}
