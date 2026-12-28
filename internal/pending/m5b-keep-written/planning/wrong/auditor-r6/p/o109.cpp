#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr long a[] = {0, 1, 0, 3}; return (int)a[1];
}
int main() { return f(1); }
