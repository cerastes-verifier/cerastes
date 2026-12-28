#include <cerastes.h>
struct P{int x;int y;}; P g[2] = {
  {1, 2},
  {}
};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g[1].x;
}
int main() { return f(1); }
