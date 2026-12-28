#include <cerastes.h>
static_assert(sizeof(int) == 4); static_assert(true); static_assert(1, "x");
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  static_assert(8 == 8); return 0;
}
int main() { return f(1); }
