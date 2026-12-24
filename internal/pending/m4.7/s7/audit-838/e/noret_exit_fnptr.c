#include <cerastes.h>
#define NAME _exit
int NAME(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int main(void)
{
  int v = _exit(3);
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
