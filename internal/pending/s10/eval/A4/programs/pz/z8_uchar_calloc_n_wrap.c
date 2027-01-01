#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct S { int x; int y; };

int f(size_t n, size_t m)
    CERASTES_REQUIRES(1 <= n && 1 <= m)
{
  unsigned char *p = (unsigned char *)calloc(n * m, 1);
  if (p == NULL) {
    return 0;
  }
  p[0] = 1;
  int r = p[0];
  free(p);
  return r;
}
int main(void)
{
  return f((size_t)1 << 32, (size_t)1 << 32) == 1 ? 0 : 1;
}
