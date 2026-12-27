#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  n += 0; n -= (1); n = n * 2 + 0; n <<= 1; return n == 0 ? 0 : (n > 0 ? 1 : -1);
}
int main() { return f(1); }
