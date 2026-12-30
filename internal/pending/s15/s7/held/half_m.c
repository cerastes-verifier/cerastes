#include <cerastes.h>
#include <stddef.h>
struct two { const int tag[2]; int m[2]; };
static const struct two g = {{1, 2}, {3, 4}};
void f(int n) CERASTES_REQUIRES(0 <= n && n <= 3)
{
  const struct two a = {{1, 2}, {3, 4}};
  const struct two *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
}
