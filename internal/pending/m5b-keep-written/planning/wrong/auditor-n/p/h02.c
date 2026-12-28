#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[__builtin_strcmp("c", "a")]; a[0] = 1; return (int)(sizeof a / sizeof a[0]);
}
int main(void) { return f(1); }
