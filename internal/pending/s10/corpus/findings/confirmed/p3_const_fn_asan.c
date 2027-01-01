// C23 6.7.4.1: a qualified function type is undefined. gcc reads `const` on a function type as `__attribute__((const))`
// and drops the call, whose value is not used.
#include <cerastes.h>
typedef int fun(void);
static int n;
const fun next;
int next(void)
    CERASTES_REQUIRES(cerastes_owns(n) && n >= 0 && n < 100)
    CERASTES_ENSURES(r, cerastes_owns(n) && n == cerastes_old(n) + 1 && r == n)
{
  n = n + 1;
  return n;
}
int main(void)
{
  int a[1] = {0};
  n = 0;
  next();
  CERASTES_CHECK(n == 1);
  return a[n - 1];
}
