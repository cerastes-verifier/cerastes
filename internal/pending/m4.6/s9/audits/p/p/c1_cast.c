#include <cerastes.h>
#include <stdbool.h>

bool same(int *p)
    CERASTES_ENSURES(r, r == ((char *)(p + 1) == (char *)p + 1));

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int x[2] = {0, 0};
  bool s = same(x);
  if (s) {
    return 1;
  }
  return 0;
}
