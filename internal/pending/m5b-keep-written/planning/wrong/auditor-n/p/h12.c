#include <cerastes.h>
#include <string.h>
static const int k[1] = {__builtin_strcmp("c", "a")};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return k[0];
}
int main(void) { return f(1); }
