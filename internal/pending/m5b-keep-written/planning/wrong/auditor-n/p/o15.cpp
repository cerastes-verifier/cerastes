#include <cerastes.h>
#define N 3
#define SQ(x) ((x) * (x))
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 9)
{
  constexpr int a = SQ(N); int t[SQ(N)] = {}; t[a - 1] = a; switch (n) { case SQ(N) - 8: return t[8]; default: return 0; }
}
int main() { return f(1) == 9 ? 0 : 1; }
