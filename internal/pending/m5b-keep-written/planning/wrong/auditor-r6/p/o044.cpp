#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int x{}; int y{5}; int z = {5}; int w = {}; int v(5); return x + y + z + w + v;
}
int main() { return f(1); }
