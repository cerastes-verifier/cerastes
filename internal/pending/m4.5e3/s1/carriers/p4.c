#include <cerastes.h>
CERASTES_PURE bool choice(int k, const bool *p, int m)
{
  return !(0 <= k && k < m) || (p[k] ? k < 100 : k < 200);
}
void in_loop(const bool *b, int n)
    CERASTES_REQUIRES(n >= 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(choice, b, 0))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    i++;
  }
}
