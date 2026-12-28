#include <cerastes.h>
struct S{int a; int b;}; int g(S s = {}) { return s.a; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g();
}
int main() { return f(1); }
