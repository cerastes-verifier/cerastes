#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr bool a[] = {0, 1, true, false}; return a[1];
}
int main() { return f(1); }
