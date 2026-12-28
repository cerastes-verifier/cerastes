#include <cerastes.h>
struct Q{int x;}; struct P : Q {int y;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  P r{
    {},
    2
  }; return r.x;
}
int main() { return f(1); }
