#include <cerastes.h>
CERASTES_PURE bool none(int i, const int *a, int n, unsigned long m)
{
  return !(0 <= i && i < n) || m == 0 || a[i] == 7;
}
void consume(char *s) CERASTES_REQUIRES(cerastes_owns_string(s));
int f(char *s, int c)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) == 0)
{
  int a[2] = {1, 2};
  consume(s);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (c > 0 || cerastes_forall(none, a, 2, cerastes_strlen(s))))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return a[0];
}
