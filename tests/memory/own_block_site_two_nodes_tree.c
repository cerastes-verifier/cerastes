// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, question 1421: two block sites over two distinct nodes, one folded before the `return` (tree); each is opened again
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void two_sites([[maybe_unused]] struct tree *h, [[maybe_unused]] struct tree *q)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && q != NULL && cerastes_owns_block(q))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && q != NULL && cerastes_owns_block(q))
{
  CERASTES_FOLD(cerastes_owns_block(h));
}
