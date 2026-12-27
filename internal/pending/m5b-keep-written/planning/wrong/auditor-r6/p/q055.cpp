#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int* p = nullptr; constexpr int* q = 0; constexpr int* r{}; return p == q && q == r;
}
int main() { return f(1); }
