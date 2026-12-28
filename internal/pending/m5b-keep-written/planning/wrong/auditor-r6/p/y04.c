#include <cerastes.h>
#define SH(c) (c ## U << 40)
static const unsigned t[1] = {SH(1)};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  return (int)t[0];
}
int main(void) { return f(1); }
