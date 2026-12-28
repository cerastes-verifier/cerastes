#include <cerastes.h>
struct P{int x;int y;}; const P t[2] = {{1, 0}, {}};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return t[1].x;
}
int main() { return f(1); }
