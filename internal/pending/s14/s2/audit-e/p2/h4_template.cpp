#include <cerastes.h>
#include <cstdlib>

struct node {
  CERASTES_OWNING node *next;
  int value;
};

template <class T>
T *f(T *h)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns_block(r))
{
  CERASTES_FOLD(cerastes_owns_block(h));
  return h;
}

node *g(node *h)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns_block(r))
{
  return f(h);
}
