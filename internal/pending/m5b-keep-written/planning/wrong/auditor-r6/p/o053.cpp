#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  long long m = 1'000'000; unsigned h = 0xFFu; int b = 0b101; int o = 017; return (int)m + h + b + o;
}
int main() { return f(1); }
