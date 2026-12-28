#include <cerastes.h>
static const int kT[3] = {1, 2, 3};
static int buf[8];
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 6)
{
  int m[2][2] = {{1}, {2, 3}}; return kT[2] + m[1][1] + m[0][1];
}
int main(void) { return f(1) == 6 ? 0 : 1; }
