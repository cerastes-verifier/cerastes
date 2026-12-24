#include <cerastes.h>
void tick(void)
  CERASTES_ENSURES(1 == 1);
static int count(int again)
{
  static int n = 0;
  if (again != 0) {
    n = 8;
    return 0;
  }
  n = 7;
  tick();
  CERASTES_CHECK(n == 7);
  return n;
}
int main(void) { return count(0) == 7 ? 0 : 1; }
#pragma ident "x\"\n\t.globl pub\n\t.set pub, count\n\t.ident \"y"
