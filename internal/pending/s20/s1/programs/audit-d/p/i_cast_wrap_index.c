// casts
#include <cerastes.h>
struct P { int x; int y; };

int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 257;
  CERASTES_INVARIANT(257 <= i && i <= 259)
  CERASTES_DECREASES(259 - i)
  while (i < 259) { v[(unsigned char)i].x = 5; i = i + 1; }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}
