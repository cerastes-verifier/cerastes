#include <cerastes.h>

void touch(int *p);

void caller(void)
    CERASTES_ENSURES(true)
{
  int a = 1;
  touch(&a);
  CERASTES_CHECK(a == 1);
}
