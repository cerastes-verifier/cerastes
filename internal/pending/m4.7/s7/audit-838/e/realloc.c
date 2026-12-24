#include <cerastes.h>
int realloc(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int main(void)
{
  int v = realloc(3);
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
