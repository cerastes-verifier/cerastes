#include <cerastes.h>
struct S{int a; long d;}; int g(S s) { return s.a; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g(S{
    .a = {},
    .d = 4
  });
}
int main() { return f(1); }
