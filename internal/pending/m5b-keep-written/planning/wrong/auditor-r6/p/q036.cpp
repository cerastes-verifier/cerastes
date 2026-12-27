#include <cerastes.h>
#include <climits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { case INT_MAX: return 1; case INT_MIN: return 2; case CHAR_BIT: return 3; default: return 0; }
}
int main() { return f(1); }
