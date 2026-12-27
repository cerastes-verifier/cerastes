#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct L { int a; int b; }; L l{}; L m = {}; L k = L(); l = L{}; m = L(); return l.a + m.a + k.a;
}
int main() { return f(1); }
