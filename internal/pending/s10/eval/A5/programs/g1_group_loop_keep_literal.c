#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

#include <string.h>
void keep_str(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
{
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && c == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    keep_str("x");
    c++;
    i++;
  }
  const char *s = "x";
  return s[0] + c;
}

int main(void)
{
  return 0;
}
