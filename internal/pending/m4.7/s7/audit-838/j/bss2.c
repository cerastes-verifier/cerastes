#include <cerastes.h>
const int __bss_start[2] = {7, 8};
static int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 7 + i)
{
  return __bss_start[i];
}
int main(void)
{
  int v = get(1);
  CERASTES_CHECK(v == 8);
  return v == 8 ? 0 : 1;
}
