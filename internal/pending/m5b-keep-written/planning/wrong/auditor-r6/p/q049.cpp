#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int x = 1'000; constexpr int y = 1\
0; return x + y;
}
int main() { return f(1); }
