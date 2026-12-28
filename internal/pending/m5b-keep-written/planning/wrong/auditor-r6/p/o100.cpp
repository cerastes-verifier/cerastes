#include <cerastes.h>
#define CHECK_IT(x) do { if (x) { ++n; } } while (0)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  CHECK_IT(n == 1); return 0;
}
int main() { return f(1); }
