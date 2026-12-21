#include <cerastes.h>
#include <stdbool.h>

bool rows(int (*m)[3])
    CERASTES_ENSURES(r, r == (&m[0][3] == &m[1][0]));

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[2][3] = {{0, 0, 0}, {0, 0, 0}};
  bool s = rows(a);
  if (s) {
    return 1;
  }
  return 0;
}
