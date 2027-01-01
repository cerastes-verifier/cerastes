#include <cerastes.h>
#include <stddef.h>

int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  int x = 5;
  CERASTES_GHOST(int g = (x = 0));
  return x;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
