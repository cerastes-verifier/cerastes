#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  long m = n; switch (m) { case 5: return 1; default: return 0; }
}
int main() { return f(1); }
