#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  int a = 0;
  int x = 0;
  int *p = &x;
  int *q = &x;
  int v = 10 * (a != 0 || (*p = 5) > 0) + *q;
  CERASTES_CHECK(v == 15);
  return v - 15;
}
