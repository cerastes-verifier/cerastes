#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_DECREASES(n)
{
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    if (n > 0) {
      s = f(n - i);
    }
    i = i + 1;
  }
  return 0;
}

int main(void)
{
  return f(3);
}
