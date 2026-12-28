#include <cerastes.h>
static_assert(sizeof(int) == 4 && -1 < 0);
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int x {-5}; constexpr int y = +3; constexpr int zz = (3); return x + y + zz;
}
int main() { return f(1) == 1 ? 0 : 1; }
