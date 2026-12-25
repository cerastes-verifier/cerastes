// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, question 1421: a list reversed in the body; the head of the result is opened for the site
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_reverse_nonempty(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  struct node *done = NULL;
  struct node *p = h;
  CERASTES_INVARIANT(done == NULL || cerastes_owns_block(done))
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  CERASTES_INVARIANT(done != NULL || p != NULL)
  CERASTES_DECREASES(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    struct node *next = p->next;
    p->next = done;
    done = p;
    p = next;
  }
  return done;
}
