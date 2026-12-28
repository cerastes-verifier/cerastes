#include <cerastes.h>
int g(int x = int()) { return x; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g();
}
int main() { return f(1); }
