#include <cerastes.h>
int main(void)
{
  int x = 1;
  int *p = &x;
  *p += (x = 5);
  CERASTES_CHECK(x == 10);
  return x - 10;
}
