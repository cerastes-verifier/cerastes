#include <cerastes.h>
int g[3][2] = {
  {1, 2},
  {},
  {5, 6}
};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g[1][0];
}
int main() { return f(1); }
