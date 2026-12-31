// right
#include <cerastes.h>

struct T { int a; int b; };
struct R { struct T t[2]; int k; };
int tail(void)
{
  struct R v[3] = {{{{1, 1}, {1, 1}}, 1}, {{{1, 1}, {1, 1}}, 1}, {{{1, 1}, {1, 1}}, 1}};
  struct R z = {{{1, 1}, {1, 1}}, 2};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i] = z; i++; }
  CERASTES_CHECK(v[0].k == 1);
  return 0;
}
