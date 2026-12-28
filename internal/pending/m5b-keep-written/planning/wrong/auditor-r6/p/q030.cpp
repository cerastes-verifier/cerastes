#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char m = 'a'; switch (m) { case 'a': return 1; case 5: return 2; default: return 0; }
}
int main() { return f(1); }
