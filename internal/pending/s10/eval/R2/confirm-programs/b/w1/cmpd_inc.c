#include <cerastes.h>
int main(void)
{
  int x = 1;
  int *p = &x;
  *p += x++;
  CERASTES_CHECK(x == 3);
  return x - 3;
}
