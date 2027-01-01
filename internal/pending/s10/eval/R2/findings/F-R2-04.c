// H03: `*(p + x++)` with p == &x: the read of x is unsequenced with the side effect of x++
#include <cerastes.h>
int main(void)
{
  int x = 0;
  int *p = &x;
  int y = *(p + x++);
  CERASTES_CHECK(y == 1);
  return y - 1;
}
