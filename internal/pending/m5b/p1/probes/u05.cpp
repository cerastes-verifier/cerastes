#include <cerastes.h>
#include <type_traits>
int G = 1;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[([](int& g) { if (!std::is_constant_evaluated()) g++; for (int i = 0; i < 300000; ++i) {} return 3; })(n)])0)[0][0]);
  return n;
}
int main() { return f(1) == 1 ? 0 : 1; }
