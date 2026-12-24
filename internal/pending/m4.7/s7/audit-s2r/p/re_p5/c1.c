#include <cerastes.h>
#include <stddef.h>
void tick(void)
    CERASTES_ENSURES(1 == 1);
static int count(void);
static int count(void)
{
  static int n = 0;
  n = 0;
  tick();
  CERASTES_CHECK(n == 0);
  return n;
}
[[cerastes::pure]] int peek(void) { int (*f)(void) = count; return f(); }
int main(void)
{
  return count();
}
