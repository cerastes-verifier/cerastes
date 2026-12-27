#include <type_traits>
#include <cassert>
#include <cerastes.h>
#define M(x) CERASTES_CHECK(sizeof(((int (*)[x])0)[0][0]) == 4); (void)sizeof(((int (*)[x])0)[0][0])
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  M(([](int& g) { if (!std::is_constant_evaluated()) g++; for (int i = 0; i < 300000; ++i) {} return 3; })(n));
  return n;
}
int main() { return f(1); }
