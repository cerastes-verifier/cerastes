#include <cerastes.h>
#define BIG (2147483647 + 1)
static const int t[1] = {BIG};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return t[0] < 0;
}
int main(void) { return f(1); }
