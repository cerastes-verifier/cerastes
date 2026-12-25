#include <cerastes.h>
#include <cstdlib>

struct node {
  CERASTES_OWNING node *next;
  int value;
  void touch() CERASTES_REQUIRES(cerastes_owns_block(this)) CERASTES_ENSURES(cerastes_owns_block(this))
  {
    value = 1;
  }
};

