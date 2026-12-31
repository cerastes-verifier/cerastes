#include <cerastes.h>
struct P { int x; int y; };
int main(void)
{
  struct P v[3] = {{1, 1}, {2, 2}, {3, 3}};
  const char *z = "zz";
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].x = z[0]; i++; }
  CERASTES_CHECK(v[0].x == 1);
  return 0;
}
