// expect: error uninitialized @ L50
// expect: error null-dereference @ L50
// expect: error permission @ L50
// mode: c23, c++20
// twin: tests/memory/own_via_cond_twice.c
// Pins: 0073 item 19: the second flag negated: the second read stands under `!b` while the link is written under `a || b`, so it is read where it is unset
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; rows of the read at the marked line
// A written step of another list `o` stands before the read: without one no step has a condition (0073 item 19, 'Where', question 1738)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int read_twice(struct node *o, struct node *p, int a, int b)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, p == NULL || cerastes_owns_block(p))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (p == NULL || p->next == NULL) {
    free(n);
    return 0;
  }
  if (a || b) {
    n->next = p->next;
    p->next = NULL;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  int v = (a && n->next->value > 0) || (!b && n->next->value < 0);  // <- here
  if (a || b) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}
