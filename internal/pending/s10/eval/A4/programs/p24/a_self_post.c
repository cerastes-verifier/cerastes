#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int bad(int x)
    CERASTES_ENSURES(r, r == bad(x) + 1)
{
  (void)x;
  return 0;
}
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_CHECK(bad(0) == bad(0) + 1);
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
