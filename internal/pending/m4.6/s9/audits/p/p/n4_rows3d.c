#include <cerastes.h>
#include <stdbool.h>

bool rows(int (*m)[2][2])
    CERASTES_ENSURES(r, r == (m[0][2] == m[1][0]));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[2][2][2] = {{{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}};
  bool s = rows(a);
  if (s) {
    return 1;
  }
  return 0;
}
