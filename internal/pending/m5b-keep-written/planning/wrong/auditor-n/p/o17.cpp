#include <cerastes.h>
constexpr unsigned long kMax = ~0ul;
constexpr int neg = -1;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 3)
{
  constexpr int k = true ? 4 : 5; return kMax > 0 ? k + neg : 0;
}
int main() { return f(1) == 3 ? 0 : 1; }
