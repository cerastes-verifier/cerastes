#include <cerastes.h>
#include <stdlib.h>
int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 3)
    CERASTES_ENSURES(r, cerastes_owns_block(q))
{
  const char *s = "abc";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 2) {
      return 1;
    }
    i++;
  }
  return s[0] == 'a' ? 0 : 2;
}
