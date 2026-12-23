#include <cerastes.h>
#include <stdlib.h>
int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 3)
    CERASTES_ENSURES(r, cerastes_owns_block(q))
{
  const char *s = "abc";
  if (s[0] == 'a' && n == 2) {
    return 1;
  }
  return 0;
}
