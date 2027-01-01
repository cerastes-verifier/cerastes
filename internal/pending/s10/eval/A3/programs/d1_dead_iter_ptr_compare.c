#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int *q = NULL;
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && n == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int x = i;
    if (q == &x) {
      n = n + 1;
    }
    q = &x;
    i = i + 1;
  }
  CERASTES_CHECK(n == 0);
  return 0;
}
