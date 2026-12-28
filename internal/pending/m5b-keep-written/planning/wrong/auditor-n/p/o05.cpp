#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 8)
{
  static int counter = 0; static const int t[3] = {7, 8, 9}; counter = 0; return t[1] + counter;
}
int main() { return f(1) == 8 ? 0 : 1; }
