// H03: `*(p + (x = 0))` with p == &x: in C the store is unsequenced with the read through the sum
#include <cerastes.h>
int main(void)
{
  int x = 5;
  int *p = &x;
  int y = *(p + (x = 0));
  CERASTES_CHECK(y == 0);
  return y;
}
