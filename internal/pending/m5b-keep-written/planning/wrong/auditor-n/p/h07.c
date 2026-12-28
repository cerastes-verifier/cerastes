#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 5)
{
  int a[3] = {[__builtin_strcmp("c", "a")] = 5}; return a[2];
}
int main(void) { return f(1); }
