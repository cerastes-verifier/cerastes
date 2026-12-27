#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int x = __LINE__; return x > 0;
}
int main() { return f(1); }
