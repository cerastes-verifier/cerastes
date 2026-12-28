#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  do { ++n; } while (0); do { ++n; } while (false); return 0;
}
int main() { return f(1); }
