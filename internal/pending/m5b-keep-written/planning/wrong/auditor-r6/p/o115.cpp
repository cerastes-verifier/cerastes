#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int x; x = {}; x = int{}; x = int(); return x;
}
int main() { return f(1); }
