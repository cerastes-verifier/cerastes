// expect: error null-dereference @ L38
// mode: c23, c++20
// twin: tests/memory/own_via_unset_link_mended.c
// Pins: 0073 item 19: the flag negated while the link is set to a null pointer when the node is made: the read is under `!have`, where the link is null
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; rows of the read at the marked line
// A written step of another list `o` stands before the read: without one no step has a condition (0073 item 19, 'Where', question 1738)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int read_negated(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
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
  int v = !have && n->next->value > 0;  // <- here
  if (have) {
    free(m);
  }
  free(n);
  return v;
}
