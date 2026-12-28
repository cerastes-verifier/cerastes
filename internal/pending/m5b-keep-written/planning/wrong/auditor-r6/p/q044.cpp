#include <cerastes.h>
#define L(x) x##L
#define ULIT(x) x##ull
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr long x = L(10); constexpr unsigned long long y = ULIT(7); return (int)x + (int)y;
}
int main() { return f(1); }
