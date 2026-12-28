#include <cerastes.h>
constexpr int g[3] = {
  1,
  {},
  6
};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g[1];
}
int main() { return f(1); }
