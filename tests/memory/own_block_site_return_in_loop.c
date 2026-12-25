// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, question 1421: a `return` in a loop that holds the list: the node is opened in the landing
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_touch([[maybe_unused]] struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
}

void nodes_touch_some(struct node *h, int n)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && 0 <= n && n <= 10)
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  nodes_touch(h);
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return;
    }
    i++;
  }
}
