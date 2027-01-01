#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef void keep_t(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s));

int f(int n, keep_t *k)
    CERASTES_REQUIRES(0 <= n && n < 100 && k != NULL)
    CERASTES_ENSURES(r, r == 'x')
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      k("x");
      j++;
    }
    i++;
  }
  const char *s = "x";
  return s[0];
}
