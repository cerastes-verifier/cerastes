// C23 6.7.4.1: a qualified function type is undefined. gcc reads `volatile` on a function type as `noreturn` (GNU C).
#include <cerastes.h>
typedef void fun(void);
static int n;
volatile fun bump;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(n) && n == 0)
    CERASTES_ENSURES(cerastes_owns(n) && n == 1)
{
  n = 1;
}
int main(void)
{
  n = 0;
  bump();
  CERASTES_CHECK(n == 1);
  return n - 1;
}
