#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct S { int x; int y; };

int f(size_t n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  char *p = (char *)calloc(2, n);
  if (p == NULL) {
    return 0;
  }
  p[2 * n] = 1;
  free(p);
  return 0;
}
int main(void)
{
  return f(4);
}
