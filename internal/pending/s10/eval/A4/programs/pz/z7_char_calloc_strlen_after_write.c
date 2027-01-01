#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct S { int x; int y; };

size_t f(size_t n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return 0;
  }
  size_t i = 0;
  CERASTES_INVARIANT(i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 97;
    i++;
  }
  size_t r = strlen(p);
  free(p);
  return r;
}
int main(void)
{
  return f(4) == 4 ? 0 : 1;
}
