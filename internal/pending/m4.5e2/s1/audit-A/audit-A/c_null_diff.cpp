#include <cerastes.h>
long f(int *p)
    CERASTES_REQUIRES(p == nullptr)
{
  return p - p;
}
