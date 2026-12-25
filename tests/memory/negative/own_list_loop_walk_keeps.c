// expect: error leak @ L26
// mode: c23, c++20
// twin: tests/memory/own_walk_last.c
// Pins: 0077 item 6, K1's row: a kept walk whose list nobody takes (no `ensures`): after the walk the list is given back and the function ends still holding it: `leak` at the loop's closing brace, once
// Pre-registered from record 0071 item 12 (the line and category) and 0077 item 6 (the row), before any run on a build with kept walks; one error: `leak` at the body's closing brace
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_last(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int last = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    last = n->value;
    n = n->next;
  }  // <- here
  return last;
}

