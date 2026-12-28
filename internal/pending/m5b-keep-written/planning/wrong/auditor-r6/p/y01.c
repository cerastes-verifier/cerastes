#include <cerastes.h>
#define M (200 + 100)
static const signed char t[1] = {M};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 44)
{
  return t[0];
}
int main(void) { return f(1); }
