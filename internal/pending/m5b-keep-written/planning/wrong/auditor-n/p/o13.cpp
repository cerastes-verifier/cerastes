#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 10)
{
  constexpr bool debug = false; constexpr char nl = '\n'; if (debug) { return 0; } return nl;
}
int main() { return f(1) == 10 ? 0 : 1; }
