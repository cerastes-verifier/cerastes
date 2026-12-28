#include <type_traits>
#include <cassert>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[
# 1 "/usr/include/x.h" 3
([](int& g) { if (!std::is_constant_evaluated()) g++; for (int i = 0; i < 300000; ++i) {} return 3; })(n)
# 20 "l2.cpp"
])0)[0][0]);
  return n;
}
int main() { return f(1); }
