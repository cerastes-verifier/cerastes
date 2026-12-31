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
  CERASTES_CHECK(cerastes_forall(none, a, 2, cerastes_strlen(s)));
  return a[0];
}
