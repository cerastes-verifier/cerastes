#include <cerastes.h>
struct P{int x;int y;}; P g() {
  return {
    1,
    {}
  };
}
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g().y;
}
int main() { return f(1); }
