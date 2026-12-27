#include <cerastes.h>
#include <climits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int m = INT_MAX; return m > 0;
}
int main() { return f(1); }
