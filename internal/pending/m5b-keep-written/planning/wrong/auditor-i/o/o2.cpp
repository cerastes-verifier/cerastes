#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[n];
  int c = (int)sizeof(((int (*)
      [n])0)[0][0]); auto q = [] {}; auto s = [] { return 1; };
  return n;
}
int main() { return f(1); }
