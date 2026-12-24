#include "common.h"

int f(const node& n)
    CERASTES_REQUIRES(cerastes::reads(n))
    CERASTES_ENSURES(r, cerastes::reads(n))
{
  int v = n.value;
  switch (n.value) {
  case 0:
    return 1;
  default:
    return v;
  }
}
