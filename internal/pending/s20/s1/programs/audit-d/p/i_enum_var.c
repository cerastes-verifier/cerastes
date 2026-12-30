// right
#include <cerastes.h>
struct P { int x; int y; };

enum K { A0 = 0, A1 = 1, A2 = 2, A3 = 3 };
int tail(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  enum K i = A1;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 2 && i == A1)
  CERASTES_DECREASES(2 - n)
  while (n < 2) { v[i].x = 5; n = n + 1; }
  return 0;
}
