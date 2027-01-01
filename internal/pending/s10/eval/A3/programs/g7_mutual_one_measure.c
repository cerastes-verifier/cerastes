#include <cerastes.h>

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_DECREASES(n);

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_DECREASES(n)
{
  return g(n);
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return 0;
  }
  return f(n);
}

int main(void)
{
  return f(3);
}
