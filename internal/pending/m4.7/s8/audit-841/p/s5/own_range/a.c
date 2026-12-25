enum { N = 2 };
#include "h.h"
void put(int *p CERASTES_OWNING_N(N))
{
  if (p != NULL) { p[1] = 9; }
}
