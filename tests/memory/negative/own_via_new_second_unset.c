// expect: error uninitialized @ L27
// mode: c23, c++20
// twin: tests/memory/own_via_new_second.c
// Pins: the new node's value is never set: the read through the link is `uninitialized`
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `uninitialized` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int new_second_value(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL) {
    return 0;
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  n->next = m;
  int v = n->next->value;  // <- here
  n->next->value = 0;
  return v;
}
