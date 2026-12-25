// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, question 1421: a list made by a call, tested and returned under a block site on the result
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return NULL;
}

struct node *nodes_fresh(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  struct node *p = nodes_make();
  if (p == NULL) {
    abort();
  }
  return p;
}
