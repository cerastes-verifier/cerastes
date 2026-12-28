#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = (int)sizeof(char[__builtin_is_constant_evaluated() ? 5 : n++]);
  return n;
}
int main() { return f(1); }
