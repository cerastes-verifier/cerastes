#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int x = __builtin_strcmp("c", "a"); return x;
}
int main(void) { return f(1); }
