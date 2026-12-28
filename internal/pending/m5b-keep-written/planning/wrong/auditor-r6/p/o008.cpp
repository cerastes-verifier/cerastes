#include <cerastes.h>
using I = int;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int x = I(); return x;
}
int main() { return f(1); }
