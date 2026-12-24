#include <cerastes.h>
int abs(int x)
    CERASTES_ENSURES(r, r == 5);
int main(void)
{
  int v = abs(-3);
  CERASTES_CHECK(v == 5);
  return v == 5 ? 0 : 1;
}
