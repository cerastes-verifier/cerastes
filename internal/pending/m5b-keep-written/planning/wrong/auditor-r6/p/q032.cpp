#include <cerastes.h>
constexpr int kA = 3;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { case kA: return 1; case kA + 1: return 2; default: return 0; }
}
int main() { return f(1); }
