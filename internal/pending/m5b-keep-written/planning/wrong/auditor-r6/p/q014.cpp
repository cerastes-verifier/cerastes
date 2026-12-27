#include <cerastes.h>
struct P{int x;int y;}; int g(P p) { return p.x; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g({
    1,
    {}});
}
int main() { return f(1); }
