#include <cerastes.h>
#include <cstddef>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int* p = NULL; int* q; q = NULL; return p == q;
}
int main() { return f(1); }
