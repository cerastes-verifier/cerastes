#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { case 0: return 1; case 'a': return 2; case -1: return 3; case 1 + 2: return 4; case (5): return 5; default: return 0; }
}
int main() { return f(1); }
