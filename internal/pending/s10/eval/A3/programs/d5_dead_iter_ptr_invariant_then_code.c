#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int y = 0;
  int *q = &y;
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && n == 0 && q != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int x = i;
    int *t = &x;
    if (t == q) {
      n = n + 1;
    }
    q = t;
    i = i + 1;
  }
  CERASTES_CHECK(n == 0);
  return 0;
}
