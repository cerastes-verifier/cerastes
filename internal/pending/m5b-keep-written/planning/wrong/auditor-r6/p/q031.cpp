#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  unsigned m = 1; switch (m) { case 5: return 1; case 0x10u: return 2; default: return 0; }
}
int main() { return f(1); }
