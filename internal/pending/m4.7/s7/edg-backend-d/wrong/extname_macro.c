#include <cerastes.h>

int one(void)
    CERASTES_ENSURES(r, r == 1);
int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
#define F one
#pragma redefine_extname F two
int main(void)
{
  int x = one();
  CERASTES_CHECK(x == 1);
  return x == 1 ? 0 : 1;
}
