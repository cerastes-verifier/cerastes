#include <cerastes.h>
#include <stddef.h>
void tick(void)
    CERASTES_ENSURES(1 == 1);
static int count(void)
{
  static int n = 0;
  n = 7;
  tick();
  CERASTES_CHECK(n == 7);
  return 0;
}
extern int pub(void) __attribute__((alias("count")));
int main(void)
{
  return count();
}
