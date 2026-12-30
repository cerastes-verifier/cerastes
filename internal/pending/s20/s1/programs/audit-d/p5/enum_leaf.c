// right
#include <cerastes.h>
enum K { A0, B0, C0 };
struct E { enum K k; int n; };
int tail(void)
{
  struct E v[4] = {{B0, 2}, {A0, 4}, {A0, 6}, {A0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].k = C0; i++; }
  CERASTES_CHECK(v[0].k == B0);
  return 0;
}
