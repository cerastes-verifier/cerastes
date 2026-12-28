#include <cerastes.h>
constexpr int t[4] = {1, 0, 0, 4};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return t[1] + t[3];
}
int main() { return f(1); }
