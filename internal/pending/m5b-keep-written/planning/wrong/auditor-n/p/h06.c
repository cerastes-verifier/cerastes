#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static const int a[2] = {__builtin_strcmp("c", "a"), 0}; return a[0];
}
int main(void) { return f(1); }
