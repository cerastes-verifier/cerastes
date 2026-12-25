#include <cerastes.h>
#include <cstdlib>

struct node {
  CERASTES_OWNING node *next;
  int value;
  node() CERASTES_ENSURES(cerastes_owns_block(this)) : next(nullptr), value(0)
  {
  }
};

