// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_list.c
// Pins: 0071 item 6 (question 1421): two nodes opened and a site over the third, which the first site's list holds: the separation row of the fold on demand (list)
// Written from Audit E's program p4/y1_deep_h_r.c (S14 session 2), which ran on the frozen build e1 before this file's first run; the line is that of the `return`, set after the first run on e2
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *f(struct node *h)
    CERASTES_REQUIRES(cerastes_owns_block(h) && h->next != NULL)
    CERASTES_ENSURES(r, h != NULL && cerastes_owns_block(h) && r != NULL && cerastes_owns_block(r))
{
  struct node *m = h->next;
  if (m->next == NULL) {
    abort();
  }
  return m->next;
}
