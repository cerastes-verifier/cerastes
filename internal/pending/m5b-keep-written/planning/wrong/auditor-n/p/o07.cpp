#include <cerastes.h>
#include <climits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  long long big = 1LL << 40; int m = INT_MAX; return big > m ? 1 : 0;
}
int main() { return f(1) == 1 ? 0 : 1; }
