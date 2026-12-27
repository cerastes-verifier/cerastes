#include <cerastes.h>
struct P { int a; constexpr P(int& v) : a(3) { if (!__builtin_is_constant_evaluated()) v++; for (int i = 0; i < 300000; ++i) {} } };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[P(n).a])0)[0][0]);
  return n;
}
int main() { return f(1); }
