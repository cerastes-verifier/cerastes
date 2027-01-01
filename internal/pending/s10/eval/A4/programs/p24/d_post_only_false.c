#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int one(int x)
    CERASTES_ENSURES(r, r == 2)
{
  (void)x;
  return 1;
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(one(0) == 2);
  return one(0) == 2 ? 5 : 0;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
