#include <cerastes.h>
#include <cstdlib>

struct node {
  CERASTES_OWNING node *next;
  int value;
  static node *keep(node *h) CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h)) CERASTES_ENSURES(r, r != nullptr && cerastes_owns_block(r))
  {
    CERASTES_FOLD(cerastes_owns_block(h));
    std::free(h);
    return h;
  }
};

