#include <cerastes.h>
struct P{int x; unsigned f : 3; unsigned g : 5;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct P p = {0, 1, 0}; return p.f;
}
int main(void) { return f(1); }
