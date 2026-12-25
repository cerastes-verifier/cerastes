// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_list.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): two sites, the second over the result, which is the node behind the first: the list behind the first site's node holds the second's, so the two sites ask for one node twice; the separation row of the first site's list reports it
// Pre-registered from record 0071 item 6 (S14 session 2), before this file's first run on a build with the rule; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *node_second(struct node *p)
    CERASTES_REQUIRES(p != NULL && cerastes_owns_block(p))
    CERASTES_ENSURES(r, p != NULL && cerastes_owns_block(p) && r != NULL && cerastes_owns_block(r))
{
  struct node *q = p->next;
  if (q == NULL) {
    abort();
  }
  return q;
}
