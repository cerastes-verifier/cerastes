#include <cerastes.h>
static int count(int again);
static int run(void)
{
  int count = 0;
  { extern int count(int) CERASTES_ENSURES(1 == 1); count(1); }
  return count;
}
static int count(int again)
{
  static int n = 0;
  if (again != 0) { n = 8; return 0; }
  n = 7;
  run();
  CERASTES_CHECK(n == 7);
  return n;
}
int main(void) { return count(0) == 7 ? 0 : 1; }
