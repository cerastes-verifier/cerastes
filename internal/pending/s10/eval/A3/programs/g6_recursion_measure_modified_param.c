#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return 0;
  }
  n = n + 1;
  return f(n - 1);
}

int main(void)
{
  return f(3);
}
