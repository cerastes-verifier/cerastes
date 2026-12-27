#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int b[] = {(0), ((1)), +0, -0, -1, ~0, !0}; return b[0];
}
int main() { return f(1); }
