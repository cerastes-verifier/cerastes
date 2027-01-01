#include <cerastes.h>
#include <stddef.h>

int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  int x = 5;
  CERASTES_GHOST(int g = 0);
  CERASTES_GHOST(if (x == 5) { x = g; });
  return x;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
