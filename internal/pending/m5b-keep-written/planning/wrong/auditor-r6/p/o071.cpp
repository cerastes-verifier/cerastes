#include <cerastes.h>
const int t[4] = {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return t[1];
}
int main() { return f(1); }
