#include <cerastes.h>
int g;
int h;
int* f()
    CERASTES_ENSURES(r, r == nullptr)
{
  return (&g + 1 == &h) ? &g : nullptr;
}
