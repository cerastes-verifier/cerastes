#include <cerastes.h>
constexpr int g(int& a) { if (!__builtin_is_constant_evaluated()) a++; for (int i = 0; i < 300000; ++i) {} return 3; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[g(n)])0)[0][0]);
  return n;
}
int main() { return f(1); }
