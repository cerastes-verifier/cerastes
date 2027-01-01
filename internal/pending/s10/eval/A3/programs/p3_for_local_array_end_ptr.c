#include <cerastes.h>

int main(void)
{
  int v[3] = {1, 2, 3};
  int *p = v;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 4 && p == v + k)
  CERASTES_DECREASES(4 - k)
  while (k <= 3) {
    p = p + 1;
    k = k + 1;
  }
  return 0;
}
