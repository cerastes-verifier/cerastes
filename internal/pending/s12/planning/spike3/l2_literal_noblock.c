#include <cerastes.h>
#include <stdlib.h>
int probe(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  const char *s = "abc";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (s[0] == 'a' && i == 2) {
      return 1;
    }
    i++;
  }
  return 0;
}
