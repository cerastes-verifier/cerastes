#include "h.h"
int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
