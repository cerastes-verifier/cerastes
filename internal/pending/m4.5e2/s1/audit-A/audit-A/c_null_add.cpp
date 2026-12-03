#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(p == nullptr)
{
  int *q = p + 0;
  return q == nullptr;
}
