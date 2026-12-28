#include <cerastes.h>
#include <string.h>
enum { A = __builtin_strcmp("c", "a") };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return A;
}
int main(void) { return f(1); }
