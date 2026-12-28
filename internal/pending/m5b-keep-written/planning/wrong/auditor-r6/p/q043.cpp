#include <cerastes.h>
#define JOIN(a, b) a##b
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int x = JOIN(1, 0); return x;
}
int main() { return f(1); }
