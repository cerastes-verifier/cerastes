#include <cerastes.h>
struct P{int x;int y;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  P a[2] = {
    {1, 2},
    P{}
  }; return a[1].x;
}
int main() { return f(1); }
