#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  int a = 0;
  int x = 0;
  int y = 0;
  int *p = &x;
  int *q = &y;
  int v = 10 * (a != 0 || (*p = 5) > 0) + *q;
  CERASTES_CHECK(v == 10);
  return v - 10;
}
