// expect: error uninitialized @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_loop_entry_two_deep_missing.c
// Pins: 0073 item 17 at a loop's entry: a new second node with no value is open when the loop begins: the entry's nested fold reports the value row at the invariant
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `uninitialized` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_add_then_dispose(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = n->next;
  n->next = x;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))  // <- here
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
