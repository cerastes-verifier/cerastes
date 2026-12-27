#include <cerastes.h>
#include <string.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return (int)sizeof(char[__builtin_strcmp("c", "a")]);
}
int main(void) { return f(1); }
