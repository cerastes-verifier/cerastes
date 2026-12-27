#include <cerastes.h>
constexpr int k{};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return k;
}
int main() { return f(1); }
