#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static_assert(__builtin_strcmp("c", "a") == 2); return 2;
}
int main(void) { return f(1); }
