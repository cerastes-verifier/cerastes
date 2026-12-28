#include <cerastes.h>
static const signed char t[1] = {200 + 100};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 44)
{
  return t[0];
}
int main(void) { return f(1); }
