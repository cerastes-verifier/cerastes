// expect: error uninitialized @ L42
// expect: error null-dereference @ L42
// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/own_via_cond_case.c
// Pins: 0073 item 19: the flag negated in a read directly under a `case` label: the read stands under `!have` while the link is written under `have`
// Written beside the must-verify twin (Audit UL, S18); rows of the read at the marked line
// A written step of another list `o` stands before the read: without one no step has a condition (0073 item 19, 'Where', question 1738)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int read_negated_in_a_case(struct node *o, int have, int x)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  int v = 0;
  switch (x) {
  case 1:
    v = !have && n->next->value > 0;  // <- here
    break;
  default:
    break;
  }
  if (have) {
    free(m);
  }
  free(n);
  return v;
}
