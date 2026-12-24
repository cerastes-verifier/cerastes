// expect: error null-dereference @ L25
// expect: error permission @ L25
// expect: error uninitialized @ L25
// mode: c23, c++20
// twin: tests/memory/own_via_unset_link_guarded.c
// Pins: 0073 item 18: the link of a fresh node is never written and the read goes through it, beside two held lists that the unset pointer may alias: one cause, three rows of the read (an unset link may be null, may point to no held node, and has no value), as before item 18
// Registered in S13 from the run on v1 (question 160): 3 error(s): `null-dereference`, `permission` and `uninitialized` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int read_unset(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  int v = n->next->value;  // <- here
  free(n);
  return v;
}
